#include "user_Public.h"
#include "system/includes.h"
#include "music/music_player.h"
#include "music/breakpoint.h"
#include "app_action.h"
#include "app_main.h"
#include "soundbox.h"
#include "tone_player.h"
#include "key_event_deal.h"
#include "audio_config.h"
#include "bt_background.h"
#include "default_event_handler.h"
#include "app_online_cfg.h"
#include "system/event.h"
#include "app_music.h"
#include "app_tone.h"
#include "dev_status.h"
#include "effect/effects_default_param.h"
#include "scene_switch.h"
#include "mic_effect.h"
#include "audio_config_def.h"
#include "app_le_broadcast.h"
#include "app_le_connected.h"
#include "rgb_led_spi_demo.h"


#if (TCFG_APP_USERTEST_EN)
//volatile u32 UserStateFlag;


static void  usertest_tone_play_end_callback(void *priv, int flag)
{
    u32 index = (u32)priv;

    if (false == app_in_mode(APP_MODE_USERTEST)) {
        printf("tone callback task out \n");
        return;
    }

    switch (index) {
    case 1:
        ///提示音播放结束， 启动播放器播放
        break;
    default:
        break;
    }
}


static void app_usertest_init(void)
{
	int ret = 0;
	printf("~~~~~~%s~~~line %d~~~\n",__func__,__LINE__);
	tone_player_stop();
	ret = play_tone_file_callback(usertone_table[TEST_MODE], NULL, NULL);
	UserTest_LEDOnTest();
	app_send_message(APP_MSG_ENTER_MODE, APP_MODE_USERTEST);
}



void app_usertest_exit()
{
    app_set_current_mode(app_get_mode_by_name(APP_MODE_NULL));        //这里把MODE设置成NULL，防止快速切模式的时候提示音还没播完已经退出当前模式，在提示音回调里还继续开广播
	UserTest_LEDOOffTest();
    app_send_message(APP_MSG_EXIT_MODE, APP_MODE_USERTEST);
}


int play_files_callback11(void *priv, enum stream_event event)
{
    if (event == STREAM_EVENT_STOP) {
        // 提示音播放结束，do something
        UserPwmLed_Switch();
    }
    return 0;
}

int play_files_callback22(void *priv, enum stream_event event)
{
    if (event == STREAM_EVENT_STOP) {
        // 提示音播放结束，do something
        UserTest_PlayVersion();
    }
    return 0;
}


int usertest_app_msg_handler(int *msg)
{

	if (false == app_in_mode(APP_MODE_USERTEST)) {
		return 0;
	}
	switch (msg[0]) {
	case USER_TESTKEY0_S:
		printf("USER_TESTKEY0_S\n");
		UserTest_PlayKey(0,NULL,play_files_callback11);
//		UserPwmLed_Switch();
//		play_tone_file_callback(usertone_table[TEST_KEY_0 + 0], NULL, play_files_callback11);
		break;
	case USER_TESTKEY0_L:
		break;
	case USER_TESTKEY0_H:
		break;

	case USER_TESTKEY1_S:
		printf("USER_TESTKEY1_S\n");
//		UserTest_PlayKey(1,NULL,UserTest_PlayVersion);
		play_tone_file_callback(usertone_table[TEST_KEY_0 + 1], NULL,play_files_callback22);
		break;
	case USER_TESTKEY1_L:
//		UserTest_PlayVersion();
		break;
	case USER_TESTKEY1_H:
		break;

	case USER_TESTKEY2_S:
		printf("USER_TESTKEY2_S\n");
		UserTest_PlayKey(2,NULL,NULL);
		break;
	case USER_TESTKEY2_L:
		userfromtestmode = 1;
		app_send_message(APP_MSG_GOTO_MODE, APP_MODE_BT);
		break;
	case USER_TESTKEY2_H:
		break;

	case USER_TESTKEY3_S:
		printf("USER_TESTKEY3_S\n");
		UserTest_PlayKey(3,NULL,NULL);
		break;
	case USER_TESTKEY3_L:
		break;
	case USER_TESTKEY3_H:
		break;

	case USER_TESTKEY4_S:
		printf("USER_TESTKEY4_S\n");
		UserTest_PlayKey(4,NULL,NULL);
		break;
	case USER_TESTKEY4_L:
		break;
	case USER_TESTKEY4_H:
		break;

	case USER_TESTKEY5_S:
		printf("USER_TESTKEY5_S\n");
		break;
	case USER_TESTKEY5_L:
		break;
	case USER_TESTKEY5_H:
		break;
	default:
		app_common_key_msg_handler(msg);
		break;
	}
	return 0;
}


struct app_mode *app_enter_usertest_mode(int arg)
{
    int msg[16];
    struct app_mode *next_mode;

    app_usertest_init();

    while (1) {
        if (!app_get_message(msg, ARRAY_SIZE(msg), usertest_mode_key_table)) {
            continue;
        }
        next_mode = app_mode_switch_handler(msg);
        if (next_mode) {
            break;
        }

        switch (msg[0]) {
        case MSG_FROM_APP:
            usertest_app_msg_handler(msg + 1);
            break;
        case MSG_FROM_DEVICE:
            break;
        }

        app_default_msg_handler(msg);
    }

    app_usertest_exit();

    return next_mode;
}




static int usertest_mode_try_enter(int arg)
{
	return 0;
}

static int usertest_mode_try_exit(int arg)
{
	return 0;
}


static const struct app_mode_ops usertest_mode_ops = {
    .try_enter      = usertest_mode_try_enter,
    .try_exit       = usertest_mode_try_exit,
};



REGISTER_APP_MODE(usertest_mode) = {
    .name   = APP_MODE_USERTEST,
    .index  = APP_MODE_USERTEST_INDEX,
    .ops    = &usertest_mode_ops,
};



#else

void app_usertest_task(void)
{

}
#endif//USER_TASK_ON


