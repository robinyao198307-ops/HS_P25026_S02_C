#include "includes.h"
#include "ui/ui_api.h"
#include "avctp_user.h"
#include "led_lyric.h"

#if (TCFG_APP_BT_EN)

#if (TCFG_UI_ENABLE && (CONFIG_UI_STYLE == STYLE_JL_LED_LYRICS))

struct lrc_show_bt_music bt_music_info = {0};
static u8 bt_music_state = 0;
static u8 lrc_show_bt_ignore = 0;

static void lrc_show_bt(void)
{
    u8 buf[50] = {"BT TASK"};
    lyrics_update_font(buf, strlen((char *)buf), NULL);
}

static void lrc_show_call(void)
{
    u8 buf[50] = {"BT CALLING"};
    lyrics_update_font(buf, strlen((char *)buf), NULL);
}

static void lyric_ui_bt_open(void)
{
    os_mutex_create(&bt_music_info.mutex);
    lyric_ui_set_auto_reflash(500);//设置主页500ms自动刷新
}

void lrc_bt_muisc_state_clr(void)
{
    lrc_show_bt_ignore = 0;
    bt_music_state = 0;
}

void bt_rx_acrvp_track_state(u8 state)
{
    switch (state) {
    case 0:
        bt_music_state = 1;   //音乐软件打开
        break;

    case 0xff:
        bt_music_state = 0;   //音乐软件关闭
        break;

    default:
        bt_music_state = 0;   //音乐软件未知状态
        break;
    }
}

static void lyric_ui_close_bt(void)
{
    os_mutex_del(&bt_music_info.mutex, 0);
}

static void lyric_ui_bt_main(void) //主界面显示
{
    if (BT_STATUS_TAKEING_PHONE == bt_get_connect_status()) {
        lrc_show_call();
    } else if ((BT_STATUS_PLAYING_MUSIC == bt_get_connect_status()) || (bt_music_state == 1)) {
        os_mutex_pend(&bt_music_info.mutex, 0);
        lyrics_update_font(bt_music_info.lyric_info, bt_music_info.lyric_len, NULL);
        os_mutex_post(&bt_music_info.mutex);
    } else {
        lrc_show_bt();
    }

}

static int lyric_ui_bt_user(u8 menu, u32 arg)//子界面显示 //返回true不继续传递 ，返回false由common统一处理
{
    int ret = true;
    switch (menu) {
    case MENU_BT:
        if ((bt_a2dp_get_status() == BT_MUSIC_STATUS_STARTING) || (bt_music_state == 1)) {
            return ret;
        }
        lrc_show_bt();
        break;
    default:
        ret = false;
    }

    return ret;

}

const struct lyric_ui_dis lyric_bt_main = {
    .lyric_ui      = LED_LYRICS_BT_MENU_MAIN,
    .lyric_open    = lyric_ui_bt_open,
    .lyric_ui_main = lyric_ui_bt_main,
    .lyric_ui_user = lyric_ui_bt_user,
    .lyric_close   = lyric_ui_close_bt,
};

#endif
#endif
