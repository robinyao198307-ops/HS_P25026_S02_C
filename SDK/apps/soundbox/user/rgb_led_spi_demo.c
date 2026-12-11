#include "system/includes.h"
#include "sdk_config.h"
#include "generic/typedef.h"
#include "rgb_led_spi_demo.h"
#include "timer.h"
#include "gpio.h"

#if TCFG_COMMON_CASE_EN && (TCFG_COMMON_CASE_NAME == 0x1)

#include "asm/led_spi.h"

static u8 spi_dat_buf[24 * 2] __attribute__((aligned(4)));

static int user_scan_led_stop = 0;

static int user_scan_led_timer = 0;

void user_scan_led_deal(void *priv)//此处做rgb数据处理（灯效数据处理）
{
    static u8 cnt = 0;
    static u8 wait_clr_buf = 0;
    if (!user_scan_led_stop) {
        cnt ++;
        led_spi_rgb_to_24byte(cnt, 255 - cnt, 0, spi_dat_buf, 0);
        led_spi_rgb_to_24byte(0, 0, cnt, spi_dat_buf, 1);
    }
    led_spi_send_rgbbuf(spi_dat_buf, 2);        //等待的方式，建议用在发的数据量小的场合
    if (user_scan_led_stop) {
        wait_clr_buf++;
        if (wait_clr_buf > 5) { //等待清零数据完全送入rgb灯中
            wait_clr_buf = 0;
            led_spi_suspend();
            gpio_set_mode(IO_PORT_SPILT(TCFG_RGB_CTL_IO), PORT_INPUT_PULLDOWN_10K);
            if (user_scan_led_timer) {
                sys_timer_del(user_scan_led_timer);
                user_scan_led_timer = 0;
            }
        }
    } else {
        wait_clr_buf = 0;
    }

}

void user_rgb_led_init(void)
{
    led_spi_init();
}

void user_rgb_led_enable(void)
{
    gpio_set_mode(IO_PORT_SPILT(TCFG_RGB_CTL_IO), PORT_OUTPUT_HIGH);
    user_scan_led_stop = 0;
    led_spi_resume();
    user_scan_led_timer = sys_timer_add(NULL, user_scan_led_deal, 50);

}



void user_rgb_led_disable(void)
{

    memset(spi_dat_buf, 0, sizeof(spi_dat_buf));
    user_scan_led_stop = 1;

}

void user_rgb_led_switch(void)
{
    if (user_scan_led_stop) {
        user_rgb_led_enable();
    } else {
        user_rgb_led_disable();
    }


}


#endif
