#ifndef  __USER_WCD_H__
#define __USER_WCD_H__

extern u8 wc15wstate;//0:idle 1:full  2:normal 3:fod
extern u8 wc5wstate;

void UserWCD_15WGetState(void);
void UserWCD_5WGetState(void);

void UserWCD_WCUSBGetState(void);


#endif
