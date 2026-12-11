#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".pc_mic_node.data.bss")
#pragma data_seg(".pc_mic_node.data")
#pragma const_seg(".pc_mic_node.text.const")
#pragma code_seg(".pc_mic_node.text")
#endif
#include "jlstream.h"
#include "media/audio_base.h"
#include "sync/audio_syncts.h"
#include "circular_buf.h"
#include "audio_splicing.h"
#include "app_config.h"
#include "gpio.h"
#include "audio_cvp.h"
#include "media/audio_general.h"
#include "pc_mic_recoder.h"
#include "uac_stream.h"
#include "effects/convert_data.h"

#if TCFG_USB_SLAVE_AUDIO_MIC_ENABLE


#define PCMIC_LOG_ENABLE          1
#if PCMIC_LOG_ENABLE
#define LOG_TAG_CONST       USB
#define LOG_TAG     "[pcmic]"
#define LOG_ERROR_ENABLE
#define LOG_INFO_ENABLE
#define LOG_DUMP_ENABLE
#define LOG_DEBUG_ENABLE
#include "debug.h"
#else
#define log_info(fmt, ...)
#define log_error(fmt, ...)
#define log_debug(fmt, ...)
#endif

#define UAC_OUT_BUF_MAX_MS   (20)

struct pc_mic_node_hdl {
    struct list_head sync_list;
    struct stream_node *node;
    struct stream_frame *frame;
    enum stream_scene scene;
    cbuffer_t cbuffer;
    u8 *out_cbuf;              //uac缓存cbuf
    u8 *frame_buf;             //pull frame后需转换成uac格式的一帧buf
    int value;
    u16 frame_len;             //记录当前转换后一帧的大小  frame_len <= frame_buf_len
    u16 frame_buf_len;         //记录frame_buf总大小，
    u16 offset;
    u8 iport_bit_width;     //保存输入节点的位宽
    u8 syncts_enabled;
    u8 start;

};
struct audio_pcmic_sync_node {
    u8 triggered;
    u32 timestamp;
    void *hdl;
    struct list_head entry;
};

struct pc_mic_fmt_t {
    u8 init;
    u8 channel;
    u8 bit;
    u32 sample_rate;
};
struct pc_mic_fmt_t pc_mic_fmt = {
    .init = 0,
    .channel = MIC_CHANNEL,
    .bit = MIC_AUDIO_RES,
    .sample_rate = MIC_AUDIO_RATE,
};

static DEFINE_SPINLOCK(pc_mic_lock);

__STREAM_CACHE_CODE
static void pc_mic_fade_in(struct pc_mic_node_hdl *hdl, void *buf, int len)
{
    if (hdl->value < 16384) {
        int fade_ms = 100;//ms
        int fade_step = 16384 / (fade_ms * pc_mic_fmt.sample_rate / 1000);
        u8 bit_width = audio_general_out_dev_bit_width();
        if (bit_width == DATA_BIT_WIDE_16BIT) {
            hdl->value = jlstream_fade_in(hdl->value, fade_step, buf, len, pc_mic_fmt.channel);
        } else {
            hdl->value = jlstream_fade_in_32bit(hdl->value, fade_step, buf, len, pc_mic_fmt.channel);
        }
    }
}



static int audio_pcmic_add_syncts_with_timestamp(struct pc_mic_node_hdl *hdl, void *syncts, u32 timestamp)
{
    if (!hdl) {
        return 0;
    }

    struct audio_pcmic_sync_node *node = NULL;
    spin_lock(&pc_mic_lock);
    list_for_each_entry(node, &hdl->sync_list, entry) {
        if ((u32)node->hdl == (u32)syncts) {
            spin_unlock(&pc_mic_lock);
            return 0;
        }
    }
    spin_unlock(&pc_mic_lock);
    log_debug(">>>>>>>>>>>>>>>>add pcmic syncts %x\n", (u32)syncts);
    node = (struct audio_pcmic_sync_node *)zalloc(sizeof(struct audio_pcmic_sync_node));
    node->hdl = syncts;
    node->timestamp = timestamp;
    spin_lock(&pc_mic_lock);
    list_add(&node->entry, &hdl->sync_list);
    spin_unlock(&pc_mic_lock);
    return 1;
}
static void audio_pcmmic_remove_syncts_handle(struct pc_mic_node_hdl *hdl, void *syncts)
{
    if (!hdl) {
        return ;
    }
    struct audio_pcmic_sync_node *node;
    spin_lock(&pc_mic_lock);
    list_for_each_entry(node, &hdl->sync_list, entry) {
        if (node->hdl == syncts) {
            goto remove_node;
        }
    }
    spin_unlock(&pc_mic_lock);
    return;
remove_node:
    log_debug(">>>>>>>>>>>>>>>>>>>del pcmic syncts %x\n", (u32)syncts);
    list_del(&node->entry);
    spin_unlock(&pc_mic_lock);
    free(node);
}

static int audio_pcmic_syncts_handler(struct stream_iport *iport, int arg)
{
    struct pc_mic_node_hdl *hdl = (struct pc_mic_node_hdl *)iport->private_data;
    struct audio_syncts_ioc_params *params = (struct audio_syncts_ioc_params *)arg;

    if (!params) {
        return 0;
    }

    switch (params->cmd) {
    case AUDIO_SYNCTS_MOUNT_ON_SNDPCM:
        audio_pcmic_add_syncts_with_timestamp(hdl, (void *)params->data[0], params->data[1]);
        break;
    case AUDIO_SYNCTS_UMOUNT_ON_SNDPCM:
        audio_pcmmic_remove_syncts_handle(hdl, (void *)params->data[0]);
        break;
    }
    return 0;
}
void audio_pcmic_syncts_trigger_with_timestamp(struct pc_mic_node_hdl *hdl, u32 timestamp)
{
    if (!hdl) {
        return ;
    }
    spin_lock(&pc_mic_lock);
    int time_diff = 0;
    struct audio_pcmic_sync_node *node;
    list_for_each_entry(node, &hdl->sync_list, entry) {
        if (node->triggered) {
            continue;
        }

        if (audio_syncts_support_use_trigger_timestamp(node->hdl)) {
            u8 timestamp_enable = audio_syncts_get_trigger_timestamp(node->hdl, &node->timestamp);
            if (!timestamp_enable) {
                continue;
            }
        }
        time_diff = timestamp - node->timestamp;
        if (time_diff >= 0) {
            sound_pcm_syncts_latch_trigger(node->hdl);
            node->triggered = 1;
        }
    }
    spin_unlock(&pc_mic_lock);
}
void audio_pcmic_force_use_syncts_frames(struct pc_mic_node_hdl *hdl, int frames, u32 timestamp)
{
    struct audio_pcmic_sync_node *node;
    spin_lock(&pc_mic_lock);
    list_for_each_entry(node, &hdl->sync_list, entry) {
        if (!node->triggered) {
            if (audio_syncts_support_use_trigger_timestamp(node->hdl)) {
                u8 timestamp_enable = audio_syncts_get_trigger_timestamp(node->hdl, &node->timestamp);
                if (!timestamp_enable) {
                    continue;
                }
            }
            int time_diff = node->timestamp - timestamp;
            if (time_diff > 0) {
                continue;
            }
            if (node->hdl) {
                sound_pcm_update_frame_num(node->hdl, frames);
            }
        }
    }
    spin_unlock(&pc_mic_lock);
}


static int pcmic_adpater_detect_timestamp(struct pc_mic_node_hdl *hdl, struct stream_frame *frame)
{
    int diff = 0;
    u32 current_time = 0;

    if (frame->flags & FRAME_FLAG_SYS_TIMESTAMP_ENABLE) {
        // sys timestamp
        return 0;
    }

    if (!(frame->flags & FRAME_FLAG_TIMESTAMP_ENABLE)) {
        return 0;
    }

    if (hdl->syncts_enabled) {
        audio_pcmic_syncts_trigger_with_timestamp(hdl, frame->timestamp);
        return 0;
    }

    u32 data_len = cbuf_get_data_len(&hdl->cbuffer);
    u32 points_per_ch = 0;
    if (pc_mic_fmt.bit == 16) {
        points_per_ch = (data_len / 2) / pc_mic_fmt.channel;
    } else {
        points_per_ch = (data_len * 8 / 24) / pc_mic_fmt.channel;
    }

    current_time = audio_jiffies_usec() * TIMESTAMP_US_DENOMINATOR + PCM_SAMPLE_TO_TIMESTAMP(points_per_ch, pc_mic_fmt.sample_rate);
    diff = frame->timestamp - current_time;
    diff /= TIMESTAMP_US_DENOMINATOR;
    if (diff < 0) {
        if (__builtin_abs(diff) <= 1000) {
            goto syncts_start;
        }
        log_debug("dump frame\n");
        return 2;
    }

    int slience_frames = (u64)diff * pc_mic_fmt.sample_rate / 1000000;
    u32 point_size = (pc_mic_fmt.bit == 16) ? 2 : 3;
    int slience_frames_len = slience_frames * point_size * pc_mic_fmt.channel;
    s16 *frame_buf = zalloc(slience_frames_len);
    if (frame_buf) {
        int filled_frames_len = cbuf_write(&hdl->cbuffer, frame_buf, slience_frames_len);
        free(frame_buf);
        log_debug("fill slience_frames %d\n", slience_frames);
        if (filled_frames_len < slience_frames_len) {
            return 1;
        }
    }

syncts_start:
    log_debug("ts %u cur_t %u\n", frame->timestamp, current_time);
    hdl->syncts_enabled = 1;
    audio_pcmic_syncts_trigger_with_timestamp(hdl, frame->timestamp);
    return 0;
}
//pc mic 驱动拿数接口
static int pc_mic_tx_handler(void *priv, void *buf, int len)
{
    spin_lock(&pc_mic_lock);
    struct pc_mic_node_hdl *hdl = (struct pc_mic_node_hdl *)priv;
    int rlen = 0;

    if (hdl && hdl->start == 1) {
        spin_unlock(&pc_mic_lock);
        rlen = cbuf_read(&hdl->cbuffer, buf, len);
        if (rlen) {
            /* putchar('r'); */
            spin_lock(&pc_mic_lock);
            int pcm_frames = 0;
            if (pc_mic_fmt.bit == 16) {
                pcm_frames	= (rlen / 2) / pc_mic_fmt.channel;
            } else {
                pcm_frames = (rlen * 8 / 24) / pc_mic_fmt.channel;
            }
            u32 time = audio_jiffies_usec();
            spin_unlock(&pc_mic_lock);
            struct audio_pcmic_sync_node *node;
            list_for_each_entry(node, &hdl->sync_list, entry) {
                sound_pcm_update_frame_num_and_time(node->hdl, pcm_frames, time, pcm_frames);//buffered_frames 已读但未输出的数据
            }
        } else {
            //putchar('D');
        }
    } else {
        spin_unlock(&pc_mic_lock);
        //putchar('C');
    }
    if (!rlen) {
        /* log_debug("usb mic empty "); */
        //putchar('M');
        memset(buf, 0x0, len);
        rlen = len;
    }
    return rlen;
}

/*
 *将pcm数据转换成pc_mic对应格式得数据
 * */
static void pc_mic_data_convert(struct pc_mic_node_hdl *hdl)
{
    //pcm frames
    int pcm_frames = 0;
    int point_size = 2;
    if (hdl->iport_bit_width) {
        point_size = 4;
    }
    pcm_frames = hdl->frame->len / point_size / pc_mic_fmt.channel;

    //uac frames
    int uac_pcm_frames = 0;
    int uac_point_size = 2;
    if (pc_mic_fmt.bit == 24) {
        uac_point_size = 3;
    }
    uac_pcm_frames = hdl->frame_buf_len / uac_point_size / pc_mic_fmt.channel;

    //check buf
    if (pcm_frames > uac_pcm_frames) {
        if (hdl->frame_buf) {
            free(hdl->frame_buf);
            hdl->frame_buf = NULL;
        }
    }
    int uac_pcm_len = pcm_frames * uac_point_size * pc_mic_fmt.channel;
    if (!hdl->frame_buf) {
        hdl->frame_buf = zalloc(uac_pcm_len);
        hdl->frame_buf_len = uac_pcm_len;
    }
    hdl->frame_len = uac_pcm_len;
    /* printf("len %d %d\n", hdl->frame->len, uac_pcm_len); */

    u32 bit_convert = 0;
    if (pc_mic_fmt.bit == 16) {
        if (hdl->iport_bit_width) {
            audio_convert_data_32bit_to_16bit_round((s32 *)hdl->frame->data, (s16 *)hdl->frame_buf, pcm_frames);
            bit_convert = 1;
        }
    } else if (pc_mic_fmt.bit == 24) {
        if (hdl->iport_bit_width) {
            audio_convert_data_4byte24bit_to_3byte24bit((s32 *)hdl->frame->data, (s32 *)hdl->frame_buf, pcm_frames);
            bit_convert = 1;
        } else {
            audio_convert_data_16bit_to_3byte24bit((s16 *)hdl->frame->data, (s32 *)hdl->frame_buf, pcm_frames);
            bit_convert = 1;
        }
    }
    if (!bit_convert) {
        memcpy(hdl->frame_buf, hdl->frame->data, hdl->frame->len);
    }
    hdl->offset = 0;
}
// 数据流节点回调，做数据缓存
__STREAM_CACHE_CODE
static void pc_mic_handle_frame(struct stream_iport *iport, struct stream_note *note)
{
    struct pc_mic_node_hdl *hdl = (struct pc_mic_node_hdl *)iport->private_data;
    struct stream_frame *frame = NULL;
    struct stream_node *node = iport->node;


    int wlen = 0;
    if (hdl->start == 0) {
        return;
    }

    while (1) {
        if (hdl->frame == NULL) {
            hdl->frame = jlstream_pull_frame(iport, NULL);
            if (!hdl->frame) {
                return;
            }
            hdl->frame->offset = 0;
            pc_mic_fade_in(hdl, hdl->frame->data, hdl->frame->len);
            pc_mic_data_convert(hdl);
        }
        frame = hdl->frame;

        int err = pcmic_adpater_detect_timestamp(hdl, frame);
        if (err == 1) {
            break;
        }

        if (err == 2) { //需要直接丢弃改帧数据
            u32 point_offset = hdl->iport_bit_width ? 2 : 1;
            audio_pcmic_force_use_syncts_frames(hdl, (frame->len >> point_offset) / pc_mic_fmt.channel, frame->timestamp);
            jlstream_free_frame(frame);
            hdl->frame = NULL;
            continue;
        }
        s16 *data = (s16 *)(hdl->frame_buf + hdl->offset);
        u32 remain = hdl->frame_len - hdl->offset;

        wlen = cbuf_write(&hdl->cbuffer, data, remain);
        /* printf("wlen %d, %d\n", wlen, remain); */
        hdl->offset += wlen;
        if (wlen < remain) {
            break;
        }
        //uac len to pcm len
        if (pc_mic_fmt.bit == 16) {
            if (hdl->iport_bit_width) {
                wlen = wlen * 2;
            }
        } else if (pc_mic_fmt.bit == 24) {
            if (hdl->iport_bit_width) {
                wlen = wlen * 4 / 3;
            } else {
                wlen = wlen * 2 / 3;
            }
        }
        frame->offset += wlen;
        if (frame->offset == frame->len) {
            jlstream_free_frame(frame);
            hdl->frame = NULL;
        }
    }
}

static void pc_mic_ioc_start(struct pc_mic_node_hdl *hdl)
{
    spin_lock(&pc_mic_lock);
    if (!hdl->out_cbuf) {
        u32 point_size = (pc_mic_fmt.bit == 16) ? 2 : 3;
        u32 pc_mic_buf_size = UAC_OUT_BUF_MAX_MS * ((pc_mic_fmt.sample_rate + 999) / 1000) * pc_mic_fmt.channel * point_size; //20ms延时的buf
        hdl->out_cbuf = zalloc(pc_mic_buf_size);
        if (!hdl->out_cbuf) {
            spin_unlock(&pc_mic_lock);
            return;
        }
        cbuf_init(&hdl->cbuffer, hdl->out_cbuf, pc_mic_buf_size);
        set_uac_mic_tx_handler((void *)hdl, pc_mic_tx_handler);
    }
    hdl->iport_bit_width = hdl->node->iport->prev->fmt.bit_wide;
    hdl->start = 1;
    hdl->value = 0;
    hdl->frame = NULL;
    spin_unlock(&pc_mic_lock);
}

static void pc_mic_ioc_stop(struct pc_mic_node_hdl *hdl)
{
    spin_lock(&pc_mic_lock);
    hdl->start = 0;
    set_uac_mic_tx_handler(NULL, NULL);
    if (hdl->frame) {
        jlstream_free_frame(hdl->frame);
        hdl->frame = NULL;
    }

    if (hdl->out_cbuf) {
        free(hdl->out_cbuf);
        hdl->out_cbuf = NULL;
    }

    if (hdl->frame_buf) {
        free(hdl->frame_buf);
        hdl->frame_buf = NULL;
    }
    spin_unlock(&pc_mic_lock);
}


static void pc_mic_adapter_open_iport(struct stream_iport *iport)
{
    iport->handle_frame = pc_mic_handle_frame;
    iport->private_data = iport->node->private_data;
}

static int pc_mic_ioc_negotiate(struct stream_iport *iport)
{
    struct stream_fmt *in_fmt = &iport->prev->fmt;
    /* struct pc_mic_node_hdl *hdl = (struct pc_mic_node_hdl *)iport->private_data; */
    u8 bit_width = audio_general_out_dev_bit_width();
    int ret = NEGO_STA_ACCPTED;
    if (bit_width) {
        if (in_fmt->bit_wide != DATA_BIT_WIDE_24BIT) {
            in_fmt->bit_wide = DATA_BIT_WIDE_24BIT;
            ret = NEGO_STA_CONTINUE;
        }
    } else {
        if (in_fmt->bit_wide != DATA_BIT_WIDE_16BIT) {
            in_fmt->bit_wide = DATA_BIT_WIDE_16BIT;
            ret = NEGO_STA_CONTINUE;
        }
    }

    if (in_fmt->sample_rate != pc_mic_get_fmt_sample_rate()) {
        in_fmt->sample_rate = pc_mic_get_fmt_sample_rate();
        ret = NEGO_STA_CONTINUE;
    }
    u8 channel_mode = AUDIO_CH_DIFF;
    if (pc_mic_fmt.channel == 2) {
        channel_mode = AUDIO_CH_LR;
    }

    if (in_fmt->channel_mode != channel_mode) {
        if (channel_mode == AUDIO_CH_DIFF) {
            if (in_fmt->channel_mode != AUDIO_CH_L &&
                in_fmt->channel_mode != AUDIO_CH_R &&
                in_fmt->channel_mode != AUDIO_CH_MIX) {
                in_fmt->channel_mode = AUDIO_CH_MIX;
                ret = NEGO_STA_CONTINUE;
            }
        } else {
            in_fmt->channel_mode = channel_mode;
            ret = NEGO_STA_CONTINUE;
        }
    }

    log_debug("## Func:%s, negotiate_state : %d, output_rate:%d, channel_mode:%d, sr: %d, bit_width %d\n", __func__, ret, in_fmt->sample_rate, channel_mode, in_fmt->sample_rate, in_fmt->bit_wide);
    return ret;
}

static int audio_pcmic_buffer_delay_time(struct stream_iport *iport)
{
    struct pc_mic_node_hdl *hdl = (struct pc_mic_node_hdl *)iport->private_data;
    if (!hdl) {
        return 0;
    }
    u32 data_len = cbuf_get_data_len(&hdl->cbuffer);
    u32 points_per_ch = 0;
    if (pc_mic_fmt.bit == 16) {
        points_per_ch = (data_len / 2) / pc_mic_fmt.channel;
    } else {
        points_per_ch = (data_len * 8 / 24) / pc_mic_fmt.channel;
    }
    if (points_per_ch == 0) {
        return 0;
    }
    int rate = pc_mic_fmt.sample_rate;
    ASSERT(rate != 0);

    return (points_per_ch * 10000) / rate;//10000:表示ms*10
}

static int pc_mic_adapter_ioctl(struct stream_iport *iport, int cmd, int arg)
{
    int ret = 0;
    struct pc_mic_node_hdl *hdl = (struct pc_mic_node_hdl *)iport->private_data;

    switch (cmd) {
    case NODE_IOC_OPEN_IPORT:
        pc_mic_adapter_open_iport(iport);
        break;
    case NODE_IOC_NEGOTIATE:
        *(int *)arg |= pc_mic_ioc_negotiate(iport);
        break;
    case NODE_IOC_SET_SCENE:
        hdl->scene = arg;
        break;
    case NODE_IOC_GET_DELAY:
        return audio_pcmic_buffer_delay_time(iport);
    case NODE_IOC_START:
        pc_mic_ioc_start(hdl);
        break;
    case NODE_IOC_SUSPEND:
        do {
            if (hdl->frame) {
                jlstream_free_frame(hdl->frame);
                hdl->frame = NULL;
            }
            hdl->frame = jlstream_pull_frame(iport, NULL);
        } while (hdl->frame);
        hdl->syncts_enabled = 0;

    case NODE_IOC_STOP:
        pc_mic_ioc_stop(hdl);
        break;
    case NODE_IOC_SYNCTS:
        audio_pcmic_syncts_handler(iport, arg);
        break;
    default:
        break;
    }
    return ret;
}



static int pc_mic_adapter_bind(struct stream_node *node, u16 uuid)
{
    struct pc_mic_node_hdl *hdl = zalloc(sizeof(*hdl));
    ASSERT(hdl, "%s hdl = NULL!\n", __func__);
    hdl->node = node;
    node->private_data = hdl;

    INIT_LIST_HEAD(&hdl->sync_list);
    return 0;
}

static void pc_mic_adapter_release(struct stream_node *node)
{
    spin_lock(&pc_mic_lock);
    struct pc_mic_node_hdl *hdl = (struct pc_mic_node_hdl *)node->private_data;
    if (hdl) {
        free(hdl);
        hdl = NULL;
    }
    spin_unlock(&pc_mic_lock);
}

// 设置pc mic 的数据格式，传入0不设置
void pc_mic_set_fmt(u8 channel, u8 bit, u32 sample_rate)
{
    log_debug("----------- Call %s, channel %d, bit:%d, sr:%d\n", __func__, channel, bit, sample_rate);
    pc_mic_fmt.init = 1;
    if (channel != 0) {
        pc_mic_fmt.channel = channel;
    }
    if (bit != 0) {
        pc_mic_fmt.bit = bit;
    }
    if (sample_rate != 0) {
        pc_mic_fmt.sample_rate = sample_rate;
    }
}

u32 pc_mic_get_fmt_sample_rate(void)
{
    log_debug("Mic Sr : %d\n", pc_mic_fmt.sample_rate);
    return pc_mic_fmt.sample_rate;
}


REGISTER_STREAM_NODE_ADAPTER(pc_mic_node_adapter) = {
    .name       = "pc_mic",
    .uuid       = NODE_UUID_PC_MIC,
    .bind       = pc_mic_adapter_bind,
    .ioctl      = pc_mic_adapter_ioctl,
    .release    = pc_mic_adapter_release,
};

#endif




