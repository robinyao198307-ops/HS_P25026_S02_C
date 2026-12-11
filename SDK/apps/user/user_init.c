#include "user_Public.h"




u8 workmode;
u8 minimode;


//u8 touchtimeout;
bool USBCHGFG;



volatile u32 UserStateFlag;
volatile bool sysalarmfg = 0; //
volatile bool sysalarm_userkeyfg = 0; //
volatile bool rxportwakeupfg = 0; //
volatile bool ledwakeupfg = 0; //
volatile bool chgwakeupfg = 0;

u8 poweronway = 0;

void UserInit_VarInit(void)
{
	printf("UserInit_VarInit \r\n");
	workmode = WORKMODE_INIT;
	minimode = MINIMODE_INIT;
	USBCHGFG = 0;

//	touchtimeout = 0;

	UserStateFlag = 0;

	SET_BACKTOUSERSLIENTFG;

	UserCommVarInit();
//	UserDsp_VarInit();
//	UserFunc_VarInit();
//	UserTimer_VarInit();
//	UserAlarm_VarInit();
//	UserDriver_VarInit();
	UserPwmLed_VarInit();
//	UserRGB_VarInit();
}

void UserInit_DevInit(void)
{
//	UserDevUart_Init();
//	User_WcdInit();
//	UserRtc_Init();
//	UserDsp_DevInit();
//	UserNTC_TableInit();
}

void UserInit_CfgInit(void)
{
//	UserComm_ReadPwrLevelInfo();
//	UserComm_Read1224Info();
//	UserAlarm_CfgInit();
//	UserClock_SyncTimeFromRTC();
}

void UserInit_IOInit(void)
{
	user_set_io_op_l(LED1);
	user_set_io_op_l(LED2);
	user_set_io_op_l(AmpPort);
	user_set_io_ip_h(BT_FULLPORT);
	user_set_io_ip_h(BT_CHGPORT);
	user_set_io_ip(WC5PORT);
	user_set_io_ip(WC15PORT);
	user_set_io_op_l(BTSINGLED);
	user_set_io_op_l(CHGSINGLED);
	user_set_io_op_l(WCSINGLED);
	user_set_io_op_l(LEDPOWERPORT);
}

void UserInit_IOExit(void)
{
	printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~~~~~~~~~~\n",__func__,__LINE__);
	user_set_io_op_l(LED1);
	user_set_io_op_l(LED2);
	user_set_io_op_l(AmpPort);
	user_set_io_ip_h(BT_FULLPORT);
	user_set_io_ip_h(BT_CHGPORT);
	user_set_io_ip(WC5PORT);
	user_set_io_ip(WC15PORT);
	user_set_io_op_l(BTSINGLED);
	user_set_io_op_l(CHGSINGLED);
	user_set_io_op_l(WCSINGLED);
	user_set_io_op_l(LEDPOWERPORT);
}

