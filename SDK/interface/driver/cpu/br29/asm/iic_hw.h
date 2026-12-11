#ifndef __IIC_HW_H__
#define __IIC_HW_H__

#define HW_IIC0_IRQ_PRIORITY  3//中断优先级，范围:0~7(低~高)
#define MAX_HW_IIC_NUM                  1
enum {
    HW_IIC_0,
};

/*iic0：固定io:
 *         scl,sda
 *       A: DP, DM
 *       B:PC4,PC5
 *       C:PB6,PB7
 *       D:PA5,PA6
 *
*/

#define  IIC_HW_NO_SUPPORT_DMA
#define  IIC_HW_NO_SUPPORT_DMA_IDX 0
#define  IIC_HW_FIXED_IO
#define  IIC_HW_FIXED_IO_IDX 0
#define  IIC_HW_FIXED_IO_INIT(scl_pin,sda_pin) \
    if(((scl_pin==IO_PORT_DP))&&((sda_pin==IO_PORT_DM))){      \
        SFR(JL_IOMC->IOMC0,9,2,0);                        \
    }else if(((scl_pin==IO_PORTC_04))&&((sda_pin==IO_PORTC_05))){ \
        SFR(JL_IOMC->IOMC0,9,2,1);                        \
    }else if(((scl_pin==IO_PORTB_06))&&((sda_pin==IO_PORTB_07))){ \
        SFR(JL_IOMC->IOMC0,9,2,2);                        \
    }else if(((scl_pin==IO_PORTA_05))&&((sda_pin==IO_PORTA_06))){ \
        SFR(JL_IOMC->IOMC0,9,2,3);                        \
    }else {                       \
        return IIC_ERROR_PARAM_ERROR; \
    } \


#endif

