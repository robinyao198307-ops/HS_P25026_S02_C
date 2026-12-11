#ifndef __P33_ACCESS_H__
#define __P33_ACCESS_H__

//
//
//					for p33 access
//
//
//
/**************************************************************/

#include "asm/power_interface.h"
//ROM

#define p33_cs_h(addr)            JL_PMU->SPI_CON  |= BIT(0)
#define p33_cs_l                  JL_PMU->SPI_CON  &= ~BIT(0)

#define P33_OR              0b001
#define P33_AND             0b010
#define P33_XOR             0b011

u8 p33_buf(u8 buf);


void p33_xor_1byte(u16 addr, u8 data0);
//#define p33_xor_1byte(addr, data0)      (*((volatile u8 *)&addr + 0x300*4)  = data0)
// #define p33_xor_1byte(addr, data0)      addr ^= (data0)

void p33_or_1byte(u16 addr, u8 data0);
//#define p33_or_1byte(addr, data0)       (*((volatile u8 *)&addr + 0x200*4)  = data0)
// #define p33_or_1byte(addr, data0)       addr |= (data0)

void p33_and_1byte(u16 addr, u8 data0);
//#define p33_and_1byte(addr, data0)      (*((volatile u8 *)&addr + 0x100*4)  = (data0))
//#define p33_and_1byte(addr, data0)      addr &= (data0)

void p33_tx_1byte(u16 addr, u8 data0);
//#define p33_tx_1byte(addr, data0)       addr = data0

u8 p33_rx_1byte(u16 addr);
//#define p33_rx_1byte(addr)              addr

void P33_CON_SET(u16 addr, u8 start, u8 len, u8 data);

#define P33_CON_GET(sfr)    (p33_rx_1byte(sfr))

#define p33_fast_access(reg, data, en)           \
{ 												 \
    if (en) {                                    \
		p33_or_1byte(reg, (u8)(data));           \
    } else {                                     \
		p33_and_1byte(reg,(u8)~(data));          \
    }                                            \
}




#endif
