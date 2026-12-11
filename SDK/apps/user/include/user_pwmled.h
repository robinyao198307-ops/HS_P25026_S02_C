#ifndef __USER_PWMLED_H__
#define __USER_PWMLED_H__

typedef enum{
	eupl_turemode_0,	//停止
	eupl_turemode_1,	//白1
	eupl_turemode_2,	//白2
	eupl_turemode_3,	//彩色流水
	eupl_turemode_4,	//红
	eupl_turemode_5,	//蓝
	eupl_turemode_6,	//绿0
	eupl_turemode_7,	//转1
	eupl_turemode_8,	//转2
	eupl_turemode_9,	//转3
	eupl_turemode_10,	//转4
	eupl_turemode_11,	//紫色
	eupl_turemode_12,	//彩色流水dac
	eupl_turemode_max
}T_UPLTUREMODE;

void UserPwmLed_VarInit(void);
u8 UserPwmLed_ReturnMode(void);
void UserPwmLed_Switch(void);
void UserPwmLed_Timer(void);
void UserPwmLed_Ing(void);
void UserPwmLed_Long(void);
void UserPwmLed_PowerOnShow(void);
void UserLed_TimeOut(void);

void UserPwmLed_Save(void);

#endif
