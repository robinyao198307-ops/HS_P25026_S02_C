#include "user_Public.h"


#define RTC_TIMERCOUNT		(5)
#define SYS_TIMERCOUNT		(5)
#define DSPDOT_TIMERCOUNT	(5)
#define DSPDIG_TIMERCOUNT	(5)
#define DSPALM1_TIMERCOUNT	(6)
#define DSPALM2_TIMERCOUNT	(6)
#define DSPWC_TIMERCOUNT	(3)
#define DSPBT_TIMERCOUNT	(4)
#define DSPCHG_TIMERCOUNT	(10)
#define DSPSNZ_TIMERCOUNT	(10)

#define SYS1MIN_TIMERCOUNT	(600)
#define SYS1SEC_TIMERCOUNT	(10)

#define DSPALM1_SNZTIMERCOUNT	(10)
#define DSPALM2_SNZTIMERCOUNT	(10)

typedef struct{
	u8  rtc_uscount;
	u8  rtc_500msflag;
	u8  sys_uscount;
	bool  sys_500msflag;

	bool  dsp_dotflashflag;
	bool  dsp_dig1234showflag;
//	bool  dsp_dig56showflag;
	bool  dsp_alarm1iconflashflag;
	bool  dsp_alarm2iconflashflag;
	bool  dsp_bticonflashflag;
	bool  dsp_chgiconflashflag;
	bool  dsp_snziconflashflag;
	bool  dsp_wciconflashflag;

	u8  dsp_dotflashcount;
	u8  dsp_dig1234showcount;
//	u8  dsp_dig56showcount;
	u8  dsp_alarm1iconflashcount;
	u8  dsp_alarm2iconflashcount;
	u8  dsp_bticonflashcount;
	u8  dsp_chgiconflashcount;
	u8  dsp_snziconflashcount;
	u8  dsp_wciconflashcount;

	u8  dsp_alarm1iconflashduty;
	u8  dsp_alarm2iconflashduty;

	bool  sys_1secflag;
	u8  sys_1seccount;	//60 = 600*0.1
	bool  sys_1minflag;
	u16  sys_1mincount;	//60 = 600*0.1

}T_USERTIMER_INFO;

static T_USERTIMER_INFO _UserTimer_Info = {0};

void UserTimer_VarInit(void)
{
	memset(&_UserTimer_Info, 0, sizeof(T_USERTIMER_INFO));
	_UserTimer_Info.dsp_alarm1iconflashduty = DSPALM1_TIMERCOUNT;
	_UserTimer_Info.dsp_alarm2iconflashduty = DSPALM2_TIMERCOUNT;
}

//void UserTimer_TomotoClrCom(void)
//{
//	_UserTimer_Info.dsp_dig56showcount = 0;
//	_UserTimer_Info.dsp_dig56showflag = 0;
//}

void UserTimer_1MinCountClrCom(void)
{
	_UserTimer_Info.sys_1minflag = 0;
	_UserTimer_Info.sys_1mincount = 0;
}

void UserTimer_1SecCountClrCom(void)
{
	_UserTimer_Info.sys_1secflag = 0;
	_UserTimer_Info.sys_1seccount = 0;
}


void UserTimer_BTClrCom(void)
{
	_UserTimer_Info.dsp_bticonflashcount = 0;
	_UserTimer_Info.dsp_bticonflashflag = 0;
}

void UserTimer_WCClrCom(void)
{
	_UserTimer_Info.dsp_wciconflashcount = 0;
	_UserTimer_Info.dsp_wciconflashflag = 0;
}

void UserTimer_CHGClrCom(void)
{
	_UserTimer_Info.dsp_chgiconflashcount = 0;
	_UserTimer_Info.dsp_chgiconflashflag = 0;
}


void UserTimer_ClrCom(void)
{
	_UserTimer_Info.dsp_dotflashcount = 0;
	_UserTimer_Info.dsp_dotflashflag = 0;
	_UserTimer_Info.dsp_dig1234showcount = 0;
	_UserTimer_Info.dsp_dig1234showflag = 0;
}

void UserTimer_ClrCom2(void)
{
	_UserTimer_Info.rtc_uscount = 0;
	_UserTimer_Info.rtc_500msflag = 0;
	_UserTimer_Info.sys_uscount = 0;
	_UserTimer_Info.sys_500msflag = 0;

	_UserTimer_Info.dsp_dotflashcount = 0;
	_UserTimer_Info.dsp_dig1234showcount = 0;
	_UserTimer_Info.dsp_dotflashflag = 0;
	_UserTimer_Info.dsp_dig1234showflag = 0;
}

void UserTimer_ClrComAlarm(void)
{
	_UserTimer_Info.dsp_dotflashcount = 0;
	_UserTimer_Info.dsp_dig1234showcount = 0;
	_UserTimer_Info.dsp_dotflashflag = 0;
	_UserTimer_Info.dsp_dig1234showflag = 0;
	_UserTimer_Info.dsp_alarm1iconflashcount = 0;
	_UserTimer_Info.dsp_alarm2iconflashcount = 0;
	_UserTimer_Info.dsp_alarm1iconflashflag = 0;
	_UserTimer_Info.dsp_alarm2iconflashflag = 0;
	_UserTimer_Info.dsp_alarm1iconflashduty = DSPALM1_TIMERCOUNT;
	_UserTimer_Info.dsp_alarm2iconflashduty = DSPALM2_TIMERCOUNT;
}

void UserTimer_Alarm1SetFlashAlarm(void)
{
	_UserTimer_Info.dsp_alarm1iconflashcount = 0;
	_UserTimer_Info.dsp_alarm1iconflashduty = DSPALM1_TIMERCOUNT;
}

void UserTimer_Alarm1SetFlashSnz(void)
{
	_UserTimer_Info.dsp_alarm1iconflashcount = 0;
	_UserTimer_Info.dsp_alarm1iconflashduty = DSPALM1_SNZTIMERCOUNT;
}


void UserTimer_Alarm1SyncFromAlarm2(void)
{
	_UserTimer_Info.dsp_alarm1iconflashcount = _UserTimer_Info.dsp_alarm2iconflashcount;
	_UserTimer_Info.dsp_alarm1iconflashflag = _UserTimer_Info.dsp_alarm2iconflashflag;
//	UserDsp_Alarm1SyncFromAlarm2();
//	printf("~~~~%s~# %d %d #~~~", __func__, _UserTimer_Info.dsp_alarm1iconflashcount , _UserTimer_Info.dsp_alarm1iconflashflag);
}

void UserTimer_Alarm2SetFlashAlarm(void)
{
	_UserTimer_Info.dsp_alarm2iconflashcount = 0;
	_UserTimer_Info.dsp_alarm2iconflashduty = DSPALM2_TIMERCOUNT;
}

void UserTimer_Alarm2SetFlashSnz(void)
{
	_UserTimer_Info.dsp_alarm2iconflashcount = 0;
	_UserTimer_Info.dsp_alarm2iconflashduty = DSPALM2_SNZTIMERCOUNT;
}

void UserTimer_Alarm2SyncFromAlarm1(void)
{
	_UserTimer_Info.dsp_alarm2iconflashcount = _UserTimer_Info.dsp_alarm1iconflashcount;
	_UserTimer_Info.dsp_alarm2iconflashflag = _UserTimer_Info.dsp_alarm1iconflashflag;
//	UserDsp_Alarm2SyncFromAlarm1();
//	printf("~~~~%s~# %d %d #~~~", __func__, _UserTimer_Info.dsp_alarm2iconflashcount , _UserTimer_Info.dsp_alarm2iconflashflag);
}


static void UserTimer_100msPro(void)
{//100MS
	_UserTimer_Info.rtc_uscount++;
	if(_UserTimer_Info.rtc_uscount >= RTC_TIMERCOUNT)
	{//500ms
		_UserTimer_Info.rtc_uscount = 0;
		_UserTimer_Info.rtc_500msflag = 1;
	}
	_UserTimer_Info.sys_uscount++;
	if(_UserTimer_Info.sys_uscount >= SYS_TIMERCOUNT)
	{//500ms
		_UserTimer_Info.sys_uscount = 0;
		_UserTimer_Info.sys_500msflag = 1;
	}
	_UserTimer_Info.dsp_dotflashcount++;
	if(_UserTimer_Info.dsp_dotflashcount >= DSPDOT_TIMERCOUNT)
	{//500ms
		_UserTimer_Info.dsp_dotflashcount = 0;
		_UserTimer_Info.dsp_dotflashflag = 1;
	}
	_UserTimer_Info.dsp_dig1234showcount++;
	if(_UserTimer_Info.dsp_dig1234showcount >= DSPDIG_TIMERCOUNT)
	{//400ms
		_UserTimer_Info.dsp_dig1234showcount = 0;
		_UserTimer_Info.dsp_dig1234showflag = 1;
	}
//	_UserTimer_Info.dsp_dig56showcount++;
//	if(_UserTimer_Info.dsp_dig56showcount >= DSPDIG_TIMERCOUNT)
//	{//400ms
//		_UserTimer_Info.dsp_dig56showcount = 0;
//		_UserTimer_Info.dsp_dig56showflag = 1;
//	}
	_UserTimer_Info.dsp_alarm1iconflashcount++;
	if(_UserTimer_Info.dsp_alarm1iconflashcount >= _UserTimer_Info.dsp_alarm1iconflashduty)
	{//400ms
		_UserTimer_Info.dsp_alarm1iconflashcount = 0;
		_UserTimer_Info.dsp_alarm1iconflashflag = 1;
	}
	_UserTimer_Info.dsp_alarm2iconflashcount++;
	if(_UserTimer_Info.dsp_alarm2iconflashcount >= _UserTimer_Info.dsp_alarm2iconflashduty)
	{//400ms
		_UserTimer_Info.dsp_alarm2iconflashcount = 0;
		_UserTimer_Info.dsp_alarm2iconflashflag = 1;
	}
	_UserTimer_Info.dsp_bticonflashcount++;
	if(_UserTimer_Info.dsp_bticonflashcount >= DSPBT_TIMERCOUNT)
	{//
		_UserTimer_Info.dsp_bticonflashcount = 0;
		_UserTimer_Info.dsp_bticonflashflag = 1;
	}
	_UserTimer_Info.dsp_chgiconflashcount++;
	if(_UserTimer_Info.dsp_chgiconflashcount >= DSPCHG_TIMERCOUNT)
	{//
		_UserTimer_Info.dsp_chgiconflashcount = 0;
		_UserTimer_Info.dsp_chgiconflashflag = 1;
	}
	_UserTimer_Info.dsp_snziconflashcount++;
	if(_UserTimer_Info.dsp_snziconflashcount >= DSPSNZ_TIMERCOUNT)
	{//
		_UserTimer_Info.dsp_snziconflashcount = 0;
		_UserTimer_Info.dsp_snziconflashflag = 1;
	}
	_UserTimer_Info.dsp_wciconflashcount++;
	if(_UserTimer_Info.dsp_wciconflashcount >= DSPWC_TIMERCOUNT)
	{//
		_UserTimer_Info.dsp_wciconflashcount = 0;
		_UserTimer_Info.dsp_wciconflashflag = 1;
	}

	_UserTimer_Info.sys_1seccount++;
	if(_UserTimer_Info.sys_1seccount >= SYS1SEC_TIMERCOUNT)
	{//
		_UserTimer_Info.sys_1seccount = 0;
		_UserTimer_Info.sys_1secflag = 1;
	}

	_UserTimer_Info.sys_1mincount++;
	if(_UserTimer_Info.sys_1mincount >= SYS1MIN_TIMERCOUNT)
	{//
		_UserTimer_Info.sys_1mincount = 0;
		_UserTimer_Info.sys_1minflag = 1;
	}

#if TCFG_APP_FM_EN
	UserFunc_AutoSwitchFMMode();
#endif
}

void UserTimer_RefreshTimer(void)
{
//	printf("~~~~~~~~~~~~~~~~~~~UserTimer_RefreshTimer~~~~~~~~~~~~~~ \r\n");
	_UserTimer_Info.rtc_uscount = 0;
	_UserTimer_Info.rtc_500msflag = 2;
}

static void UserTimer_RtcPro(void)
{
//	bool refreshfg = 0;
//	if(_UserTimer_Info.rtc_500msflag)
//	{
//		if(_UserTimer_Info.rtc_500msflag == 2)
//		{
//			UserClock_SyncTimeFromRTC();
//			refreshfg = 1;
//		}
//		else if(_UserTimer_Info.rtc_500msflag == 1)
//		{
//			if(UserClock_AddHalfSecond())
//			{
//				refreshfg = 1;
//			}
//			UserAlarm_CheckPro(UserClock_ReturnShowHour(), UserClock_ReturnShowMinute(), UserClock_ReturnShowHalfSecond());
//		}
//#if TCFG_APP_FM_EN
//		if(refreshfg && ((workmode == WORKMODE_CLOCKSHOW) || ((workmode == WORKMODE_FMMODE) && UserFunc_AutoSwitchFMModeIfTimeShowStep())))
//		{
//			UserDsp_UpdateTimeDisplayBufferHour(UserClock_ReturnShowHour());
//			UserDsp_UpdateTimeDisplayBufferMin(UserClock_ReturnShowMinute());
//		}
//#else
//		if(refreshfg && (workmode == WORKMODE_CLOCKSHOW))
//		{
////			UserDsp_UpdateTimeDisplayBufferHour(UserClock_ReturnShowHour());
////			UserDsp_UpdateTimeDisplayBufferMin(UserClock_ReturnShowMinute());
//		}
//#endif
//		_UserTimer_Info.rtc_500msflag = 0;
//	}
}

static void UserTimer_FuncPro(void)
{
//	if(UserDsp_GetTestMode())
//	{
//		return;
//	}
//	if(_UserTimer_Info.sys_500msflag)
//	{
//		_UserTimer_Info.sys_500msflag = 0;
//		UserAlarm_ActivePro();
//		UserFunc_BTTimeOut();
//		UserFunc_BTUseringTimeOut();
//		UserFunc_SettingTimeOutPro();
//		UserFunc_CHGTimeOut();
//		UserFunc_LedOneTouchTimeOut();
////    	UserFunc_NTCTimerCount();
////		UserFunc_TomotoTimeOutPro();
////		UserFunc_Tomoto05SecTimeInc();
////		if(touchtimeout)
////		{
////			touchtimeout--;
////		}
//	}
//	if(_UserTimer_Info.dsp_dig1234showflag)
//	{
//		_UserTimer_Info.dsp_dig1234showflag = 0;
//		UserDsp_12DigTimerPro();
//		UserDsp_34DigTimerPro();
//	}
////	if(_UserTimer_Info.dsp_dig56showflag)
////	{
////		_UserTimer_Info.dsp_dig56showflag = 0;
////		UserDsp_56DigTimerPro();
////	}
//	if(_UserTimer_Info.dsp_dotflashflag)
//	{
//		_UserTimer_Info.dsp_dotflashflag = 0;
//		UserDsp_Dot1TimerPro();
//		UserDsp_Dot2TimerPro();
//	}
//	if(_UserTimer_Info.dsp_alarm1iconflashflag)
//	{
//		_UserTimer_Info.dsp_alarm1iconflashflag = 0;
//		UserDsp_Alarm1TimerPro();
//	}
//	if(_UserTimer_Info.dsp_alarm2iconflashflag)
//	{
//		_UserTimer_Info.dsp_alarm2iconflashflag = 0;
//		UserDsp_Alarm2TimerPro();
//	}
//	if(_UserTimer_Info.dsp_bticonflashflag)
//	{
//		_UserTimer_Info.dsp_bticonflashflag = 0;
//		UserDsp_BTTimerPro();
//	}
//	if(_UserTimer_Info.dsp_chgiconflashflag)
//	{
//		_UserTimer_Info.dsp_chgiconflashflag = 0;
//		UserDsp_CHGTimerPro();
//	}
//	if(_UserTimer_Info.dsp_snziconflashflag)
//	{
//		_UserTimer_Info.dsp_snziconflashflag = 0;
//		UserDsp_SnzTimerPro();
//	}
//	if(_UserTimer_Info.dsp_wciconflashflag)
//	{
//		_UserTimer_Info.dsp_wciconflashflag = 0;
//		UserDsp_WCTimerPro();
//	}
}

void UserTimer_1secPro(void)
{
//	if(_UserTimer_Info.sys_1secflag)
//	{
//		_UserTimer_Info.sys_1secflag = 0;
//		UserFunc_AutoVoiceTimeOutTimeCount();
////		UserFunc_Tomoto1MinTimeInc();
//	}
}

void UserTimer_1minPro(void)
{
	if(_UserTimer_Info.sys_1minflag)
	{
		_UserTimer_Info.sys_1minflag = 0;
//		UserFunc_Tomoto1MinTimeInc();
	}
}

void UserTimer_CommonHandle(void)
{//100ms
//	UserTimer_100msPro();
//	UserTimer_RtcPro();
//	UserTimer_FuncPro();
//	UserTimer_1minPro();
//	UserTimer_1secPro();
//	UserSignLed_BTCtr();
//	UserSignLed_BatState();
}

void UserTimer_DeviceChkHandle(void)
{
	UserWCD_WCUSBGetState();
	UserWCD_15WGetState();
	UserWCD_5WGetState();
}

void UserTimer_PaintHandle(void)
{
//	UserDsp_RefreshDig();
//	UserDsp_RefreshIconSingle();
//	UserDsp_RefreshBuffer();
}


//Í¨ÓÃµÄÊ±»ù
static void UserTimer_CommonCallBack(void *priv)
{//100ms
//	app_send_message(USER_SYS_COMMONTIMER, 0);	//msg
	UserTimer_CommonHandle();

}

//ÏÔÊ¾Ë¢ÐÂµÄÊ±»ù
static void UserTimer_PaintCallBack(void *priv)
{//50
//	app_send_message(USER_SYS_PAINTTIMER, 0);	//msg
}

//IO¼ì²âµÄÊ±»ù
static void UserTimer_DeviceChkCallBack(void *p)
{//10
//	app_send_message(USER_SYS_DEVICECHKTIMER, 0);	//msg
	UserTimer_DeviceChkHandle();

}

u16 usertimercommoncallbackid = 0;
u16 usertimerpaintcallbackid = 0;
u16 usertimerdevicechkcallbackid = 0;
u16 usertimerledtimeroutbackid = 0;

extern bool poweronadkey;


extern int tws_api_get_tws_state();
#define TWS_STA_SIBLING_CONNECTED           0x00000002
#define TWS_STA_SIBLING_DISCONNECTED        0x00000001

u16 BTTimerid = 0;
bool twsfg = 0;
u8 BTIconStateBak = 0;
u8 BTIconState = 0;




#define OFFTIME 1800 //åŠå°æ—¶
extern bool mutestate;
u16 powerofftimerid = 0;
u16 powerofftimercnt = 0;

void UserTimer_CntTimeToPowerOffTimerHandle(void *p)
{
	if(CHK_BTCONNFG && USBCHGFG == 0) //
	{
		if(mutestate) //å¼€å§‹è®¡æ—¶,è®¡æ—¶åˆ°30åˆ†é’Ÿå…³æœº
		{
			//
			printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~powerofftimercnt %d~~~~~~~~~\n",__func__,__LINE__,powerofftimercnt);
			powerofftimercnt++;
			if(powerofftimercnt > OFFTIME)
			{
				powerofftimercnt = 0;
				sys_enter_soft_poweroff(POWEROFF_NORMAL);
			}
		}
		else
		{
			powerofftimercnt = 0;
		}
	}
	else
	{
		powerofftimercnt = 0;
	}
}




void UserTimer_CntTimeToPowerOffTimer(void)
{
	if(powerofftimerid)
	{
		sys_timer_del(powerofftimerid);
		powerofftimerid = 0;
	}
	powerofftimerid = sys_timer_add(NULL,UserTimer_CntTimeToPowerOffTimerHandle,1000);
}






//¿ªÓÃ»§timer  Ò»¸öcommon timer  Ò»¸ö paint timer
void UserTimer_Init(void)
{
	if(usertimerdevicechkcallbackid)
	{
		sys_timer_del(usertimerdevicechkcallbackid);
		usertimerdevicechkcallbackid = 0;
	}
	usertimerdevicechkcallbackid = sys_timer_add(NULL, UserTimer_DeviceChkCallBack, USERDEVCHKTIMER);
	UserComm_CkBatTimer();
	UserSigLed_Timer();
}

void UserTimer_led(void)
{
//	if(usertimerpaintcallbackid)
//	{
//		sys_timer_del(usertimerpaintcallbackid);
//		usertimerpaintcallbackid = 0;
//	}
//	printf("~~~~~~%s~~~line %d~mode %d~~\n",__func__,__LINE__,usertimerpaintcallbackid);
//	usertimerpaintcallbackid = sys_timer_add(NULL, UserPwmLed_TimerHandle, USERDEVCHKTIMER);
}

