#ifndef __USER_PUBLIC_H__
#define __USER_PUBLIC_H__


#include "asm/spi_hw.h"
#include "spi.h"
#include "system/includes.h"
#include "sdk_config.h"
#include "generic/typedef.h"
#include "rgb_led_spi_demo.h"
#include "timer.h"
#include "gpio.h"
#include "asm/mcpwm.h"
#include "clock.h"
#include "spinlock.h"
#include "app_main.h"
#include "app_task.h"
#include "app_msg.h"
#include "tone_player.h"
#include "gptimer.h"



#include "user_define.h"
#include "user_io.h"
#include "user_rgb.h"
#include "user_pwmled.h"
#include "user_common.h"
#include "user_init.h"
#include "user_timer.h"
#include "user_signled.h"
#include "user_energy.h"
#include "user_test.h"
#include "user_bleservice.h"
#include "user_wcd.h"

#define WORKMODE_INIT 		 (0)
#define WORKMODE_CLOCKSHOW   (0x01)
#define WORKMODE_ALARM1SHOW  (0x02)
#define WORKMODE_ALARM2SHOW  (0x03)
#define WORKMODE_TESTMODE 	 (0x04)
#define WORKMODE_VERSIONMODE (0x05)
#define WORKMODE_FMMODE 	 (0x06)
#define WORKMODE_VOLUME      (0x08)
#define WORKMODE_ALARMVOLUME (0x09)
#define WORKMODE_1224SHOW    (0x0A)
#define WORKMODE_NORMALMAX   (0x0B)

#define WORKMODE_CLOCKSET    (0x0C)
#define WORKMODE_ALARM1SET   (0x0D)
#define WORKMODE_ALARM2SET   (0x0E)
#define WORKMODE_1224HSET    (0x0F)

#define MINIMODE_INIT 				(0)
//#define MINIMODE_TOMOTOCLOCKSHOW	(0x01)
//#define MINIMODE_TOMOTOCLOCKSET 	(0x02)


#define USERALARMVOICE1		IDEX_TONE_RECORD
//#define USERALARMVOICE2		IDEX_TONE_MUSIC
#define USERVOICE1			IDEX_TONE_PC
//#define USERVOICE2		IDEX_TONE_PC

//typedef enum {
//	kbKeyMode = 0, kbKeySwitch, kbKeyAdd, kbKeySub,
//	kbNULL,
//	MAX_KEY_NUM
//} T_eKEY_ID;


extern bool USBCHGFG;


typedef enum {
	PRESS_SHORT = 0,
	PRESS_LONG,
	PRESSING,
	PRESS_UP,
	PRESS_DB,
	NO_PRESS,
	PRESS_TYPE_NUM
} T_PRESS_TYPE;


#define BTCONNFG  				BIT(0)
#define MUSICGOFG  				BIT(1)
#define A2DPSTATEFG  			BIT(2)//是否需要 MUTE 参与play pause 控制 1 是 0 否
#define BTMODEFG  				BIT(3)
#define BACKTOUSERSLIENTFG  	BIT(4)
#define USBPLUGINFG			  	BIT(5)
#define TIME1224HFG			  	BIT(6)	// 1 24 0:12
#define LOWBATWARNTONEPLAYFG	BIT(7) //0: 可以播放低电音 1:不可以播放低电音

#define SET_BTCONNFG (UserStateFlag |=  BTCONNFG)
#define CLR_BTCONNFG (UserStateFlag &=  (~BTCONNFG))
#define CHK_BTCONNFG (UserStateFlag & BTCONNFG)

#define SET_MUSICGOFG (UserStateFlag |=  MUSICGOFG)
#define CLR_MUSICGOFG (UserStateFlag &=  (~MUSICGOFG))
#define CHK_MUSICGOFG (UserStateFlag & MUSICGOFG)

#define SET_A2DPSTATEFG (UserStateFlag |=  A2DPSTATEFG)
#define CLR_A2DPSTATEFG (UserStateFlag &=  (~A2DPSTATEFG))
#define CHK_A2DPSTATEFG (UserStateFlag & A2DPSTATEFG)

#define SET_BTMODEFG (UserStateFlag |=  BTMODEFG)
#define CLR_BTMODEFG (UserStateFlag &=  (~BTMODEFG))
#define CHK_BTMODEFG (UserStateFlag & BTMODEFG)

#define SET_BACKTOUSERSLIENTFG (UserStateFlag |=  BACKTOUSERSLIENTFG)
#define CLR_BACKTOUSERSLIENTFG (UserStateFlag &=  (~BACKTOUSERSLIENTFG))
#define CHK_BACKTOUSERSLIENTFG (UserStateFlag & BACKTOUSERSLIENTFG)

#define SET_USBPLUGINFG (UserStateFlag |=  USBPLUGINFG)
#define CLR_USBPLUGINFG (UserStateFlag &=  (~USBPLUGINFG))
#define CHK_USBPLUGINFG (UserStateFlag & USBPLUGINFG)

#define SET_TIME1224HFG (UserStateFlag |=  TIME1224HFG)
#define CLR_TIME1224HFG (UserStateFlag &=  (~TIME1224HFG))
#define CHK_TIME1224HFG (UserStateFlag & TIME1224HFG)

#define SET_LOWBATWARNTONEPLAYFG (UserStateFlag |=  LOWBATWARNTONEPLAYFG)
#define CLR_LOWBATWARNTONEPLAYFG (UserStateFlag &=  (~LOWBATWARNTONEPLAYFG))
#define CHK_LOWBATWARNTONEPLAYFG (UserStateFlag & LOWBATWARNTONEPLAYFG)

extern bool User_SignledDisable;

//audio_dec_file_app_play_end

#endif
