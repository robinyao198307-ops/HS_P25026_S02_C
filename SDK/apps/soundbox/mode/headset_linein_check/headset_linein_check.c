#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".headset_linein_check.data.bss")
#pragma data_seg(".headset_linein_check.data")
#pragma const_seg(".headset_linein_check.text.const")
#pragma code_seg(".headset_linein_check.text")
#endif


#include "app_main.h"
#include "system/includes.h"
#include "app_action.h"
#include "default_event_handler.h"
#include "soundbox.h"
#include "headset_linein_check.h"
#include "linein_dev.h"

#define LOG_TAG             "[APP_HEADSET_LINEIN_CHECK]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

#if ((TCFG_PRODUCT_HEADSET_EN) && (TCFG_LINEIN_MULTIPLEX_WITH_SD) && (TCFG_APP_LINEIN_EN))

static int app_headset_linein_check_init(int param);
void app_headset_linein_check_exit();

static int headset_linein_check_timer = 0;

struct app_mode *app_enter_headset_linein_check_mode(int arg)
{
    int msg[16];
    struct app_mode *next_mode;

    app_headset_linein_check_init(arg);

    while (1) {
        if (!app_get_message(msg, ARRAY_SIZE(msg), NULL)) {
            continue;
        }
        next_mode = app_mode_switch_handler(msg);
        if (next_mode) {
            break;
        }

        switch (msg[0]) {
        case MSG_FROM_APP:
            break;
        case MSG_FROM_DEVICE:
            break;
        }

        app_default_msg_handler(msg);
    }

    app_headset_linein_check_exit();

    return next_mode;
}


void app_headset_linein_check_err(void *priv)
{
    printf("\n\ncheck timeout , goto next mode \n\n\n");
    /* linein_detect_timer_add(50); */
    app_send_message(APP_MSG_GOTO_NEXT_MODE, 0);
}

static int app_headset_linein_check_init(int param)
{
    log_info("headset_linein_check_mode_enter: %d\n", param);
    /* linein_detect_timer_del(); */
    headset_linein_check_timer =  sys_timeout_add(NULL, app_headset_linein_check_err, 500);
    return 0;
}

void app_headset_linein_check_exit()
{
    if (headset_linein_check_timer) {
        sys_timer_del(headset_linein_check_timer);
        headset_linein_check_timer = 0;
    }
}

static int headset_linein_check_mode_try_enter(int arg)
{
    return 0;
}

static int headset_linein_check_mode_try_exit()
{
    return 0;
}

static const struct app_mode_ops headset_linein_check_mode_ops = {
    .try_enter          = headset_linein_check_mode_try_enter,
    .try_exit           = headset_linein_check_mode_try_exit,
};

REGISTER_APP_MODE(headset_linein_check_mode) = {
    .name   = APP_MODE_HEADSET_LINEIN_CHECK,
    .index  = APP_MODE_HEADSET_LINEIN_CHECK_INDEX,
    .ops    = &headset_linein_check_mode_ops,
};

#endif
