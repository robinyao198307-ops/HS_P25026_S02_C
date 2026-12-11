#ifndef __USER_DEFINE__H__
#define __USER_DEFINE__H__

#define MAINVERSION1	(0)
#define MAINVERSION2	(5)
#define USERVERSION1	(3)
#define USERVERSION2	(0)
//如果同一天有多个版本则修改下面的数字
#define VERSIONNUM1  0
#define VERSIONNUM2  1

#define USERS02ORS02L	0


///////////////////////////////////////////////////
///display
#define MAXLEDLEVEL (3)


#define DRIVERBUFFERSIZE	(14)
#define DIGBUFFERSIZE		(20)
#define ICONBUFFERSIZE		(20)



#define USERFUNC_RTC	1
#define USERRTC_INSIDE	1
#define USERCOM_UART	1

#define USERLED_RGB		1
#define USERFUNC_BAT	0
#define USERFUNC_NTC	0
#define NTCCHANNEL  AD_CH_PA10



///////////////////////////////////////////////////
///timer
#define USERCOMMTIMER	100	//100ms
#define USERPAINTTIMER	50	//50ms
#define USERDEVCHKTIMER	10	//10ms


//customer

#define	CUSTOMERKEY_1_ALARM			0
#define	CUSTOMERKEY_2_BT			1
#define	CUSTOMERKEY_3_ALVOICE		2
#define	CUSTOMERKEY_4_SCREENLIGHT	3
#define	CUSTOMERKEY_5_SUB			4
#define	CUSTOMERKEY_6_ADD			5
#define	CUSTOMERKEY_7_MODE			6

#define	CUSTOMERKEY_8_TOUCH		7

#define CHGSTATE_OUT	0
#define CHGSTATE_ING	1
#define CHGSTATE_FULL	2
#define CHGSTATE_ERR	3

#define WCSTATE_IDLE	0
#define WCSTATE_ING		1
#define WCSTATE_FULL	2
#define WCSTATE_ERR		3

#endif
