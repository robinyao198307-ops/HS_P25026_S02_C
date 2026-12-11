#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".board_config.data.bss")
#pragma data_seg(".board_config.data")
#pragma const_seg(".board_config.text.const")
#pragma code_seg(".board_config.text")
#endif
#include "asm/power_interface.h"
#include "asm/sdmmc.h"
#include "resource_multiplex.h"
#include "gpadc.h"
#include "app_config.h"
#include "app_power_config.h"
#include "gpio_config.h"

extern void bt_wl_sync_clk_en(void);
#if TCFG_APP_FM_EN
#include "fm_manage.h"

FM_DEV_PLATFORM_DATA_BEGIN(fm_dev_data)
.iic_hdl = 0,
 .iic_delay = 50,
  FM_DEV_PLATFORM_DATA_END();
#endif

void board_init()
{
    board_power_init();

#if TCFG_UPDATE_UART_IO_EN
    {
#include "uart_update.h"
        uart_update_cfg  update_cfg = {
            .rx = IO_PORTA_02,
            .tx = IO_PORTA_03,
        };
        uart_update_init(&update_cfg);
    }
#endif

    adc_init();

#if TCFG_SDPG_ALWAYS_ENABLE
    sdpg_config(SDPG_IO_OUTPUT_H);
    os_time_dly(1);
    sdpg_config(SDPG_IO_OUTPUT_H_HD_HD0);
    os_time_dly(1);
    sdpg_config(SDPG_IO_OUTPUT_H_PG);
#endif

#if 0
    volatage_trim_init();

#endif
    bt_wl_sync_clk_en();

#if TCFG_APP_FM_EN
    y_printf(">> Func:%s, Line:%d, call: fm_dev_init Func!\n", __func__, __LINE__);
    fm_dev_init((void *)(&fm_dev_data));
#endif

#if LED_LYRICS_ENABLE
#include "led_lyric.h"
    lrc_wake_up_push();
#endif
#if (defined(AD10X_WITHOUT_FLASH) && AD10X_WITHOUT_FLASH)
#include "asm/sh50_isp.h"
    sh50_isp_up_code();
#endif
	UserInit_IOInit();
	UserInit_VarInit();
}
struct multi_gpio_cfg_item {
    u8 len;
    u16 uuid[4];
} __attribute__((packed));

static int resource_multiplex_config(void)
{
#if 0
    u32 mux_io[2];
    mux_io[0] = IO_PORTB_01;
    mux_io[1] = IO_PORTC_03;
    resource_multiplex_register(2, mux_io);

    mux_io[0] = IO_PORTC_04;
    resource_multiplex_register(1, mux_io);

    mux_io[0] = IO_PORTC_05;
    resource_multiplex_register(1, mux_io);

    mux_io[0] = IO_PORT_DM;
    resource_multiplex_register(1, mux_io);
#else
    u32 mux_io[4];
    struct multi_gpio_cfg_item item;
    u8 *ptr = (u8 *) &item;
    u8 item_len = 0;
    int len = 0;
    u16 total_len = 0;
    len = syscfg_read_item(CFG_ID_MULTIPLEX_IO_CFG, 0, &item_len, 1);
    while (len && item_len) {
        for (u8 j = 0; j < (1 + item_len); j++) {
            syscfg_read_item(CFG_ID_MULTIPLEX_IO_CFG, total_len, ptr + j, 1);
            total_len++;
        }
        u8 port_num = item.len / 2;
        for (u8 port_cnt = 0; port_cnt < port_num; port_cnt++) {
            mux_io[port_cnt] = uuid2gpio(item.uuid[port_cnt]);
            /* printf("\n gpio:%x \n",mux_io[port_cnt]);  */
        }
        resource_multiplex_register(port_num, mux_io);
        item_len = 0;
        len = syscfg_read_item(CFG_ID_MULTIPLEX_IO_CFG, total_len, &item_len, 1);
        if (item_len > 8) { //限制一组最多4个IO
            item_len = 0;
        }
    }
#endif
    return 0;
}
early_initcall(resource_multiplex_config);

