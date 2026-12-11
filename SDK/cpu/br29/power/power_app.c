#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".power_app.data.bss")
#pragma data_seg(".power_app.data")
#pragma const_seg(".power_app.text.const")
#pragma code_seg(".power_app.text")
#endif
#include "asm/power_interface.h"
#include "init.h"
#include "app_config.h"
#include "cpu/includes.h"
#include "gpio_config.h"
#include "rtc.h"

#include "user_Public.h"
//-------------------------------------------------------------------
/*config
 */
#define CONFIG_UART_DEBUG_ENABLE	CONFIG_DEBUG_ENABLE
#ifdef TCFG_DEBUG_UART_TX_PIN
#define CONFIG_UART_DEBUG_PORT		TCFG_DEBUG_UART_TX_PIN
#else
#define CONFIG_UART_DEBUG_PORT		-1
#endif

#define DO_PLATFORM_UNINITCALL()	do_platform_uninitcall()


/*-----------------------------------------------------------------------
 *进入、退出低功耗函数回调状态，函数单核操作、关中断，请勿做耗时操作
 *
 */
static u32 usb_io_con = 0;
void sleep_enter_callback(u8 step)
{
    /* 此函数禁止添加打印 */
    putchar('<');
}

void sleep_exit_callback(u32 usec)
{
    putchar('>');
}

//maskrom 使用到的io
static void __mask_io_cfg()
{
    struct boot_soft_flag_t boot_soft_flag = {0};

    boot_soft_flag.flag0.boot_ctrl.flash_power_keep = 0;
    boot_soft_flag.flag0.boot_ctrl.skip_flash_reset = 0;
    boot_soft_flag.flag0.boot_ctrl.sfc_fast_boot = 0;

    boot_soft_flag.flag1.usb_io.usbdm = SOFTFLAG_HIGH_RESISTANCE;
    boot_soft_flag.flag1.usb_io.usbdp = SOFTFLAG_HIGH_RESISTANCE;

    boot_soft_flag.flag2.pa5_pa6.pa5 = SOFTFLAG_HIGH_RESISTANCE;
    boot_soft_flag.flag2.pa5_pa6.pa6 = SOFTFLAG_HIGH_RESISTANCE;

    boot_soft_flag.flag3.pp0_io.pp0 = SOFTFLAG_HIGH_RESISTANCE;
    boot_soft_flag.flag3.pp0_io.disable_uart_upgrade = 0;


    mask_softflag_config(&boot_soft_flag);
}

u8 power_soff_callback()
{
    DO_PLATFORM_UNINITCALL();
	UserPwmLed_Save();
    rtc_save_context_to_vm();

    __mask_io_cfg();

    void gpio_config_soft_poweroff(void);
    gpio_config_soft_poweroff();

    gpio_config_uninit();

    return 0;
}

void power_early_flowing()
{
    PORT_TABLE(g);

    init_boot_rom();

    printf("get_boot_rom(): %d", get_boot_rom());

    // 默认关闭长按复位0，由key_driver配置
    gpio_longpress_pin0_reset_config(IO_PORTB_01, 0, 2, 1, 1);

    //长按复位1默认配置8s，写保护
    /* gpio_longpress_pin1_reset_config(IO_LDOIN_DET, 1, 8, 1); */

#if CONFIG_UART_DEBUG_ENABLE
    PORT_PROTECT(CONFIG_UART_DEBUG_PORT);
#endif

    power_early_init((u32)gpio_config);

    __port_init(gpio_config);
}

//early_initcall(_power_early_init);

static int power_later_flowing()
{
    struct trim_param param;
    param.force_trim = 0;
    param.iovdd_tieup_vbat = 0;
    /* param.iovdd_level = power_pdata.power_param_p->vddiom_lev; */

    pmu_trim(&param);

    power_later_init(0);

    return 0;
}

late_initcall(power_later_flowing);

