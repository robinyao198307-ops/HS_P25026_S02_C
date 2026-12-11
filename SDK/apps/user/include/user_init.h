#ifndef __USER_MAIN_h__
#define __USER_MAIN_h__
#include "user_Public.h"


extern u8 workmode;
extern u8 minimode;
//extern u8 touchtimeout;

extern volatile u32 UserStateFlag;
extern volatile bool sysalarmfg; //
extern volatile bool sysalarm_userkeyfg; //
extern volatile bool rxportwakeupfg; //
extern volatile bool ledwakeupfg;
extern volatile bool chgwakeupfg;

extern u8 poweronway;

void UserInit_VarInit(void);
void UserInit_DevInit(void);
void UserInif_CfgInit(void);
void UserInit_IOInit(void);
void UserInit_IOExit(void);

#endif

