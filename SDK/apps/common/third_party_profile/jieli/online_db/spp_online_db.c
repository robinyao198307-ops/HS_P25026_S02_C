#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".spp_online_db.data.bss")
#pragma data_seg(".spp_online_db.data")
#pragma const_seg(".spp_online_db.text.const")
#pragma code_seg(".spp_online_db.text")
#endif

#include "app_config.h"
#include "app_action.h"

#include "system/includes.h"
#include "spp_user.h"
#include "string.h"
#include "circular_buf.h"
#include "bt_common.h"
#include "online_db_deal.h"
#include "spp_online_db.h"
#include "classic/tws_api.h"
#include "cfg_tool.h"

#if (TCFG_ANC_TOOL_DEBUG_ONLINE && TCFG_AUDIO_ANC_ENABLE)
#include "app_anctool.h"
#endif


#if 0
extern void printf_buf(u8 *buf, u32 len);
#define log_info          printf
#define log_info_hexdump  printf_buf
#else
#define log_info(...)
#define log_info_hexdump(...)
#endif

#if APP_ONLINE_DEBUG

static struct db_online_api_t *db_api;
static struct spp_operation_t *spp_api = NULL;
static u8 spp_state;

#define ONLINE_SPP_CONNECT      0x0A
#define ONLINE_SPP_DISCONNECT   0x0B
#define ONLINE_SPP_DATA         0x0C
void tws_online_spp_send(u8 cmd, u8 *_data, u16 len, u8 tx_do_action);
int online_spp_send_data(u8 *data, u16 len)
{
    if (spp_api) {
        /* log_info("spp_api_tx(%d) \n", len); */
        /* log_info_hexdump(data, len); */
        return spp_api->send_data(NULL, data, len);
    }
    return SPP_USER_ERR_SEND_FAIL;
}

int online_spp_send_data_check(u16 len)
{
    if (spp_api) {
        if (spp_api->busy_state()) {
            return 0;
        }
    }
    return 1;
}

static void online_spp_state_cbk(u8 state)
{
    spp_state = state;
    switch (state) {
    case SPP_USER_ST_CONNECT:
        log_info("SPP_USER_ST_CONNECT ~~~\n");
        tws_online_spp_send(ONLINE_SPP_CONNECT, &state, 1, 1);
        break;

    case SPP_USER_ST_DISCONN:
        log_info("SPP_USER_ST_DISCONN ~~~\n");
        tws_online_spp_send(ONLINE_SPP_DISCONNECT, &state, 1, 1);
        break;

    default:
        break;
    }

}

static void online_spp_send_wakeup(void)
{
    /* putchar('W'); */
    db_api->send_wake_up();
}

static void online_spp_recieve_cbk(void *priv, u8 *buf, u16 len)
{
    log_info("spp_api_rx(%d) \n", len);
    /* log_info_hexdump(buf, len); */
    tws_online_spp_send(ONLINE_SPP_DATA, buf, len, 1);
}

void online_spp_init(void)
{
    log_info("spp_file: %s", __FILE__);
    spp_state = 0;
    spp_get_operation_table(&spp_api);
    spp_api->regist_recieve_cbk(0, online_spp_recieve_cbk);
    spp_api->regist_state_cbk(0, online_spp_state_cbk);
    spp_api->regist_wakeup_send(NULL, online_spp_send_wakeup);
    db_api = app_online_get_api_table();
}

static void tws_online_spp_in_task(u8 *data)
{
    printf("tws_online_spp_in_task");
    u16 data_len = little_endian_read_16(data, 2);
    switch (data[0]) {
    case ONLINE_SPP_CONNECT:
        puts("ONLINE_SPP_CONNECT000\n");
        db_api->init(DB_COM_TYPE_SPP);
        db_api->register_send_data(online_spp_send_data);
#if (TCFG_ANC_TOOL_DEBUG_ONLINE && TCFG_AUDIO_ANC_ENABLE)
        app_anctool_spp_connect();
#endif
        break;
    case ONLINE_SPP_DISCONNECT:
        puts("ONLINE_SPP_DISCONNECT000\n");
        db_api->exit();
#if (TCFG_ANC_TOOL_DEBUG_ONLINE && TCFG_AUDIO_ANC_ENABLE)
        app_anctool_spp_disconnect();
#endif
        break;
    case ONLINE_SPP_DATA:
        puts("ONLINE_SPP_DATA0000\n");
        log_info_hexdump(&data[4], data_len);
#if (TCFG_ANC_TOOL_DEBUG_ONLINE && TCFG_AUDIO_ANC_ENABLE)
        if (app_anctool_spp_rx_data(&data[4], data_len)) {
            free(data);
            return;
        }
#endif
#if TCFG_CFG_TOOL_ENABLE
        cfg_tool_combine_rx_data(&data[4], data_len);
        free(data);
        return;
#endif
        db_api->packet_handle(&data[4], data_len);

        //loop send data for test
        /* if (online_spp_send_data_check(data_len)) { */
        /*online_spp_send_data(&data[4], data_len);*/
        /* } */
        break;
    }
    free(data);
}

static void tws_online_spp_callback(u8 *data, u16 len)
{
    int msg[4];

    u8 *buf = malloc(len);
    if (!buf) {
        return;
    }
    memcpy(buf, data, len);

    msg[0] = (int)tws_online_spp_in_task;
    msg[1] = 1;
    msg[2] = (int)buf;
    os_taskq_post_type("app_core", Q_CALLBACK, 3, msg);
}

static void tws_online_spp_data_in_irq(void *_data, u16 len, bool rx)
{
    u8 *data = (u8 *)_data;

    if (data[1] == 0 && !rx) {
        return;
    }
    tws_online_spp_callback(data, len);
}
REGISTER_TWS_FUNC_STUB(tws_online_spp_player_stub) = {
    .func_id = 0x096A5E82,
    .func = tws_online_spp_data_in_irq,
};

void tws_online_spp_send(u8 cmd, u8 *_data, u16 len, u8 tx_do_action)
{
    u8 *data = malloc(len + 4 + 4);
    data[0] = cmd;
    data[1] = tx_do_action;
    little_endian_store_16(data, 2, len);
    memcpy(data + 4, _data, len);
#if TCFG_USER_TWS_ENABLE
    int err = tws_api_send_data_to_sibling(data, len + 4, 0x096A5E82);
    if (err) {
        tws_online_spp_in_task(data);
    } else {
        free(data);
    }
#else
    tws_online_spp_in_task(data);
#endif
}
#endif

