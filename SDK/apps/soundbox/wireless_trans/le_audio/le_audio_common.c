/*********************************************************************************************
    *   Filename        : le_audio_common.c

    *   Description     :

    *   Author          : Weixin Liang

    *   Email           : liangweixin@zh-jieli.com

    *   Last modifiled  : 2023-8-18 19:09

    *   Copyright:(c)JIELI  2011-2022  @ , All Rights Reserved.
*********************************************************************************************/
#include "app_config.h"
#include "app_main.h"
#include "audio_base.h"
#include "le_broadcast.h"
#include "wireless_trans.h"
#include "le_audio_stream.h"
#include "le_audio_player.h"
#include "app_le_broadcast.h"
#include "app_le_connected.h"
#include "classic/tws_event.h"
#include "classic/tws_api.h"
#include "bt_tws.h"

#if (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN || LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN)

/**************************************************************************************************
  Static Prototypes
 **************************************************************************************************/
static int default_rx_le_audio_open(void *rx_audio, void *args);
static int default_rx_le_audio_close(void *rx_audio);

/**************************************************************************************************
  Extern Global Variables
**************************************************************************************************/
extern const struct le_audio_mode_ops le_audio_a2dp_ops;
extern const struct le_audio_mode_ops le_audio_music_ops;
extern const struct le_audio_mode_ops le_audio_linein_ops;
extern const struct le_audio_mode_ops le_audio_iis_ops;
extern const struct le_audio_mode_ops le_audio_mic_ops;
extern const struct le_audio_mode_ops le_audio_spdif_ops;
extern const struct le_audio_mode_ops le_audio_fm_ops;
extern const struct le_audio_mode_ops le_audio_pc_ops;
extern const u32 config_tws_bst_monitor_param;

extern void bigrx_monitor_enable(u8 en);
extern void tws_s_bst_monitor_init(void);
extern void tws_m_bst_monitor_init(void);
extern void tws_m_bst_monitor_exit(void);
extern void tws_s_bst_monitor_exit(void);
/**************************************************************************************************
  Local Global Variables
**************************************************************************************************/
static u8 lea_product_test_name[28];
static u8 le_audio_pair_name[28];
static struct le_audio_mode_ops *broadcast_audio_switch_ops = NULL; /*!< le audio和local audio切换回调接口指针 */
static struct le_audio_mode_ops *connected_audio_switch_ops = NULL; /*!< le audio和local audio切换回调接口指针 */
const struct le_audio_mode_ops le_audio_default_ops = {
    .rx_le_audio_open = default_rx_le_audio_open,
    .rx_le_audio_close = default_rx_le_audio_close,
};

/**************************************************************************************************
  Function Declarations
**************************************************************************************************/
void read_le_audio_product_name(void)
{
    int len = syscfg_read(CFG_LEA_PRODUCET_TEST_NAME, lea_product_test_name, sizeof(lea_product_test_name));
    if (len <= 0) {
        r_printf("ERR:Can not read the product test name\n");
        return;
    }

    put_buf((const u8 *)lea_product_test_name, sizeof(lea_product_test_name));
    r_printf("product_test_name:%s", lea_product_test_name);
}

void read_le_audio_pair_name(void)
{
    int len = syscfg_read(CFG_LEA_PAIR_NAME, le_audio_pair_name, sizeof(le_audio_pair_name));
    if (len <= 0) {
        r_printf("ERR:Can not read the le audio pair name\n");
        return;
    }

    put_buf((const u8 *)le_audio_pair_name, sizeof(le_audio_pair_name));
    y_printf("pair_name:%s", le_audio_pair_name);
}

const char *get_le_audio_product_name(void)
{
    return (const char *)lea_product_test_name;
}

const char *get_le_audio_pair_name(void)
{
    return (const char *)le_audio_pair_name;
}

/* --------------------------------------------------------------------------*/
/**
 * @brief 注册le audio和local audio切换回调接口
 *
 * @param ops:le audio和local audio切换回调接口结构体
 */
/* ----------------------------------------------------------------------------*/
static void le_audio_switch_ops_callback(void *ops)
{
#if (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN)
    broadcast_audio_switch_ops = (struct le_audio_mode_ops *)ops;
#elif (LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN)
    connected_audio_switch_ops = (struct le_audio_mode_ops *)ops;
#endif
}

struct le_audio_mode_ops *get_broadcast_audio_sw_ops()
{
    return broadcast_audio_switch_ops;
}

struct le_audio_mode_ops *get_connected_audio_sw_ops()
{
    return connected_audio_switch_ops;
}

int le_audio_ops_register(u8 mode)
{
#if TCFG_KBOX_1T3_MODE_EN
    mode = APP_MODE_NULL;
#endif

    switch (mode) {
#if TCFG_APP_BT_EN
    case APP_MODE_BT:
        le_audio_switch_ops_callback((void *)&le_audio_a2dp_ops);
        break;
#endif
#if TCFG_APP_MUSIC_EN
    case APP_MODE_MUSIC:
        le_audio_switch_ops_callback((void *)&le_audio_music_ops);
        break;
#endif
#if TCFG_APP_LINEIN_EN
    case APP_MODE_LINEIN:
        le_audio_switch_ops_callback((void *)&le_audio_linein_ops);
        break;
#endif
#if TCFG_APP_IIS_EN
    case APP_MODE_IIS:
        le_audio_switch_ops_callback((void *)&le_audio_iis_ops);
        break;
#endif
#if TCFG_APP_MIC_EN
    case APP_MODE_MIC:
        le_audio_switch_ops_callback((void *)&le_audio_mic_ops);
        break;
#endif
#if TCFG_APP_PC_EN
    case APP_MODE_PC:
        le_audio_switch_ops_callback((void *)&le_audio_pc_ops);
        break;
#endif
#if TCFG_APP_SPDIF_EN
    case APP_MODE_SPDIF:
        le_audio_switch_ops_callback((void *)&le_audio_spdif_ops);
        break;
#endif
#if TCFG_APP_FM_EN
    case APP_MODE_FM:
        le_audio_switch_ops_callback((void *)&le_audio_fm_ops);
        break;
#endif
    default:
        le_audio_switch_ops_callback((void *)&le_audio_default_ops);
        break;
    }
    return 0;
}

int le_audio_ops_unregister(void)
{
    le_audio_switch_ops_callback(NULL);
    return 0;
}

static int default_rx_le_audio_open(void *rx_audio, void *args)
{
    int err;
    struct broadcast_rx_audio_hdl *rx_audio_hdl = (struct broadcast_rx_audio_hdl *)rx_audio;

    if (!rx_audio) {
        return -EPERM;
    }

    //打开广播音频播放
    struct le_audio_stream_params *params = (struct le_audio_stream_params *)args;
    rx_audio_hdl->le_audio = le_audio_stream_create(params->conn, &params->fmt, params->reference_time);
    rx_audio_hdl->rx_stream = le_audio_stream_rx_open(rx_audio_hdl->le_audio, params->fmt.coding_type);
    err = le_audio_player_open(rx_audio_hdl->le_audio, params);
    if (err != 0) {
        ASSERT(0, "player open fail");
    }

    return 0;
}

static int default_rx_le_audio_close(void *rx_audio)
{
    struct broadcast_rx_audio_hdl *rx_audio_hdl = (struct broadcast_rx_audio_hdl *)rx_audio;

    if (!rx_audio) {
        return -EPERM;
    }

    //关闭广播音频播放
    le_audio_player_close(rx_audio_hdl->le_audio);
    le_audio_stream_rx_close(rx_audio_hdl->rx_stream);
    le_audio_stream_free(rx_audio_hdl->le_audio);

    return 0;
}

void le_audio_working_status_switch(u8 en)
{
#if ((LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN))
    if (en) {
        app_broadcast_open_in_other_mode();
    } else {
        if (app_get_current_mode()->name != APP_MODE_BT) {
            app_broadcast_close_in_other_mode();
        } else {
            app_broadcast_close(APP_BROADCAST_STATUS_STOP);
        }
    }
#endif


#if ((LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN))
    if (en) {
        app_connected_open_in_other_mode();
    } else {
        if (app_get_current_mode()->name != APP_MODE_BT) {
            app_connected_close_in_other_mode();
        } else {
            app_connected_close_all(APP_CONNECTED_STATUS_STOP);
        }
    }
#endif

}



#if (TCFG_USER_TWS_ENABLE && TCFG_APP_BT_EN)

#if (TCFG_KBOX_1T3_MODE_EN)
static void set_tws_sibling_mic_status(void *_data, u16 len, bool rx)
{
    u8 *data = (u8 *)_data;
    u8 local_mic_con_num = get_bis_connected_num();

    if (rx) {
        r_printf("tws remote dev connect mic num is %d\n", data[0]);

        if (tws_api_get_role() == TWS_ROLE_SLAVE) {
            ///从机没有连接mic，或者主机有连接mic的情况，从机都将le audio关掉
            if ((local_mic_con_num == 0) || (data[0])) {
                r_printf("slave working mic close\n");
                /* le_audio_working_status_switch(0); */
                app_send_message(APP_MSG_WIRELESS_MIC_CLOSE, 0);
            }
        } else {
            ///主机没有mic连接并且从机有mic连接，主机将le audio关掉
            if ((local_mic_con_num == 0) && (data[0])) {
                r_printf("master working mic close\n");
                /* le_audio_working_status_switch(0); */
                app_send_message(APP_MSG_WIRELESS_MIC_CLOSE, 0);
            }
        }
    }
}

REGISTER_TWS_FUNC_STUB(mic_sync_stub) = {
    .func_id = TWS_FUNC_ID_MIC_SYNC,
    .func    = set_tws_sibling_mic_status,
};

void le_audio_tws_sync_mic_status(void)
{

    u8 mic_con_num = get_bis_connected_num();

    u8 data[1];
    data[0] = mic_con_num;
    tws_api_send_data_to_sibling(data, 1, TWS_FUNC_ID_MIC_SYNC);

    r_printf("tws local dev connect mic num is %d\n", mic_con_num);
}
#endif

int le_audio_sync_tws_event_handler(int *msg)
{
    struct tws_event *evt = (struct tws_event *)msg;
    u8 role = evt->args[0];
    u8 state = evt->args[1];
    u8 *bt_addr = evt->args + 3;
    u8 addr[6];

    printf(">>>>>>>>>>>>>>>>>>>>> le_auido_sync_tws_event_handler %d\n", evt->event);
    printf("tws role: %s\n", (tws_api_get_role() == TWS_ROLE_MASTER) ? "master" : "slave");
    switch (evt->event) {
    case TWS_EVENT_CONNECTED:
#if (TCFG_KBOX_1T3_MODE_EN)
#if (TCFG_KBOX_1T3_WITH_TWS_MODE == 1)   //只有一边连两个mic，话筒单边出声
        le_audio_tws_sync_mic_status();
#elif (TCFG_KBOX_1T3_WITH_TWS_MODE == 2) //两边各自mic，两边各自出已连接的话筒声音
        app_send_message(APP_MSG_WIRELESS_MIC_CLOSE, 0);
        app_send_message(APP_MSG_WIRELESS_MIC_OPEN, 1);
#elif (TCFG_KBOX_1T3_WITH_TWS_MODE == 3) //两边都连两个相同mic，两边都出一样的两个话筒声音
        //不支持TWS主从切换
        tws_api_auto_role_switch_disable();
        app_send_message(APP_MSG_WIRELESS_MIC_CLOSE, 0);
        if (config_tws_bst_monitor_param & BIT(0)) {
            if (tws_api_get_role() == TWS_ROLE_MASTER) {
                bigrx_monitor_enable(0);
                tws_m_bst_monitor_init();
            } else {
                bigrx_monitor_enable(1);
                tws_s_bst_monitor_init();
            }
        }
        app_send_message(APP_MSG_WIRELESS_MIC_OPEN, 1);
#endif
#endif

        break;
    case TWS_EVENT_CONNECTION_TIMEOUT:
        break;
    case TWS_EVENT_CONNECTION_DETACH:
        /*
         * TWS连接断开
         */
        if (app_var.goto_poweroff_flag) {
            break;
        }


#if (TCFG_KBOX_1T3_MODE_EN)
#if (TCFG_KBOX_1T3_WITH_TWS_MODE == 1)   //只有一边连两个mic，话筒单边出声
        //恢复被关闭的主机或从机的无线麦传输
        u8 local_mic_con_num = get_bis_connected_num();
        if (role == TWS_ROLE_SLAVE && !get_broadcast_role()) {
            r_printf("\n\ntws slave working mic open\n\n");
            le_audio_working_status_switch(1);
        } else if (role == TWS_ROLE_MASTER && !get_broadcast_role()) {
            r_printf("\n\ntws master working mic open\n\n");
            le_audio_working_status_switch(1);
        }
#elif (TCFG_KBOX_1T3_WITH_TWS_MODE == 2) //两边各自连mic，两边各自出已连接的话筒声音
        //主从机重新开关无线mic蓝牙传输，重新设置连接mic的额数量
        app_send_message(APP_MSG_WIRELESS_MIC_CLOSE, 0);
        app_send_message(APP_MSG_WIRELESS_MIC_OPEN, 1);

#elif (TCFG_KBOX_1T3_WITH_TWS_MODE == 3) //两边都连两个相同mic，两边都出一样的两个话筒声音
        if (config_tws_bst_monitor_param & BIT(0)) {
            if (role == TWS_ROLE_MASTER) {
                bigrx_monitor_enable(0);
                tws_m_bst_monitor_exit();
            } else {
                app_send_message(APP_MSG_WIRELESS_MIC_CLOSE, 0);
                bigrx_monitor_enable(0);
                tws_s_bst_monitor_exit();
                app_send_message(APP_MSG_WIRELESS_MIC_OPEN, 1);
            }
        }
#endif
#endif


        break;
    case TWS_EVENT_MONITOR_START:
        break;
    case TWS_EVENT_PHONE_LINK_DETACH:
        /*
         * 跟手机的链路LMP层已完全断开, 只有tws在连接状态才会收到此事件
         */
        break;
    case TWS_EVENT_ROLE_SWITCH:
        break;
    }
    return 0;
}

APP_MSG_HANDLER(le_audio_tws_msg_handler) = {
    .owner      = 0xff,
    .from       = MSG_FROM_TWS,
    .handler    = le_audio_sync_tws_event_handler,
};
#endif



#endif
