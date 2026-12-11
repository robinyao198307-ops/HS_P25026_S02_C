#include "system/includes.h"
#include "sdk_config.h"
#include "generic/typedef.h"
#include "asm/led_spi.h"

#define LED_SPI                 JL_SPI1
#ifdef TCFG_RGB_DAT_IO
#define LED_SPI_PORT            TCFG_RGB_DAT_IO//br29io
#else
#define LED_SPI_PORT            IO_PORTA_03//br29io
#endif
#define LED_SPI_DAT_BAUD        8000000
#define LED_SPI_REST_BAUD       1000000
#define LED_SPI_CLOCK_BASE		clk_get("spi")
#define LED_SPI_IRQ_PRIORITY       0//:0~7(~)

static OS_SEM led_spi_sem;
static u32 spi_do = 0;
static u8 led_spi_busy = 0;
static u8 led_spi_sus = 0;

___interrupt
void led_spi_isr()
{
    LED_SPI->CON &= ~BIT(13);   //
    LED_SPI->CON |=  BIT(14);   //pnding
    os_sem_post(&led_spi_sem);
    led_spi_busy = 0;
}

void led_spi_init(void)
{
    if ((u32)LED_SPI == (u32)JL_SPI0) {
        spi_do = LED_SPI_PORT;
        SFR(JL_IOMC->IOMC0, 16, 1, 1);
        gpio_set_function(IO_PORT_SPILT(spi_do), PORT_FUNC_SPI0_DA0);
        request_irq(IRQ_SPI0_IDX, LED_SPI_IRQ_PRIORITY, led_spi_isr, 0);
    } else if ((u32)LED_SPI == (u32)JL_SPI1) {
        spi_do = LED_SPI_PORT;
        SFR(JL_IOMC->IOMC0, 18, 1, 1);
        gpio_set_function(IO_PORT_SPILT(spi_do), PORT_FUNC_SPI1_DA0);
        request_irq(IRQ_SPI1_IDX, LED_SPI_IRQ_PRIORITY, led_spi_isr, 0);
    }
    gpio_set_mode(IO_PORT_SPILT(spi_do), PORT_OUTPUT_LOW);

    os_sem_create(&led_spi_sem, 1);

    LED_SPI->BUF = 0;
    LED_SPI->CON = 0x4021;
    LED_SPI->CON1 = 0;
}

void led_spi_rgb_to_24byte(u8 r, u8 g, u8 b, u8 *buf, int idx)
{
    buf = buf + idx * 24;
    u32 dat = ((g << 16) | (r << 8) | b);
    for (u8 i = 0; i < 24; i ++) {
        if (dat & BIT(23 - i)) {
            *(buf + i) = 0x7c;
        } else {
            *(buf + i) = 0x60;
        }
    }
}

void led_rgb_to_24byte2(u32 data, u8 *buf)
{
    u32 dat = data;
    for (u8 i = 0; i < 24; i ++) {
        ///要抓波形，发完一byte数据有个结束波形（如果开机是低电平，结束波形就是高，反之为低，时间为几十ns）
        ///根据结束波形的高低来确认BIT(7)的高低，要一样，因为结束后接着发下一byte的BIT(7)
        if (dat & BIT(23 - i)) {
            *(buf + i) = 0x7c;
        } else {
            *(buf + i) = 0x60;
        }
    }
}
void led_spi_rest()
{
    u8 tmp_buf[16] = {0};
    LED_SPI->BAUD = LED_SPI_CLOCK_BASE / LED_SPI_REST_BAUD - 1;
    LED_SPI->CON |= BIT(14);
    LED_SPI->ADR = (u32)tmp_buf;
    LED_SPI->CNT = 16;
    while (!(LED_SPI->CON & BIT(15)));
    LED_SPI->CON |= BIT(14);
}

void led_spi_send_rgbbuf(u8 *rgb_buf, u16 led_num) //rgb_buf  led_num * 24
{
    if (!led_num || led_spi_sus) {
        return;
    }
    /* while (led_spi_sus) { */
    /*     os_time_dly(1); */
    /* } */
    led_spi_busy = 1;
    led_spi_rest();
    LED_SPI->BAUD = LED_SPI_CLOCK_BASE / LED_SPI_DAT_BAUD - 1;
    LED_SPI->CON |= BIT(14);
    LED_SPI->ADR = (u32)rgb_buf;
    LED_SPI->CNT = led_num * 24;
    while (!(LED_SPI->CON & BIT(15)));
    LED_SPI->CON |= BIT(14);
    led_spi_busy = 0;
}

void led_spi_send_rgbbuf_isr(u8 *rgb_buf, u16 led_num) //rgb_buf  led_num * 24
{
    if (!led_num || led_spi_sus) {
        return;
    }
    /* while (led_spi_sus) { */
    /*     os_time_dly(1); */
    /* } */
    led_spi_busy = 1;
    os_sem_pend(&led_spi_sem, 0);
    led_spi_rest();
    LED_SPI->BAUD = LED_SPI_CLOCK_BASE / LED_SPI_DAT_BAUD - 1;
    LED_SPI->CON |= BIT(14);
    LED_SPI->ADR = (u32)rgb_buf;
    LED_SPI->CNT = led_num * 24;
    LED_SPI->CON |= BIT(13);//
}

u8 led_spi_suspend(void)
{
    if (led_spi_sus) {
        return 1;
    }
    if (led_spi_busy) {
        return 1;
    }
    gpio_set_mode(IO_PORT_SPILT(spi_do), PORT_HIGHZ);
    LED_SPI->CON |=  BIT(14);
    LED_SPI->CON &= ~BIT(0);
    led_spi_sus = 1;
    return 0;
}

u8 led_spi_resume(void)
{
    if (!led_spi_sus) {
        return 0;
    }
    gpio_set_mode(IO_PORT_SPILT(spi_do), PORT_OUTPUT_LOW);
    LED_SPI->BUF = 0;
    LED_SPI->CON = 0x4021;
    LED_SPI->CON1 = 0;
    led_spi_sus = 0;
    return 0;
}

#if 0 //test
static u8 spi_dat_buf[24 * 2] __attribute__((aligned(4)));
extern void wdt_clear();
void led_spi_test(void)
{
    printf("******************  led spi test  *******************\n");
    led_spi_init();
    u8 cnt = 0;
    u8 pulse = 0;
    while (1) {
        cnt ++;
        led_spi_rgb_to_24byte(cnt, 255 - cnt, 0, spi_dat_buf, 0);
        led_spi_rgb_to_24byte(0, 0, cnt, spi_dat_buf, 1);
#if 1
        led_spi_send_rgbbuf(spi_dat_buf, 2);        //等待的方式，建议用在发的数据量小的场合
#else
        led_spi_send_rgbbuf_isr(spi_dat_buf, 2);    //中断的方式，建议用在发的数据量大的场合
#endif
        mdelay(500);
        wdt_clear();
    }
}
#endif


