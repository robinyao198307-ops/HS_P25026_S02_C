#include "jlstream.h"
#include "media/audio_base.h"
#include "effects/effects_adj.h"
#include "app_config.h"


#ifdef TCFG_EFFECT_DEV4_NODE_ENABLE

#define LOG_TAG_CONST EFFECTS
#define LOG_TAG     "[EFFECT_dev4-NODE]"
#define LOG_ERROR_ENABLE
#define LOG_INFO_ENABLE
#define LOG_DUMP_ENABLE
#include "debug.h"

#ifdef SUPPORT_MS_EXTENSIONS
#pragma   code_seg(".effect_dev4.text")
#pragma   data_seg(".effect_dev4.data")
#pragma  const_seg(".effect_dev4.text.const")
#endif

/* 音效算法处理帧长
 * 0   : 等长输入输出，输入数据算法需要全部处理完
 * 非0 : 按照帧长输入数据到算法处理接口
 */
#define EFFECT_DEV4_FRAME_POINTS  (256)

struct effect_dev4_node_hdl {
    char name[16];
    u8 ch_num;
    u8 bit_width;
    u16 remain_len; //记录算法消耗的剩余的数据长度
    u16 frame_len;
    struct stream_node *node;	//节点句柄
    void *effect_dev4;
    u32 sample_rate;
    s16 *remain_buf;
    struct stream_frame *pack_frame;
};

/* 自定义算法，初始化
 * hdl->sample_rate:采样率
 * hdl->ch_num:通道数，单声道 1，立体声 2, 四声道 4
 * hdl->bit_width:位宽 0，16bit  1，32bit
 **/
static void audio_effect_dev4_init(struct effect_dev4_node_hdl *hdl)
{
    //do something
}

/* 自定义算法，运行
 * hdl->sample_rate:采样率
 * hdl->ch_num:通道数，单声道 1，立体声 2, 四声道 4
 * hdl->bit_width:位宽 0，16bit  1，32bit
 * *data:输入输出数据同地址
 * data_len :输入数据长度,byte
 * */
static void audio_effect_dev4_run(struct effect_dev4_node_hdl *hdl, s16 *data, u32 data_len)
{
    //do something
    /* printf("effect dev4 do something here\n"); */
}
/* 自定义算法，关闭
 **/
static void audio_effect_dev4_exit()
{
    //do something

}
/*节点输出回调处理，可处理数据或post信号量*/
static void effect_dev4_handle_frame(struct stream_iport *iport, struct stream_note *note)
{
    struct stream_frame *frame;
    struct effect_dev4_node_hdl *hdl = (struct effect_dev4_node_hdl *)iport->private_data;
    struct stream_node *node = iport->node;

    while (1) {
        frame = jlstream_pull_frame(iport, note);		//从iport读取数据
        if (!frame) {
            break;
        }
#if EFFECT_DEV4_FRAME_POINTS
        /*算法出来一帧的数据长度，byte*/
        hdl->remain_len += frame->len;  //记录目前还有多少数据
        u16 tmp_remain = 0;             //记录上一次剩余多少
        u8 pack_frame_num = hdl->remain_len / hdl->frame_len;//每次数据需要跑多少帧
        u16 pack_frame_len = pack_frame_num * hdl->frame_len;       //记录本次需要跑多少数据
        u16 offset = 0;

        if (pack_frame_num) {
            if (!hdl->pack_frame) {
                /*申请资源存储输出输出*/
                hdl->pack_frame = jlstream_get_frame(node->oport, pack_frame_len);
                if (!hdl->pack_frame) {
                    return;
                }
            }
            tmp_remain = hdl->remain_len - frame->len;//上一次剩余的数据大小
            /*拷贝上一次剩余的数据*/
            memcpy(hdl->pack_frame->data, hdl->remain_buf, tmp_remain);
            /*拷贝本次数据*/
            memcpy((void *)((int)hdl->pack_frame->data + tmp_remain), frame->data, pack_frame_len - tmp_remain);
            while (pack_frame_num--) {
                audio_effect_dev4_run(hdl, (s16 *)((int)hdl->pack_frame->data + offset), hdl->frame_len);
                offset += hdl->frame_len;
            }
            hdl->remain_len -= pack_frame_len;//剩余数据长度
            hdl->pack_frame->len = pack_frame_len;
            jlstream_push_frame(node->oport, hdl->pack_frame);	//将数据推到oport
            hdl->pack_frame = NULL;

            /*保存剩余不够一帧的数据*/
            memcpy(hdl->remain_buf, (void *)((int)frame->data + frame->len - hdl->remain_len), hdl->remain_len);
            jlstream_free_frame(frame);	//释放iport资源
        } else {
            /*当前数据不够跑一帧算法时*/
            memcpy((void *)((int)hdl->remain_buf + hdl->remain_len - frame->len), frame->data, frame->len);
            jlstream_free_frame(frame);	//释放iport资源
        }
#else
        audio_effect_dev4_run(hdl, (s16 *)frame->data, frame->len);

        if (node->oport) {
            jlstream_push_frame(node->oport, frame);	//将数据推到oport
        } else {
            jlstream_free_frame(frame);	//释放iport资源
        }
#endif
    }
}

/*节点预处理-在ioctl之前*/
static int effect_dev4_adapter_bind(struct stream_node *node, u16 uuid)
{
    struct effect_dev4_node_hdl *hdl = malloc(sizeof(*hdl));

    memset(hdl, 0, sizeof(*hdl));

    hdl->node = node;
    node->private_data = hdl;	//保存私有信息

    return 0;
}

/*打开改节点输入接口*/
static void effect_dev4_ioc_open_iport(struct stream_iport *iport)
{
    iport->handle_frame = effect_dev4_handle_frame;				//注册输出回调
    iport->private_data = iport->node->private_data;	//保存节点私有句柄
}

/*节点参数协商*/
static int effect_dev4_ioc_negotiate(struct stream_iport *iport)
{
    /* struct stream_oport *oport = iport->node->oport;
    struct stream_fmt *in_fmt = &iport->prev->fmt;
    struct effect_dev4_node_hdl *hdl = (struct effect_dev4_node_hdl *)iport->private_data; */

    return 0;
}

/*节点start函数*/
static void effect_dev4_ioc_start(struct effect_dev4_node_hdl *hdl)
{
    struct stream_fmt *fmt = &hdl->node->oport->fmt;
    /* struct jlstream *stream = jlstream_for_node(hdl->node); */


    hdl->sample_rate = fmt->sample_rate;
    hdl->ch_num = AUDIO_CH_NUM(fmt->channel_mode);
    hdl->bit_width = hdl->node->iport->prev->fmt.bit_wide;
    printf("effect_dev4_ioc_start, sr: %d, ch: %d, bitw: %d", hdl->sample_rate, hdl->ch_num, hdl->bit_width);
#if EFFECT_DEV4_FRAME_POINTS
    hdl->frame_len = EFFECT_DEV4_FRAME_POINTS * hdl->ch_num * (2 << hdl->bit_width);
    hdl->remain_buf = zalloc(hdl->frame_len);
#endif
    audio_effect_dev4_init(hdl);
}


/*节点stop函数*/
static void effect_dev4_ioc_stop(struct effect_dev4_node_hdl *hdl)
{
    audio_effect_dev4_exit();
#if EFFECT_DEV4_FRAME_POINTS
    if (hdl->remain_buf) {
        free(hdl->remain_buf);
        hdl->remain_buf = NULL;
    }
    if (hdl->pack_frame) {
        jlstream_free_frame(hdl->pack_frame);
        hdl->pack_frame = NULL;
    }
#endif
}

static int effect_dev4_ioc_update_parm(struct effect_dev4_node_hdl *hdl, int parm)
{
    int ret = false;
    return ret;
}
static int get_effect_dev4_ioc_parm(struct effect_dev4_node_hdl *hdl, int parm)
{
    int ret = 0;
    return ret;
}

/*节点ioctl函数*/
static int effect_dev4_adapter_ioctl(struct stream_iport *iport, int cmd, int arg)
{
    int ret = 0;
    struct effect_dev4_node_hdl *hdl = (struct effect_dev4_node_hdl *)iport->private_data;

    switch (cmd) {
    case NODE_IOC_OPEN_IPORT:
        effect_dev4_ioc_open_iport(iport);
        break;
    case NODE_IOC_OPEN_OPORT:
        break;
    case NODE_IOC_CLOSE_IPORT:
        break;
    case NODE_IOC_SET_SCENE:
        break;
    case NODE_IOC_NEGOTIATE:
        *(int *)arg |= effect_dev4_ioc_negotiate(iport);
        break;
    case NODE_IOC_START:
        effect_dev4_ioc_start(hdl);
        break;
    case NODE_IOC_SUSPEND:
    case NODE_IOC_STOP:
        effect_dev4_ioc_stop(hdl);
        break;
    }

    return ret;
}

/*节点用完释放函数*/
static void effect_dev4_adapter_release(struct stream_node *node)
{
    free(node->private_data);
}

/*节点adapter 注意需要在sdk_used_list声明，否则会被优化*/
REGISTER_STREAM_NODE_ADAPTER(effect_dev4_node_adapter) = {
    .name       = "effect_dev4",
    .uuid       = NODE_UUID_EFFECT_DEV4,
    .bind       = effect_dev4_adapter_bind,
    .ioctl      = effect_dev4_adapter_ioctl,
    .release    = effect_dev4_adapter_release,
};

/* REGISTER_ONLINE_ADJUST_TARGET(effect_dev4) = { */
/* .uuid = NODE_UUID_effect_dev4, */
/* }; */

#endif


