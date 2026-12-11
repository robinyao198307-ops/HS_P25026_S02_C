#include "includes.h"
#include "ui/ui_api.h"
#include "led_lyric.h"

#if (TCFG_UI_ENABLE && (CONFIG_UI_STYLE == STYLE_JL_LED_LYRICS))

static void lrc_show_power_off(void)
{
    u8 buf[50] = {"POWER OFF"};
    lyrics_update_font(buf, strlen((char *)buf), NULL);
}

static void lrc_clear_show(void)
{
    lyrics_update_font((u8 *)" ", 1, NULL);
}

static void lyric_ui_power_off_main(void) //主界面显示
{
    lrc_show_power_off();
    os_time_dly(100);
    lrc_clear_show();
}

const struct lyric_ui_dis lyric_power_off_main = {
    .lyric_ui      = LED_LYRICS_POWER_OFF_MENU_MAIN,
    .lyric_open    = NULL,
    .lyric_ui_main = lyric_ui_power_off_main,
    .lyric_ui_user = NULL,
    .lyric_close   = NULL,
};

#endif
