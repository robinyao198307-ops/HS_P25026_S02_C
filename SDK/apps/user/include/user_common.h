#ifndef __USER_COMMON_H__
#define __USER_COMMON_H__

void UserCommVarInit(void);

void user_set_io_ip_h(u8 port);
void user_set_io_ip_l(u8 port);
void user_set_io_ip(u8 port);
void user_set_io_ip_a(u8 port);
void user_set_io_op_h(u8 port);
void user_set_io_op_l(u8 port);

void user_enter_soft_poweroff(void);
void user_auto_shut_down_enable(void);
void user_auto_shut_down_disable(void);

void UserComm_SavePwrLevelInfo(void);
void UserComm_ReadPwrLevelInfo(void);
void UserComm_Save1224Info(void);
void UserComm_Read1224Info(void);

void UserComm_AutoMute(u8 mute);
void UserComm_MusicPP(void);


void UserComm_Voice1On(void);
//void UserComm_Voice2On(void);

void UserComm_Voice1Play(void);
void UserComm_Voice2Stop(void);
void UserComm_Voice1Play(void);
void UserComm_Voice2Stop(void);

u8 UserComm_IsCharger(void);
u8 UserComm_UpdateBTIcon(void);
void UserComm_IOTest(void);
void UserComm_PowerOff(void);
void UserComm_Test(void);
void UserComm_MuteToneFgSet(bool tonefg);
void UserComm_MuteMusicFgSet(bool musicfg);


void UserComm_UpdataCtr(void);
void UserComm_SetBleOff(void);
void UserComm_CkBatTimer(void);
u8 UserComm_CkUsb(void);
void UserTouch_Unlock(void*p);
void UserComm_PlayPhoneInVoice(void);
void UserComm_PlayPhoneInVoiceStop(void);


extern bool userfromtestmode;
extern u16 poweroffcnt;

#endif

