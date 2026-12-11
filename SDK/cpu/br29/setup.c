#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".setup.data.bss")
#pragma data_seg(".setup.data")
#pragma const_seg(".setup.text.const")
#pragma code_seg(".setup.text")
#endif
#include "cpu/includes.h"
#include "system/includes.h"
#include "cpu/includes.h"
#include "app_config.h"
#include "asm/power_interface.h"
#include "uart.h"

#include "user_Public.h"

#define LOG_TAG             "[SETUP]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
#define LOG_CLI_ENABLE
#include "debug.h"

extern void sys_timer_init(void);
extern void tick_timer_init(void);
extern void vPortSysSleepInit(void);
extern u8 power_reset_source_dump(void);
extern void exception_irq_handler(void);
extern int __crc16_mutex_init();



#if 0
___interrupt
void exception_irq_handler(void)
{
    ___trig;

    exception_analyze();

    log_flush();
    while (1);
}
#endif



/*
 * 此函数在cpu0上电后首先被调用,负责初始化cpu内部模块
 *
 * 此函数返回后，操作系统才开始初始化并运行
 *
 */

#if 0
static void early_putchar(char a)
{
    if (a == '\n') {
        UT2_BUF = '\r';
        __asm_csync();
        while ((UT2_CON & BIT(15)) == 0);
    }
    UT2_BUF = a;
    __asm_csync();
    while ((UT2_CON & BIT(15)) == 0);
}

void early_puts(char *s)
{
    do {
        early_putchar(*s);
    } while (*(++s));
}
#endif

void cpu_assert_debug()
{
    asm("[--sp] = {rets}");
#if CONFIG_DEBUG_ENABLE
    log_flush();
    local_irq_disable();
    while (1);
#else
    system_reset(ASSERT_FLAG);
#endif
}

void timer(void *p)
{
    /* DEBUG_SINGAL_1S(1); */
    extern void task_info_output(int size);
    task_info_output(0);
    mem_stats();
    /* sys_timer_dump_time(); */
    /* printf("cpu %d run", current_cpu_id()); */
    /* DEBUG_SINGAL_1S(0);*/
}

extern void sputchar(char c);
extern void sput_buf(const u8 *buf, int len);
void sput_u32hex(u32 dat);
void *vmem_get_phy_adr(void *vaddr);

__attribute__((weak))
void maskrom_init(void)
{
    return;
}


//==================================================//

void memory_init(void);

extern int ISR_BASE;
AT(.volatile_ram_code)
void *ota_jump_mode_param_prepare(u32 spi_port)
{
    struct boot_soft_flag_t *boot_soft_flag = (struct boot_soft_flag_t *)&ISR_BASE;
    /* memset((u8 *)boot_soft_flag, 0x0, sizeof(struct boot_soft_flag_t)); */
    /* boot_soft_flag->flag4.fast_boot_ctrl.flash_spi_baud = 1; */
    /* #<{(| boot_soft_flag.flag0.boot_ctrl.flash_port = spi_port; |)}># */
    /* boot_soft_flag->flag0.boot_ctrl.flash_port = (JL_IOMAP->CON0 & BIT(16) ? 1 : 0) + 1; */
    return (void *)boot_soft_flag;
}

__attribute__((weak))
void app_main()
{
    while (1) {
        asm("idle");
    }
}

void mask_init(void *, void *);
void boot_init_hook(void *_info)
{
    mask_init(NULL, NULL);

    u32 gpio_porta_value = 0xffffffff;
    u32 gpio_portb_value = 0xffffffff;
    u32 gpio_portc_value = 0xffffffff;

    //MCLR
    if (p33_rx_1byte(P3_PR_PWR) & BIT(3)) {
        gpio_portc_value &= ~BIT(1);
    }

    //p3vdd io
    gpio_portb_value &= ~(BIT(0) | BIT(1));

    //4线
#define GET_SFC_MODE()		((JL_SFC->CON >> 8) & 0xf)
    u8 sfc_mode = GET_SFC_MODE();
    switch (sfc_mode) {
    case 0b0011:
    case 0b0101:
    case 0b0111:
    case 0b1001:
        gpio_porta_value &= ~(BIT(5) | BIT(6));
        break;
    }

    if (p33_rx_1byte(P3_LS_EN) & BIT(2)) {
        if (p33_rx_1byte(P3_WKUP_SRC) & BIT(1)) {
            JL_PORTA->DIR |= gpio_porta_value;
            JL_PORTB->DIR |= gpio_portb_value;
            JL_PORTC->DIR |= gpio_portc_value;

            JL_PORTA->PU0 &= ~(gpio_porta_value);
            JL_PORTB->PU0 &= ~(gpio_portb_value);
            JL_PORTC->PU0 &= ~(gpio_portc_value);

            JL_PORTA->PD0 &= ~(gpio_porta_value);
            JL_PORTB->PD0 &= ~(gpio_portb_value);
            JL_PORTC->PD0 &= ~(gpio_portc_value);

            p33_or_1byte(P3_RST_CON0, BIT(4));
            p33_tx_1byte(P3_LS_EN, 0x00);
            p33_tx_1byte(P3_ANA_LAT, 0x00);

        }
    }
}

void setup_arch()
{
    q32DSP(core_num())->PMU_CON1 &= ~BIT(8); //open bpu

    //关闭所有timer的ie使能
    bit_clr_ie(IRQ_TIME0_IDX);
    bit_clr_ie(IRQ_TIME1_IDX);
    bit_clr_ie(IRQ_TIME2_IDX);
    bit_clr_ie(IRQ_TIME3_IDX);
    /* bit_clr_ie(IRQ_TIME4_IDX); */
    /* bit_clr_ie(IRQ_TIME5_IDX); */

    memory_init();

    wdt_init(WDT_8S);
    /* wdt_close(); */

    /* efuse_init(); */

    clk_voltage_init(TCFG_CLOCK_MODE, DVDD_VOL_SEL_120V);

#if defined TCFG_FIX_CLOCK_FREQ && (TCFG_FIX_CLOCK_FREQ == 240000000)
    clk_early_init(PLL_REF_XOSC_DIFF, TCFG_CLOCK_OSC_HZ, 240 * MHz);
#else
    clk_early_init(PLL_REF_XOSC_DIFF, TCFG_CLOCK_OSC_HZ, 192 * MHz);
#endif

    os_init();
    tick_timer_init();

    //上电初始所有io
    /* port_init(); */
    /* port_hd_init(1); */

#if CONFIG_DEBUG_ENABLE || CONFIG_DEBUG_LITE_ENABLE
    void debug_uart_init();
    debug_uart_init();

#if CONFIG_DEBUG_ENABLE
    log_early_init(1024);
#endif
#endif

    putbyte('#');
    putbyte('#');
    putbyte('#');
    putbyte('#');
    putbyte('#');
    putbyte('#');
    putbyte('#');
    putbyte('#');


    log_i("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    log_i("         setup_arch %s %s", __DATE__, __TIME__);
    log_i("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

    clock_dump();

    power_early_flowing();

#if TCFG_LONG_PRESS_RESET_ENABLE
    gpio_longpress_pin0_reset_config(TCFG_LONG_PRESS_RESET_PORT, TCFG_LONG_PRESS_RESET_LEVEL, TCFG_LONG_PRESS_RESET_TIME, 1, TCFG_LONG_PRESS_RESET_INSIDE_PULL_UP_DOWN);
#else
    gpio_longpress_pin0_reset_config(IO_PORTB_01, 0, 0, 1, 1);
#endif

    //Register debugger interrupt
    request_irq(0, 2, exception_irq_handler, 0);
    request_irq(1, 2, exception_irq_handler, 0);

#ifdef CONFIG_CODE_MOVABLE_ENABLE
    code_movable_init();
#endif

    sys_timer_init();

    debug_init();

    __crc16_mutex_init();

    /* sys_timer_add(NULL, timer, 5 * 1000); */

	rxportwakeupfg = 0;
	poweronway = 0;


	/* sys_timer_add(NULL, timer, 5 * 1000); */

	u32 i = 0;
	for(i = 0; i <= PWR_WKUP_REASON_RESERVE; i++)
	{
		if(is_wakeup_source(i))
		{
			printf("~~~~~~~~~~~   ~~~ is_wakeup_source = %d~~%d~~~~~~~~~~~~~\n",i,PWR_WK_REASON_PORT_EDGE);
			if(i == PWR_WK_REASON_PORT_EDGE)
			{
				printf("PWR_WK_REASON_PORT_EDGE\n");
				if(is_gpio_wakeup(BT_KEY1))
				{
					printf("BT_KEY1\n");
					rxportwakeupfg = 1;
				}
				if(is_gpio_wakeup(BT_KEY2))
				{
					printf("BT_KEY2\n");
				}
				if(is_gpio_wakeup(BT_KEY3))
				{
					printf("BT_KEY3\n");
					ledwakeupfg = 1;
				}
				if(is_gpio_wakeup(BT_KEY4))
				{
					printf("BT_KEY4\n");
				}
				if(is_gpio_wakeup(BT_CHGPORT))
				{
					printf("BT_CHGPORT\n");
					chgwakeupfg = 1;
				}
			}
		}
	}


	for(i = 0; i <= RST_REASON_RESERVE; i++)
	{
		if(is_reset_source(i))
		{
			printf("~~~~~~~~~~~~~~ is_reset_source = %d~~~~~~~~~~~~~\n",i);
			if(i == MSYS_P33_RST)
			{
				printf("MSYS_P33_RST\n");
				if(is_reset_source(P33_VDDIO_POR_RST))
				{
					printf("P33_VDDIO_POR_RST\n");
					poweronway = 1;
				}
			}
		}
	}


    app_main();
}

