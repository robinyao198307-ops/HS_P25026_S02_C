#include "user_Public.h"

#define FLASHTIMER 	100
#define BTFLASHTIMER 40
#define WCFLASHTIMER 30

u16 usersigid = 0;

bool Chgflash = 0;
bool Chgshow = 0;
u16 ChgCount = 0;

bool Btflash = 0;
bool Btshow = 0;
u16  BtCount = 0;

bool Wcflash = 0;
bool Wcshow = 0;
u16  WcCount = 0;

void UserSigLed_ChgSet(u8 va)
{
	if(va)
	{
		user_set_io_op_h(CHGSINGLED);
	}
	else
	{
		user_set_io_op_l(CHGSINGLED);
	}
}


void UserSigLed_ChgFlashCtrl(u8 flash ,u8 show)
{
	Chgflash = flash;
	Chgshow = show;
	UserSigLed_ChgSet(Chgshow);
}


void UserSigLed_BtSet(u8 va)
{
	if(va)
	{
		user_set_io_op_h(BTSINGLED);
	}
	else
	{
		user_set_io_op_l(BTSINGLED);
	}
}


void UserSigLed_BtFlashCtrl(u8 flash ,u8 show)
{
	Btflash = flash;
	Btshow = show;
	UserSigLed_BtSet(Btshow);
}


void UserSigLed_WCSet(u8 va)
{
	if(va)
	{
		user_set_io_op_h(WCSINGLED);
	}
	else
	{
		user_set_io_op_l(WCSINGLED);
	}
}

void UserSigLed_WCIconFlashCtrl(u8 flash ,u8 show)
{
	Wcflash = flash;
	Wcshow = show;
	UserSigLed_WCSet(Wcshow);
}






void UserSigLed_WCIconFlashCtrlEx(void)
{// 1  idle 2 full 4 normal 8fod
	u8 temp = 0;
	temp = wc5wstate | wc15wstate;
	printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~temp %d~~~~~~~~~~\n",__func__,__LINE__,temp);
	if((temp&0x8) == (0x8))
	{
		UserSigLed_WCIconFlashCtrl(1,1);
	}
	else if((temp&0x4) == (0x4))
	{
		UserSigLed_WCIconFlashCtrl(0,1);
	}
	else if((temp&0x2) == (0x2))
	{
		UserSigLed_WCIconFlashCtrl(0,0);
	}
	else if((temp&0x1) == (0x1))
	{
		UserSigLed_WCIconFlashCtrl(0,0);
	}
	else 
	{
		UserSigLed_WCIconFlashCtrl(0,0);
	}
}





void UserSigLed_TimerHandle(void *p)
{
	ChgCount++;
	if(ChgCount >= FLASHTIMER)
	{
		ChgCount = 0;
		if(Chgflash)
		{
			Chgshow ^= 1;
			UserSigLed_ChgSet(Chgshow);
		}
	}
	BtCount++;
	if(BtCount >= BTFLASHTIMER)
	{
		BtCount = 0;
		if(Btflash)
		{
			Btshow ^= 1;
			UserSigLed_BtSet(Btshow);
		}
	}
	WcCount++;
	if(WcCount >= WCFLASHTIMER)
	{
		WcCount = 0;
		if(Wcflash)
		{
			Wcshow ^= 1;
			UserSigLed_WCSet(Wcshow);
		}
	}
}

void UserSigLed_Timer(void)
{
	if(usersigid)
	{
		sys_timer_del(usersigid);
		usersigid = 0;
	}
	usersigid = sys_timer_add(NULL, UserSigLed_TimerHandle,10);
}



