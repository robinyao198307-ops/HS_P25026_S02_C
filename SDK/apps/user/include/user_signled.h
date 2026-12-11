#ifndef __USER_SINGLED_H__
#define __USER_SINGLED_H__


void UserSigLed_Timer(void);

void UserSigLed_BtFlashCtrl(u8 flash ,u8 show);
void UserSigLed_ChgFlashCtrl(u8 flash ,u8 show);

void UserSigLed_WCIconFlashCtrlEx(void);

void UserSigLed_WCUSBGetState(void);

#endif
