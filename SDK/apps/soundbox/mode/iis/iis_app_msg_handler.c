#include "key_driver.h"
#include "app_main.h"
#include "init.h"
#include "ui/ui_api.h"
#include "ui_manage.h"
#include "audio_config.h"
#include "media/includes.h"
#include "system/includes.h"
#include "iis_player.h"
#include "iis.h"
#include "app_le_broadcast.h"
#include "app_le_connected.h"
#include "le_broadcast.h"

#if TCFG_APP_IIS_EN

int iis_app_msg_handler(int *msg)
{
    const struct key_remap_table *table;

    if (false == app_in_mode(APP_MODE_IIS)) {
        return 0;
    }

    printf("iis_app_msg type:0x%x", msg[0]);
#if  LEA_BIG_CTRLER_RX_EN && (LEA_BIG_FIX_ROLE==2)) && !TCFG_KBOX_1T3_MODE_EN
    if (get_broadcast_connect_status() &&  \
        (msg_type == APP_MSG_MUSIC_PP  \
         || msg_type == APP_MSG_MUSIC_NEXT || msg_type == APP_MSG_MUSIC_PREV
#if LEA_BIG_VOL_SYNC_EN
         || msg_type == APP_MSG_VOL_UP || msg_type == APP_MSG_VOL_DOWN
#endif
        )) {

        printf("BIS receiving state does not support the event %d", msg_type);

        return 0;

    }
#endif


    switch (msg[0]) {
    case APP_MSG_CHANGE_MODE:
        printf("app msg key change mode\n");
        app_send_message(APP_MSG_GOTO_NEXT_MODE, 0);
        break;
    case APP_MSG_IIS_START:
        printf("app msg iis start\n");

#if (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN)
        if (app_broadcast_deal(BROADCAST_APP_MODE_ENTER) > 0) {
            break;
        }
#endif

#if (LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN)
        if (app_connected_deal(CONNECTED_APP_MODE_ENTER) > 0) {
            break;
        }
#endif

        iis_start();
        /* UI_REFLASH_WINDOW(true);//刷新主页并且支持打断显示 */
        break;
    case APP_MSG_MUSIC_PP:
        iis_volume_pp();
        break;
    case APP_MSG_VOL_UP:
        iis_key_vol_up();
        break;
    case APP_MSG_VOL_DOWN:
        iis_key_vol_down();
        break;
    case APP_MSG_PITCH_UP:
        break;
    case APP_MSG_PITCH_DOWN:
        break;
    default:
        app_common_key_msg_handler(msg);
        break;
    }

    return 0;
}



#endif


