#ifndef __USER_TIMER_H__
#define __USER_TIMER_H__
#include "user_Public.h"

extern u8 BTIconStateBak;
extern u8 BTIconState;


void UserTimer_VarInit(void);
void UserTimer_ClrCom(void);
void UserTimer_ClrCom2(void);
void UserTimer_BTClrCom(void);
void UserTimer_WCClrCom(void);
void UserTimer_CHGClrCom(void);
void UserTimer_Init(void);
void UserTimer_RefreshTimer(void);

void UserTimer_CommonHandle(void);
void UserTimer_DeviceChkHandle(void);
void UserTimer_PaintHandle(void);

//void UserTimer_TomotoClrCom(void);
void UserTimer_1MinCountClrCom(void);
void UserTimer_1SecCountClrCom(void);

void UserTimer_Alarm1SyncFromAlarm2(void);
void UserTimer_Alarm2SyncFromAlarm1(void);
void UserTimer_Alarm1SetFlashAlarm(void);
void UserTimer_Alarm1SetFlashSnz(void);
void UserTimer_Alarm2SetFlashAlarm(void);
void UserTimer_Alarm2SetFlashSnz(void);
void UserTimer_led(void);

#endif
