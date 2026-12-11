#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".idle_app_msg_handler.data.bss")
#pragma data_seg(".idle_app_msg_handler.data")
#pragma const_seg(".idle_app_msg_handler.text.const")
#pragma code_seg(".idle_app_msg_handler.text")
#endif
#include "key_driver.h"
#include "app_main.h"
#include "init.h"
#include "idle.h"

#include "user_Public.h"
extern bool KeyRelase;
bool touchlock = 0;

int idle_app_msg_handler(int *msg)
{
    if (false == app_in_mode(APP_MODE_IDLE)) {
        return 0;
    }

    switch (msg[0]) {
    case APP_MSG_KEY_POWER_ON:
    case APP_MSG_KEY_POWER_ON_HOLD:
	    KeyRelase = 1;
        idle_key_poweron_deal(msg[0]);
        break;
    case CUS_KEY1_S:
		printf("CUS_KEY1_S\n"); //夜灯键
		if(!touchlock)
		{
			UserPwmLed_Switch();
		}
		break;
	case CUS_KEY1_L:
		printf("CUS_KEY1_L\n");
		UserPwmLed_Long();
		break;
	case CUS_KEY1_H:
		printf("CUS_KEY1_H\n");
		UserPwmLed_Ing();
		break;
	case CUS_KEY3_S:
		printf("CUS_KEY3_S\n");
		app_send_message(APP_MSG_MUSIC_PP,0);
		break;
	case CUS_KEY3_L:
		printf("CUS_KEY3_L\n");
		app_send_message(APP_MSG_KEY_POWER_ON,0);
		break;
	case CUS_KEY3_H:
		printf("CUS_KEY3_H\n");
		app_send_message(APP_MSG_KEY_POWER_ON_HOLD,0);
		break;
	case CUS_KEY3_5TH:
		app_send_message(APP_MSG_GOTO_MODE, APP_MODE_USERTEST);
		break;
    default:
        break;
    }

    return 0;
}

