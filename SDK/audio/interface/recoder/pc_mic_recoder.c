#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".pc_mic_recoder.data.bss")
#pragma data_seg(".pc_mic_recoder.data")
#pragma const_seg(".pc_mic_recoder.text.const")
#pragma code_seg(".pc_mic_recoder.text")
#endif
#include "pc_mic_recoder.h"
#include "sdk_config.h"
#include "media/includes.h"
#include "jlstream.h"
#include "uac_stream.h"
#include "asm/dac.h"
#include "app_main.h"
#include "volume_node.h"
#include "audio_config_def.h"

#define LOG_TAG_CONST       USB
#define LOG_TAG             "[pcmic]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
/* #define LOG_INFO_ENABLE */
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"

#if TCFG_USB_SLAVE_AUDIO_MIC_ENABLE

extern struct audio_dac_hdl dac_hdl;

struct pc_mic_recoder {
    struct jlstream *stream;
    u8 open_flag;
};
static struct pc_mic_recoder *g_pc_mic_recoder = NULL;

//防止通过消息队列打开、关闭或者重启recoder被多次调用
static u8 recoder_wait_open_flag = 0;
static u8 recoder_wait_close_flag = 0;
static u8 recoder_wait_restart_flag = 0;
static u8 pcmic_volume_wait_set_flag = 0;

static void pc_mic_recoder_callback(void *private_data, int event)
{
    struct pc_mic_recoder *recoder = g_pc_mic_recoder;
    struct jlstream *stream = (struct jlstream *)private_data;
    u16 volume;
    struct volume_cfg cfg;
    int err;

    switch (event) {
    case STREAM_EVENT_START:
        uac_mic_stream_get_volume(&volume);
        cfg.bypass = VOLUME_NODE_CMD_SET_VOL;
        cfg.cur_vol = volume;
        err = jlstream_set_node_param(NODE_UUID_VOLUME_CTRLER, "Vol_PcMic", (void *)&cfg, sizeof(struct volume_cfg));
        log_info(">>> pc mic vol: %d, ret:%d", volume, err);
        break;
    }
}

int pc_mic_recoder_open(void)
{
    int err;
    struct pc_mic_recoder *recoder = NULL;
    recoder_wait_open_flag = 0;
    if (g_pc_mic_recoder) {
        log_error("## %s, pc mic recoder is busy!\n", __func__);
        return -EBUSY;
    }
    u16 uuid = jlstream_event_notify(STREAM_EVENT_GET_PIPELINE_UUID, (int)"pc_mic");
    if (uuid == 0) {
        return -EFAULT;
    }
    recoder = zalloc(sizeof(*recoder));
    if (!recoder) {
        return -ENOMEM;
    }
    recoder->stream = jlstream_pipeline_parse(uuid, NODE_UUID_ADC);

    if (!recoder->stream) {
        err = -ENOMEM;
        goto __exit0;
    }

    //设置ADC的中断点数
    err = jlstream_node_ioctl(recoder->stream, NODE_UUID_SOURCE, NODE_IOC_SET_PRIV_FMT, AUDIO_ADC_IRQ_POINTS);
    if (err) {
        goto __exit1;
    }
    u16 ref_sr = audio_dac_get_sample_rate(&dac_hdl);
    u16 node_uuid = 0;
#if   (defined TCFG_AUDIO_CVP_SMS_ANS_MODE)
    node_uuid = NODE_UUID_CVP_SMS_ANS;
#elif (defined TCFG_AUDIO_CVP_SMS_DNS_MODE)
    node_uuid = NODE_UUID_CVP_SMS_DNS;
#elif (defined TCFG_AUDIO_CVP_DMS_ANS_MODE)
    node_uuid = NODE_UUID_CVP_DMS_ANS;
#elif (defined TCFG_AUDIO_CVP_DMS_DNS_MODE)
    node_uuid = NODE_UUID_CVP_DMS_DNS;
#elif (defined TCFG_AUDIO_CVP_DMS_FLEXIBLE_ANS_MODE)
    node_uuid = NODE_UUID_CVP_DMS_FLEXIBLE_ANS;
#elif (defined TCFG_AUDIO_CVP_DMS_FLEXIBLE_DNS_MODE)
    node_uuid = NODE_UUID_CVP_DMS_FLEXIBLE_DNS;
#elif (defined TCFG_AUDIO_CVP_3MIC_MODE)
    node_uuid = NODE_UUID_CVP_3MIC;
#elif (defined TCFG_AUDIO_CVP_DEVELOP_ENABLE)
    node_uuid = NODE_UUID_CVP_DEVELOP;
#endif
    //根据回音消除的类型，将配置传递到对应的节点
    //cppcheck-suppress knownConditionTrueFalse
    if (node_uuid) {
        err = jlstream_node_ioctl(recoder->stream, node_uuid, NODE_IOC_SET_FMT, (int)ref_sr);
    }
    //cppcheck-suppress knownConditionTrueFalse
    if (err && (err != -ENOENT)) {	//兼容没有cvp节点的情况
        goto __exit1;
    }
    jlstream_set_callback(recoder->stream, recoder->stream, pc_mic_recoder_callback);
    jlstream_set_scene(recoder->stream, STREAM_SCENE_PC_MIC);
    err = jlstream_start(recoder->stream);
    if (err) {
        goto __exit1;
    }

    recoder->open_flag = 1;
    g_pc_mic_recoder = recoder;

    return 0;

__exit1:
    jlstream_release(recoder->stream);
__exit0:
    free(recoder);
    return err;
}


void pc_mic_recoder_close(void)
{
    struct pc_mic_recoder *recoder = g_pc_mic_recoder;

    recoder_wait_close_flag = 0;
    if (!recoder) {
        return;
    }
    if (recoder->stream) {
        jlstream_stop(recoder->stream, 0);
        jlstream_release(recoder->stream);
    }
    recoder->open_flag = 0;

    free(recoder);
    g_pc_mic_recoder = NULL;

    jlstream_event_notify(STREAM_EVENT_CLOSE_RECODER, (int)"pc_mic");
}

//重启pc mic
static void pc_mic_recoder_restart(void)
{
    if (g_pc_mic_recoder) {
        if (g_pc_mic_recoder->open_flag) {
            pc_mic_recoder_close();
        }
    }
    pc_mic_recoder_open();
    recoder_wait_restart_flag = 0;
}

bool pc_mic_recoder_runing()
{
    return g_pc_mic_recoder != NULL;
}

int pc_mic_recoder_open_by_taskq(void)
{
    int msg[2];
    int ret = 0;
    if (recoder_wait_open_flag == 0) {
        msg[0] = (int)pc_mic_recoder_open;
        msg[1] = 0;
        ret = os_taskq_post_type("app_core", Q_CALLBACK, 2, msg);
        recoder_wait_open_flag = 1;
    }
    return ret;
}

int pc_mic_recoder_close_by_taskq(void)
{
    int msg[2];
    int ret = 0;
    if (recoder_wait_close_flag == 0) {
        msg[0] = (int)pc_mic_recoder_close;
        msg[1] = 0;
        ret = os_taskq_post_type("app_core", Q_CALLBACK, 2, msg);
        recoder_wait_close_flag = 1;
    }
    return ret;
}

int pc_mic_recoder_restart_by_taskq(void)
{
    int msg[2];
    int ret = 0;
    if (recoder_wait_restart_flag == 0) {
        msg[0] = (int)pc_mic_recoder_restart;
        msg[1] = 0;
        ret = os_taskq_post_type("app_core", Q_CALLBACK, 2, msg);
        recoder_wait_restart_flag = 1;
    }
    return ret;
}

static void pc_mic_set_volume(int mic_vol)
{
    pcmic_volume_wait_set_flag = 0;
    if (app_get_current_mode()->name == APP_MODE_PC) {
        s16 volume = (u16)mic_vol;

        struct volume_cfg cfg = {0};
        cfg.bypass = VOLUME_NODE_CMD_SET_VOL;
        cfg.cur_vol = volume;

        int err = jlstream_set_node_param(NODE_UUID_VOLUME_CTRLER, "Vol_PcMic", (void *)&cfg, sizeof(struct volume_cfg));
        log_debug(">>> pc mic vol: %d, ret:%d", mic_vol, err);
    }
}

int pc_mic_set_volume_by_taskq(u32 mic_vol)
{
    int ret = 0;
    if (pcmic_volume_wait_set_flag == 0) {
        int msg[3];
        msg[0] = (int)pc_mic_set_volume;
        msg[1] = 1;
        msg[2] = (int)mic_vol;
        ret = os_taskq_post_type("app_core", Q_CALLBACK, sizeof(msg) / sizeof(int), msg);
        if (ret == 0) {
            pcmic_volume_wait_set_flag = 1;
        }
    }
    return ret;
}

#endif


