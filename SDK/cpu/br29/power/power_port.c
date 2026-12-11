#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".power_port.data.bss")
#pragma data_seg(".power_port.data")
#pragma const_seg(".power_port.text.const")
#pragma code_seg(".power_port.text")
#endif
#include "asm/power_interface.h"
#include "asm/sdmmc.h"
#include "iokey.h"
#include "irkey.h"
#include "adkey.h"
#include "app_config.h"
#include "gpio.h"
#include "usb/otg.h"
#include "resource_multiplex.h"
#include "user_Public.h"

void gpio_config_soft_poweroff(void)
{
    struct _p33_io_wakeup_config wakeup_port = {0};
    wakeup_port.pullup_down_enable = 1;
    wakeup_port.filter = PORT_FLT_1ms;
    wakeup_port.edge = FALLING_EDGE;
    wakeup_port.gpio = IO_PORTB_01;


    PORT_TABLE(g);

#if TCFG_IOKEY_ENABLE
    PORT_PROTECT(get_iokey_power_io());
    wakeup_port.gpio = get_iokey_power_io();
#endif

#if TCFG_ADKEY_ENABLE
    PORT_PROTECT(get_adkey_io());
    wakeup_port.gpio = get_adkey_io();
#if TCFG_SOFTOFF_VDDIO_STATE
    const struct adkey_platform_data *adkey_ptr = NULL;
    adkey_ptr = get_adkey_platform_data();
    //adkey_ptr->extern_up_en 为1 说明使用了外部上拉
    if (adkey_ptr && adkey_ptr->extern_up_en) {
        wakeup_port.pullup_down_enable = 0;
    }
#endif
#endif

#if (!TCFG_LP_TOUCH_KEY_ENABLE)
    int wakeup_port_mux = resource_multiplex_is_registered(wakeup_port.gpio);
    if (wakeup_port_mux) {
        p33_io_wakeup_port_init(&wakeup_port);
        p33_io_wakeup_enable(wakeup_port.gpio, 1);
    }
#endif

#if TCFG_UDISK_ENABLE
    u8 otg_status = usb_otg_online(0);
    if (otg_status != IDLE_MODE) {
        PORT_PROTECT(IO_PORT_DP);
        PORT_PROTECT(IO_PORT_DM);
    }
#endif

#if TCFG_SDPG_ALWAYS_ENABLE
    sdpg_config(SDPG_IO_HI_Z);
#endif
	PORT_PROTECT(BT_CHGPORT);
	PORT_PROTECT(BT_FULLPORT);
	PORT_PROTECT(BT_KEY3);
	PORT_PROTECT(BT_KEY1);
//	PORT_PROTECT(IO_PORT_DM);

    __port_init(gpio_config);
}
