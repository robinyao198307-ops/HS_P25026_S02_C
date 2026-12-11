#ifndef __USER_IO_H__
#define __USER_IO_H__

#define		BT_KEY1						IO_PORTB_02  //夜灯
#define		BT_KEY2						IO_PORTB_03  //+
#define		BT_KEY3						IO_PORTC_05  //开机
#define		BT_KEY4						IO_PORTB_03  //-


#define		EN3V						IO_PORTA_04

////夜灯相关IO
#define    BT_LEDW1						IO_PORTA_03
#define    BT_LEDW2						IO_PORTA_00

//充电相关IO
#define    BT_CHG						IO_PORTB_06
#define    BT_FULL						IO_PORTB_05

//无线充电相关IO
#define    BT_WC1SING					IO_PORTP_00
#define    BT_WC2SING					IO_PORTB_00

//MUTE 脚
#define    BT_MUTEPORT					IO_PORTB_07

//指示灯
#define    BT_SING1						IO_PORT_DP
#define    BT_SING2						IO_PORTC_03
#define    BT_SING3						IO_PORTC_04



#define    LED1							BT_LEDW1
#define    LED2							BT_LEDW2
#define	   BT_CHGPORT					BT_CHG
#define	   BT_FULLPORT					BT_FULL
#define	   WC5PORT						BT_WC1SING
#define	   WC15PORT						BT_WC2SING
#define	   AmpPort						BT_MUTEPORT
#define    BTSINGLED 					BT_SING2
#define    CHGSINGLED 					BT_SING1
#define    WCSINGLED 					BT_SING3
#define	   LEDPOWERPORT					EN3V






#endif
