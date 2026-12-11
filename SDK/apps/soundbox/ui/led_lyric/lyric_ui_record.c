#include "ui/ui_api.h"
#include "led_lyric.h"

#if TCFG_APP_RECORD_EN

#if (TCFG_UI_ENABLE && (CONFIG_UI_STYLE == STYLE_JL_LED_LYRICS))

static void lrc_show_record(void)
{
    u8 buf[50] = {"RECORD TASK"};
    lyrics_update_font(buf, strlen((char *)buf), NULL);
}

static void lrc_show_record_time(int time)
{
    u8 buf[50] = {0};
    u8 Min = (u8)(time / 60 % 60);
    u8 Sec = (u8)(time % 60);
    sprintf((char *)buf, "REC  %02d:%02d", Min, Sec);
    lyrics_update_font(buf, strlen((char *)buf), NULL);
}

static void lrc_record_play_time(int time)
{
    u8 buf[50] = {0};
    u8 Min = (u8)(time / 60 % 60);
    u8 Sec = (u8)(time % 60);
    sprintf((char *)buf, "PLAY  %02d:%02d", Min, Sec);
    lyrics_update_font(buf, strlen((char *)buf), NULL);
}

static void lyric_ui_record_open(void)
{
    lyric_ui_set_auto_reflash(500);//设置主页500ms自动刷新
}

static void lyric_ui_close_record(void)
{
    //lyrics_hide_update();
}

static void lyric_ui_record_main(void) //主界面显示
{
    int time = 0;
    if (recorder_is_encoding()) {
        time = recorder_get_encoding_time();
        lrc_show_record_time(time);
    } else {
        time = record_file_get_total_time() - record_file_dec_get_cur_time();
        lrc_record_play_time(time);
    }
}

static int lyric_ui_record_user(u8 menu, u32 arg)//子界面显示 //返回true不继续传递 ，返回false由common统一处理
{
    int ret = true;
    switch (menu) {
    default:
        ret = false;
        break;
    }
    return ret;

}


const struct lyric_ui_dis lyric_record_main = {
    .lyric_ui      = LED_LYRICS_RECORD_MENU_MAIN,
    .lyric_open    = lyric_ui_record_open,
    .lyric_ui_main = lyric_ui_record_main,
    .lyric_ui_user = lyric_ui_record_user,
    .lyric_close   = lyric_ui_close_record,
};

#endif
#endif
