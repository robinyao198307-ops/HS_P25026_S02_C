#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".key_wakeup.data.bss")
#pragma data_seg(".key_wakeup.data")
#pragma const_seg(".key_wakeup.text.const")
#pragma code_seg(".key_wakeup.text")
#endif
#include "asm/power_interface.h"
#include "app_config.h"
#include "gpio.h"
#include "adkey.h"
#include "iokey.h"
#include "user_Public.h"


static struct _p33_io_wakeup_config port0 = {
    .pullup_down_enable = 1,
    .filter      		= PORT_FLT_1ms,
    .edge               = FALLING_EDGE,
    .gpio              = BT_KEY1,
};

static struct _p33_io_wakeup_config port1 = {
    .pullup_down_enable = 1,
    .filter      		= PORT_FLT_1ms,
    .edge               = FALLING_EDGE,
    .gpio              = BT_KEY3,
};

static struct _p33_io_wakeup_config port2 = {
    .pullup_down_enable = 1,
    .filter      		= PORT_FLT_1ms,
    .edge               = FALLING_EDGE,
    .gpio              = BT_CHGPORT,
};


void key_wakeup_init()
{
#if (!TCFG_LP_TOUCH_KEY_ENABLE)
#if TCFG_ADKEY_ENABLE
    const struct adkey_platform_data *data = get_adkey_platform_data();
    port0.gpio = data->adkey_pin;
    port0.pullup_down_enable = data->extern_up_en ? 0 : 1;
#endif

#if TCFG_IOKEY_ENABLE
    const struct iokey_platform_data *data = get_iokey_platform_data();
    u8 wakeup_key_num = 1;      //默认0号按键做唤醒，需要可以自行修改按键号
    if (data->port[wakeup_key_num].connect_way == ONE_PORT_TO_LOW) {
        port0.pullup_down_enable = 1;
        port0.edge  = FALLING_EDGE;
        port0.gpio  = data->port[wakeup_key_num].key_type.one_io.port;
    } else if (data->port[wakeup_key_num].connect_way == ONE_PORT_TO_HIGH) {
        port0.pullup_down_enable = 1;
        port0.edge  = RISING_EDGE;
        port0.gpio  = data->port[wakeup_key_num].key_type.one_io.port;
    } else if (data->port[wakeup_key_num].connect_way == DOUBLE_PORT_TO_IO) {
        port0.pullup_down_enable = 0;
        port0.edge  = FALLING_EDGE;
        port0.gpio  =  data->port[wakeup_key_num].key_type.two_io.in_port;
    }
#endif
    p33_io_wakeup_port_init(&port0);
    p33_io_wakeup_enable(port0.gpio, 1);
    p33_io_wakeup_port_init(&port1);
    p33_io_wakeup_enable(port1.gpio, 1);
    p33_io_wakeup_port_init(&port2);
    p33_io_wakeup_enable(port2.gpio, 1);
#endif
}
