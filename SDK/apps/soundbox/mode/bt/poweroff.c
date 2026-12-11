#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".poweroff.data.bss")
#pragma data_seg(".poweroff.data")
#pragma const_seg(".poweroff.text.const")
#pragma code_seg(".poweroff.text")
#endif
#include "classic/hci_lmp.h"
#include "btstack/avctp_user.h"

#include "app_config.h"
#include "app_tone.h"
#include "app_main.h"
#include "soundbox.h"
#include "a2dp_player.h"
#include "esco_player.h"
#include "idle.h"
#include "app_charge.h"
#include "bt_slience_detect.h"
#include "poweroff.h"
#include "bt_background.h"
#include "le_broadcast.h"
#include "app_le_broadcast.h"
#include "app_le_connected.h"
#include "mic_effect.h"

#if(TCFG_USER_TWS_ENABLE == 0)
#define LOG_TAG             "[POWEROFF]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"
#include "user_Public.h"



static u16 g_poweroff_timer = 0;
static u16 g_bt_detach_timer = 0;
static bool g_bt_stack_detached;

static void sys_auto_shut_down_deal(void *priv);


void sys_auto_shut_down_disable(void)
{
#if TCFG_AUTO_SHUT_DOWN_TIME
    u32 rets_addr;
    __asm__ volatile("%0 = rets ;" : "=r"(rets_addr));
    log_info("sys_auto_shut_down_disable,rets:0x%x\n", rets_addr);

    if (g_poweroff_timer) {
        sys_timeout_del(g_poweroff_timer);
        g_poweroff_timer = 0;
    }
#endif
}

void sys_auto_shut_down_enable(void)
{
#if TCFG_AUTO_SHUT_DOWN_TIME
    u32 rets_addr;
    __asm__ volatile("%0 = rets ;" : "=r"(rets_addr));

#if TCFG_BT_BACKGROUND_ENABLE
    if (bt_background_active()) {
        log_error("sys_auto_shut_down_enable cannot in background\n");
        return;
    }
#endif

    //经典蓝牙连上后不能关闭自动关机
    struct app_mode *mode = app_get_current_mode();
    ASSERT(mode);
    if ((mode->name == APP_MODE_BT) &&
        (bt_get_connect_status() != BT_STATUS_WAITINT_CONN)) {
        log_error("sys_auto_shut_down_enable cannot in bredr connected\n");
        return;
    }

    //bis发射或者正在监听时不能自动关机
#if (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN)
    if ((get_broadcast_role() == BROADCAST_ROLE_TRANSMITTER) || (get_receiver_connected_status())) {
        log_error("sys_auto_shut_down_enable cannot in le audio open\n");
        return;
    }
#endif

    //cis连接时不能自动关机
#if (LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN)
    if (app_get_connected_role() && (!(app_get_connected_role() & BIT(7)))) {
        log_error("sys_auto_shut_down_enable cannot in le audio open\n");
        return;
    }
#endif

    log_info("sys_auto_shut_down_enable, rets:0x%x", rets_addr);

    if (g_poweroff_timer == 0) {
        g_poweroff_timer = sys_timeout_add(NULL, sys_auto_shut_down_deal,
                                           app_var.auto_off_time * 1000);
    }
#endif
}

extern bool powerbykey;
static void sys_auto_shut_down_deal(void *priv)
{
	if(USBCHGFG || (UserPwmLed_ReturnMode() != 0))
	{
		sys_auto_shut_down_disable();
		powerbykey = 1;
		app_send_message(APP_MSG_GOTO_MODE, APP_MODE_IDLE);
		return;
	}
    sys_enter_soft_poweroff(POWEROFF_NORMAL);
}


static int poweroff_app_event_handler(int *msg)
{
    switch (msg[0]) {
    case APP_MSG_BT_IN_PAIRING_MODE:
        if (msg[1] == 0) {
            sys_auto_shut_down_enable();
        }
        break;
    }
    return 0;
}
APP_MSG_HANDLER(poweroff_app_msg_entry) = {
    .owner      = 0xff,
    .from       = MSG_FROM_APP,
    .handler    = poweroff_app_event_handler,
};


static int poweroff_btstack_event_handler(int *_event)
{
    struct bt_event *bt = (struct bt_event *)_event;

    switch (bt->event) {
    case BT_STATUS_SECOND_CONNECTED:
    case BT_STATUS_FIRST_CONNECTED:
        sys_auto_shut_down_disable();
        break;
    }
    return 0;
}
APP_MSG_HANDLER(poweroff_btstack_msg_stub) = {
    .owner      = 0xff,
    .from       = MSG_FROM_BT_STACK,
    .handler    = poweroff_btstack_event_handler,
};

static void wait_exit_btstack_flag(void *_reason)
{
    int reason = (int)_reason;

    if (g_bt_stack_detached || (!a2dp_player_runing() && !esco_player_runing())) {
        if (!g_bt_stack_detached) {
            lmp_hci_reset();
            os_time_dly(2);
            g_bt_stack_detached = true;
        }
        if (reason == POWEROFF_NORMAL) {
            int msg[] = {APP_MSG_GOTO_MODE, APP_MODE_IDLE, IDLE_MODE_PLAY_POWEROFF};
            if (app_send_message_from(MSG_FROM_APP, sizeof(msg), msg) != OS_NO_ERR) {
                return;
            }
        }
        sys_timer_del(g_bt_detach_timer);
        g_bt_detach_timer = 0;

        switch (reason) {
        case POWEROFF_NORMAL:
            log_info("task_switch to idle...\n");
            break;
        case POWEROFF_RESET:
            log_info("cpu_reset!!!\n");
            cpu_reset();
            break;
        case POWEROFF_POWER_KEEP:
#if TCFG_CHARGE_ENABLE
            app_charge_power_off_keep_mode();
#endif
            break;
        }
    } else {
        if (++app_var.goto_poweroff_cnt > 200) {
            log_info("cpu_reset!!!\n");
            cpu_reset();
        }
        printf("wait_poweroff_cnt: %d\n", app_var.goto_poweroff_cnt);
    }
}

void sys_enter_soft_poweroff_wrapper(void *priv)
{
    enum poweroff_reason reason = POWEROFF_NORMAL;
    sys_enter_soft_poweroff(reason);
}

void sys_enter_soft_poweroff(enum poweroff_reason reason)
{
    log_info("sys_enter_soft_poweroff: %d\n", reason);

    if (app_var.goto_poweroff_flag) {
        return;
    }

    app_var.goto_poweroff_flag = 1;
    app_var.goto_poweroff_cnt = 0;
    g_bt_stack_detached = false;
    sys_auto_shut_down_disable();

#if TCFG_APP_BT_EN
    void bt_sniff_disable();
    bt_sniff_disable();
#endif

    bt_stop_a2dp_slience_detect(NULL);

#if TCFG_MIC_EFFECT_ENABLE
    if (mic_effect_player_runing()) {
        mic_effect_player_close();
    }
#endif

#if (TCFG_KBOX_1T3_MODE_EN && (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN))
    app_broadcast_close(APP_BROADCAST_STATUS_STOP);
    app_broadcast_uninit();
#endif

#if (TCFG_KBOX_1T3_MODE_EN && (LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN))
    app_connected_close_all(APP_CONNECTED_STATUS_STOP);
    app_connected_uninit();
#endif

    app_send_message(APP_MSG_POWER_OFF, 0);

    bt_cmd_prepare(USER_CTRL_POWER_OFF, 0, NULL);

#if (SYS_DEFAULT_VOL == 0)
    syscfg_write(CFG_SYS_VOL, &app_var.music_volume, 2);
#endif

    g_bt_detach_timer = sys_timer_add((void *)reason, wait_exit_btstack_flag, 50);
}
#endif
