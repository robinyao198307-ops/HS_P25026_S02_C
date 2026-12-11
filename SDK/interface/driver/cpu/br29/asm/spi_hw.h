#ifndef	_SPI_HW_H_
#define _SPI_HW_H_

#include "typedef.h"
#include "generic/ioctl.h"

#define SUPPORT_SPI0  0   //是否使能SPI0
#define SUPPORT_SPI1  1   //是否使能SPI1
#define SPI1_SUPPORT_UNIDIR_4BIT  1   //spi 4bit
#define SUPPORT_SPI2  0   //是否使能spi2
#define SPI2_SUPPORT_UNIDIR_4BIT  0   //spi 4bit

#define  SPI_HW_FIXED_IO
#define  SPI1_HW_FIXED_IO_GROUP_NUM 4
#define  SPI1_HW_FIXED_IO_GROUP_SEL(x)   JL_IOMC->IOMC0 &= ~BIT(18); \
                                         SFR(JL_IOMC->IOMC0, 19, 2, x)

#define  SPI1_HW_FIXED_IO_A /*clk*/ IO_PORTA_02, \
                           /* do*/ IO_PORTA_03, \
                           /* di*/ IO_PORTA_04, \
                           /* d2*/ IO_PORTA_05, \
                           /* d3*/ IO_PORTA_06,

#define  SPI1_HW_FIXED_IO_B /*clk*/ IO_PORTC_04, \
                           /* do*/ IO_PORTC_05, \
                           /* di*/ IO_PORTC_03, \
                           /* d2*/ IO_PORTC_02, \
                           /* d3*/ IO_PORTC_01,

#define  SPI1_HW_FIXED_IO_C /*clk*/ IO_PORTB_06, \
                           /* do*/ IO_PORTB_07, \
                           /* di*/ IO_PORTB_05, \
                           /* d2*/ IO_PORTC_02, \
                           /* d3*/ IO_PORTC_01,

#define  SPI1_HW_FIXED_IO_D /*clk*/ IO_PORT_DP, \
                           /* do*/ IO_PORT_DM, \
                           /* di*/ IO_PORTC_03, \
                           /* d2*/ IO_PORTC_02, \
                           /* d3*/ IO_PORTC_01,


typedef enum spi_index {
    HW_SPI0, //SPI0系统已使用
    HW_SPI1,
    HW_SPI_MAX_NUM,
} hw_spi_dev;

enum spi_bit_mode {
    SPI_FIRST_BIT_MSB,  //7,6,5,4,3,2,1,0
    SPI_FIRST_BIT_LSB,  //0,1,2,3,4,5,6,7
    SPI_FIRST_BIT_BIT3, //3,2,1,0,7,6,5,4
    SPI_FIRST_BIT_BIT4, //4,5,6,7,0,1,2,3
};
#endif

