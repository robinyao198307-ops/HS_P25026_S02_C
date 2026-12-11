#include "user_Public.h"


#define USERLEDFREQ		(20000)
#define USERLEDDUTUMAX	(9999)	//300
#define USERLEDDUTUDEF	(USERLEDDUTUMAX*50/100)
#define USERLEDDUTUMIN	(USERLEDDUTUMAX*3/100)
#define USERLEDDUTUAUTOMIN	(2)
#define USERLEDDUTUAUTOSTEP	(1)
#define USERLEDDUTU0	(0)
#define USERLEDDUTU1	(USERLEDDUTUMAX*30/100)
#define USERLEDDUTU2	(USERLEDDUTUMAX*50/100)
#define USERLEDDUTU3	(USERLEDDUTUMAX*100/100)
#define USERLEDDUTU4	(USERLEDDUTUMAX*15/100)
#define USERLEDCOUNTONESTEP 	(USERLEDDUTUMAX*2/100)

#define USERLEDMODETIMEOUT 3*60*2 //3min


bool poweronled = 0;

typedef enum{
	eupl_mapmode_0,	//
	eupl_mapmode_1,	//
	eupl_mapmode_2,	//
	eupl_mapmode_3, //
	eupl_mapmode_4, //
	eupl_mapmode_max
}T_UPLMAPMODE;

typedef struct{
	bool	initok;
	bool    flash;
	u8		flashstep;
	u32		flashduty;

	u8 		mode;
	u8 		modebak;
	u16 	timerid;
	u16 	timerid2;
	s32 	duty;
	s32 	duty2;
	u32 	minduty;
	u32		maxduty;
	int 	ch1_id;
	int 	ch2_id;
	s32     LedModeTimeOut;
	u8 		modexor[4];
	u32 	modeduty[4];
}T_USERPWMLED_INFO;

static T_USERPWMLED_INFO _UserPwmLed_Info = {0};
//map 2 ture
static const int USERPWMLEDMAP[eupl_mapmode_max] = {
	eupl_turemode_0, eupl_turemode_1, eupl_turemode_2, eupl_turemode_3, eupl_turemode_12,
//	eupl_turemode_4, eupl_turemode_5, eupl_turemode_6, eupl_turemode_7,
//	eupl_turemode_8, eupl_turemode_9, eupl_turemode_10, eupl_turemode_11
};

const struct gptimer_pwm_config pwm_config = {
	.port = PORTA, //指定输出IO，PA组
	.pin = 0, //指定输出IO，BIT(0)脚	输出口PA0,
	.freq = 20000,//输出频率1Khz
	.pwm_duty_X10000 = 0, //占空比51.23%
	.tid = -1,	//填-1,内部自动分配timer
};

static T_USERPWMLED_INFO _UserPwmBreath_Info = {0};

const struct gptimer_pwm_config pwm_config2 = {
	.port = PORTA, //指定输出IO，PA组
	.pin = 3, //指定输出IO，BIT(0)脚	输出口PA0,
	.freq = 20000,//输出频率1Khz
	.pwm_duty_X10000 = 0, //占空比51.23%
	.tid = -1,	//填-1,内部自动分配timer
};


void UserPwmLed_VarInit(void)
{
	memset(&_UserPwmLed_Info, 0, sizeof(T_USERPWMLED_INFO));
//	memset(&_UserPwmBreath_Info, 0, sizeof(T_USERPWMLED_INFO));
	_UserPwmLed_Info.modebak = 1;
//	_UserPwmBreath_Info.modebak = 1;
}

static void UserPwmLed_InitEx(void)
{
	if(_UserPwmLed_Info.initok == 0)
	{
//		memset(&_UserPwmLed_Info, 0, sizeof(T_USERPWMLED_INFO));
		for(u8 i = 0; i < 4; i++)
		{
			_UserPwmLed_Info.modeduty[i] = USERLEDDUTU3;
		}
		int ret = syscfg_read(USERPWMLEDDUTY, &_UserPwmLed_Info.modeduty[1], 4);
		if(ret <= 0)
		{
			_UserPwmLed_Info.modeduty[1] = USERLEDDUTU1;
		}
		_UserPwmLed_Info.modeduty[2] = USERLEDDUTU2;
		_UserPwmLed_Info.modeduty[3] = USERLEDDUTU3;
		_UserPwmLed_Info.modebak = 1;
		_UserPwmLed_Info.duty = 0;
		_UserPwmLed_Info.modebak = 1;
		_UserPwmLed_Info.initok = 1;
		_UserPwmLed_Info.LedModeTimeOut = 0;
		_UserPwmLed_Info.ch1_id = gptimer_pwm_init(&pwm_config);
		gpio_set_mode(PORTA, BIT(0), PORT_OUTPUT_LOW); //IO设为输出
		gptimer_start(_UserPwmLed_Info.ch1_id); //启动pwm
		_UserPwmLed_Info.ch2_id = gptimer_pwm_init(&pwm_config2);
		gpio_set_mode(PORTA, BIT(3), PORT_OUTPUT_LOW); //IO设为输出
		gptimer_start(_UserPwmLed_Info.ch2_id); //启动pwm
	}
}

void UserPwmLed_SetDuty(u32 duty)
{
	if(duty >= 9999)
	{
		duty = 9999;
	}
	gptimer_set_pwm_duty(_UserPwmLed_Info.ch1_id, duty);
}

void UserPwmLed2_SetDuty(u32 duty)
{
	if(duty >= 9999)
	{
		duty = 9999;
	}
	gptimer_set_pwm_duty(_UserPwmLed_Info.ch2_id, duty);
}


void UserPwmLed_FlshSetDuty(u32 duty)
{
	if(_UserPwmLed_Info.mode == 1)
	{
		UserPwmLed_SetDuty(duty);
	}
	else  if(_UserPwmLed_Info.mode == 2)
	{
		UserPwmLed2_SetDuty(duty);
	}
	else if(_UserPwmLed_Info.mode == 3)
	{
		UserPwmLed_SetDuty(duty);
		UserPwmLed2_SetDuty(duty);
	}
}



void UserPwmLed_ModeSet(u8 va)
{
	printf("~~~~%s~#%d#~~_UserPwmLed_Info.modeduty[%d] = %d~", __func__, _UserPwmLed_Info.mode,va,_UserPwmLed_Info.modeduty[va]);
	switch(va)
	{
		case 1:
			UserPwmLed_InitEx();
			user_set_io_op_h(LEDPOWERPORT);
			_UserPwmLed_Info.mode = 1;
			_UserPwmLed_Info.duty = _UserPwmLed_Info.modeduty[va];
			_UserPwmLed_Info.duty2 = _UserPwmLed_Info.modeduty[va];
			gptimer_set_pwm_duty(_UserPwmLed_Info.ch1_id, (u32)_UserPwmLed_Info.duty);
			gptimer_set_pwm_duty(_UserPwmLed_Info.ch2_id, (u32)_UserPwmLed_Info.duty2);
		break;
		case 2:
			UserPwmLed_InitEx();
			user_set_io_op_h(LEDPOWERPORT);
			_UserPwmLed_Info.mode = 2;
			_UserPwmLed_Info.duty = _UserPwmLed_Info.modeduty[va];
			_UserPwmLed_Info.duty2 = _UserPwmLed_Info.modeduty[va];
			gptimer_set_pwm_duty(_UserPwmLed_Info.ch1_id, (u32)_UserPwmLed_Info.duty);
			gptimer_set_pwm_duty(_UserPwmLed_Info.ch2_id, (u32)_UserPwmLed_Info.duty2);
		break;
		case 3:
			printf("~~~~%s~#%d#~33333~~", __func__, _UserPwmLed_Info.mode);
			UserPwmLed_InitEx();
			user_set_io_op_h(LEDPOWERPORT);
			_UserPwmLed_Info.mode = 3;
			_UserPwmLed_Info.duty = _UserPwmLed_Info.modeduty[va];
			_UserPwmLed_Info.duty2 = _UserPwmLed_Info.modeduty[va];
			gptimer_set_pwm_duty(_UserPwmLed_Info.ch1_id, (u32)_UserPwmLed_Info.duty);
			gptimer_set_pwm_duty(_UserPwmLed_Info.ch2_id, (u32)_UserPwmLed_Info.duty2);
			break;
		case 0:
		default:
			UserPwmLed_InitEx();
			user_set_io_op_l(LEDPOWERPORT);
			_UserPwmLed_Info.mode = 0;
			_UserPwmLed_Info.duty = USERLEDDUTU0;
			_UserPwmLed_Info.duty2 = USERLEDDUTU0;
			gptimer_set_pwm_duty(_UserPwmLed_Info.ch1_id, (u32)_UserPwmLed_Info.duty);
			gptimer_set_pwm_duty(_UserPwmLed_Info.ch2_id, (u32)_UserPwmLed_Info.duty2);
			int ret = syscfg_write(USERPWMLEDDUTY, &_UserPwmLed_Info.modeduty[1], 4);
			if(ret <= 0)
			{
				_UserPwmLed_Info.modeduty[1] = USERLEDDUTU1;
			}
		break;
	}
}


void UserPwmLed_Switch(void)
{
	bool fg = 0;
#if USERS02ORS02L
	u8 stepmax = eupl_mapmode_4;
#else
	u8 stepmax = eupl_mapmode_2;
#endif
	u8 temp;
	_UserPwmLed_Info.mode++;
	if(_UserPwmLed_Info.mode >= stepmax)
	{
		_UserPwmLed_Info.mode = 0;
	}
	if(_UserPwmLed_Info.LedModeTimeOut == USERLEDMODETIMEOUT)
	{
		_UserPwmLed_Info.mode = 0;
	}
	_UserPwmLed_Info.LedModeTimeOut = 0;
	printf("_UserPwmLed_Info.mode = %d \n",_UserPwmLed_Info.mode);
	UserPwmLed_ModeSet(USERPWMLEDMAP[_UserPwmLed_Info.mode]);
}

u8 UserPwmLed_ReturnMode(void)
{
	return _UserPwmLed_Info.mode;
}


void UserPwmLed_Long(void)
{
#if USERS02ORS02L
	return;
#endif
	printf("~~~~%s~#%d#~~~", __func__, _UserPwmLed_Info.mode);
	if(_UserPwmLed_Info.mode)
	{
		_UserPwmLed_Info.flash = 0;
		if(_UserPwmLed_Info.modexor[_UserPwmLed_Info.mode])
		{
			_UserPwmLed_Info.modexor[_UserPwmLed_Info.mode] = 0;
		}
		else
		{
			_UserPwmLed_Info.modexor[_UserPwmLed_Info.mode] = 1;
		}
	}
}


void UserPwmLedIngAddComm(u32 *va)
{
//	printf("~~C~~1~#%d#~~~", __func__, *va);
	if(*va >= (USERLEDDUTUMAX - USERLEDCOUNTONESTEP))
	{
		*va = USERLEDDUTUMAX;
//		if(_UserPwmLed_Info.flash == 0)
//		{
//			_UserPwmLed_Info.flash = 1;
//			_UserPwmLed_Info.flashstep = 1;
//			_UserPwmLed_Info.flashduty = USERLEDDUTUMAX;
//		}
	}
	else
	{
		*va += USERLEDCOUNTONESTEP;
	}
	printf("~~%s~~1~#%d#~~~", __func__, *va);
}

void UserPwmLedIngSubComm(u32 *va)
{
	if(*va <= (USERLEDDUTUMIN + USERLEDCOUNTONESTEP))
	{
		*va = USERLEDDUTUMIN;
	}
	else
	{
		*va -= USERLEDCOUNTONESTEP;
	}
	printf("~~%s~~1~#%d#~~~", __func__, *va);
}

void UserPwmLed_Ing(void)
{
#if USERS02ORS02L
	return;
#endif
	if(_UserPwmLed_Info.flash == 0)
	{
		printf("~~~~%s~#%d#~~~", __func__, _UserPwmLed_Info.mode);
		if(_UserPwmLed_Info.mode)
		{
			if(_UserPwmLed_Info.modexor[_UserPwmLed_Info.mode])
			{
				UserPwmLedIngAddComm(&_UserPwmLed_Info.modeduty[_UserPwmLed_Info.mode]);
			}
			else
			{
				UserPwmLedIngSubComm(&_UserPwmLed_Info.modeduty[_UserPwmLed_Info.mode]);
			}
		}
		switch(_UserPwmLed_Info.mode)
		{
			case 1:
				_UserPwmLed_Info.duty = _UserPwmLed_Info.modeduty[_UserPwmLed_Info.mode];
				UserPwmLed_SetDuty(_UserPwmLed_Info.duty);
				_UserPwmLed_Info.duty2 = _UserPwmLed_Info.modeduty[_UserPwmLed_Info.mode];
				UserPwmLed2_SetDuty(_UserPwmLed_Info.duty2);
				break;
			case 2:
				_UserPwmLed_Info.duty2 = _UserPwmLed_Info.modeduty[_UserPwmLed_Info.mode];
				UserPwmLed2_SetDuty(_UserPwmLed_Info.duty2);
				break;
			case 3:
				_UserPwmLed_Info.duty = _UserPwmLed_Info.modeduty[_UserPwmLed_Info.mode];
				_UserPwmLed_Info.duty2 = _UserPwmLed_Info.modeduty[_UserPwmLed_Info.mode];
				UserPwmLed_SetDuty(_UserPwmLed_Info.duty2);
				UserPwmLed2_SetDuty(_UserPwmLed_Info.duty2);
				break;
			case 0:
			default:
				break;
		}
	}

}

extern bool touchlock;
//夜灯键唤醒需要亮灯
void UserPwmLed_PowerOnShow(void)
{
	if(ledwakeupfg)
	{
		touchlock = 1;
		UserPwmLed_ModeSet(1);
		sys_timeout_add(NULL,UserTouch_Unlock,300);
	}
}


void UserPwmLed_TimerHandle(void *p)
{
	if(_UserPwmLed_Info.flash == 1)
	{
		if(_UserPwmLed_Info.flashstep == 1)
		{
			if(_UserPwmLed_Info.flashduty)
			{
				_UserPwmLed_Info.flashduty -= USERLEDCOUNTONESTEP;
			}
			else
			{
				_UserPwmLed_Info.flashstep = 2;
			}
		}
		else if(_UserPwmLed_Info.flashstep == 2)
		{
			if(_UserPwmLed_Info.flashduty < USERLEDDUTUMAX)
			{
				_UserPwmLed_Info.flashduty += USERLEDCOUNTONESTEP;
			}
			else
			{
				_UserPwmLed_Info.flash = 2;
			}
		}
		UserPwmLed_FlshSetDuty(_UserPwmLed_Info.flashduty);
	}
	else
	{

	}
}




void UserLed_TimeOut(void)
{
	if(_UserPwmLed_Info.mode)
	{
		_UserPwmLed_Info.LedModeTimeOut++;
		if(_UserPwmLed_Info.LedModeTimeOut >= USERLEDMODETIMEOUT)
		{
			_UserPwmLed_Info.LedModeTimeOut = USERLEDMODETIMEOUT;
		}
		printf("~~UserLed_TimeOut~_UserPwmLed_Info.LedModeTimeOut = %d~\n",_UserPwmLed_Info.LedModeTimeOut);
	}
	else
	{
		_UserPwmLed_Info.LedModeTimeOut = 0;
	}
}



void UserPwmLed_Timer(void)
{
	if(_UserPwmLed_Info.timerid)
	{
		sys_timer_del(_UserPwmLed_Info.timerid);
		_UserPwmLed_Info.timerid = 0;
	}
	_UserPwmLed_Info.timerid = sys_timer_add(NULL,UserPwmLed_TimerHandle,5);
}


void UserPwmLed_Save(void)
{
	if(_UserPwmLed_Info.mode == 0)
	{
		return ;
	}
	int ret = syscfg_write(USERPWMLEDDUTY, &_UserPwmLed_Info.modeduty[1], 4);
	if(ret <= 0)
	{
		_UserPwmLed_Info.modeduty[1] = USERLEDDUTU1;
	}
}
