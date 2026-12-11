#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".irkey_config.data.bss")
#pragma data_seg(".irkey_config.data")
#pragma const_seg(".irkey_config.text.const")
#pragma code_seg(".irkey_config.text")
#endif
#include "app_config.h"
#include "gpio_config.h"
#include "key/irkey.h"
#include "key_driver.h"
#include "utils/syscfg_id.h"


struct _cfg_irkey {
    u8  len;
    u16 uuid_key_value;
    u16 source_value;
} __attribute__((packed));


struct irkey_info {
    u16 io_uuid;
    struct _cfg_irkey cfg_key_list[CONFIG_IRKEY_MAX_NUM];
};

static struct irkey_platform_data platform_data;

static const u16 irkey_uuid_table[][2] = {
    { 0xf067, KEY_IR_NUM0 },
    { 0xf068, KEY_IR_NUM1 },
    { 0xf069, KEY_IR_NUM2 },
    { 0xf06a, KEY_IR_NUM3 },
    { 0xf06b, KEY_IR_NUM4 },
    { 0xf06c, KEY_IR_NUM5 },
    { 0xf06d, KEY_IR_NUM6 },
    { 0xf06e, KEY_IR_NUM7 },
    { 0xf06f, KEY_IR_NUM8 },
    { 0xf070, KEY_IR_NUM9 },
    { 0xfd98, KEY_IR_NUM10 },
    { 0xfd99, KEY_IR_NUM11 },
    { 0xfd9a, KEY_IR_NUM12 },
    { 0xfd9b, KEY_IR_NUM13 },
    { 0xfd9c, KEY_IR_NUM14 },
    { 0xfd9d, KEY_IR_NUM15 },
    { 0xfd9e, KEY_IR_NUM16 },
    { 0xfd9f, KEY_IR_NUM17 },
    { 0xfda0, KEY_IR_NUM18 },
    { 0xfda1, KEY_IR_NUM19 },
    { 0xfdb9, KEY_IR_NUM20 },
    { 0xfdba, KEY_IR_NUM21 },
    { 0xfdbb, KEY_IR_NUM22 },
    { 0xfdbc, KEY_IR_NUM23 },
    { 0xfdbd, KEY_IR_NUM24 },
    { 0xfdbe, KEY_IR_NUM25 },
    { 0xfdbf, KEY_IR_NUM26 },
    { 0xfdc0, KEY_IR_NUM27 },
    { 0xfdc1, KEY_IR_NUM28 },
    { 0xfdc2, KEY_IR_NUM29 },
    { 0xfdda, KEY_IR_NUM30 },
    { 0xfddb, KEY_IR_NUM31 },
    { 0xfddc, KEY_IR_NUM32 },
    { 0xfddd, KEY_IR_NUM33 },
    { 0xfdde, KEY_IR_NUM34 },
};

static u8 uuid2keyValue(u16 uuid)
{
    for (int i = 0; i < ARRAY_SIZE(irkey_uuid_table); i++) {
        if (irkey_uuid_table[i][0] == uuid) {
            return irkey_uuid_table[i][1];
        }
    }

    return 0xff;
}


const struct irkey_platform_data *get_irkey_platform_data()
{
    struct irkey_info info;

    if (platform_data.enable) {
        return &platform_data;
    }

    int len = syscfg_read(CFG_IRFLT_ID, &info, sizeof(struct irkey_info));
    /* int len = syscfg_read(CFG_IRFLT_ID, &info, 200);//for test */
    /* put_buf((u8 *)&info, len); */

    if (len <= 0) {
        puts("ERR:Can not read the irkey config,total adkeys should <= CONFIG_IRKEY_MAX_NUM\n");
        return NULL;
    }
    printf("irkey info len: %d\n", len);
    platform_data.num =  CONFIG_IRKEY_MAX_NUM - ((sizeof(info) - len) / sizeof(struct _cfg_irkey));
    platform_data.port = uuid2gpio(info.io_uuid);

    printf("key_numbers: %d\n", platform_data.num);
    printf("irkey port: %d\n", platform_data.port);


    for (int i = 0; i < platform_data.num; i++) {
        platform_data.IRff00_2_keynum[i].source_value = info.cfg_key_list[i].source_value;
        platform_data.IRff00_2_keynum[i].key_value = uuid2keyValue(info.cfg_key_list[i].uuid_key_value);

        printf("IRkey:%d,source_value:0x%x,key_value:%d\n", i, platform_data.IRff00_2_keynum[i].source_value, platform_data.IRff00_2_keynum[i].key_value);
    }
    platform_data.enable    = 1;

    return &platform_data;
}


int get_irkey_io()
{
#if TCFG_IRKEY_ENABLE
    if (platform_data.enable) {
        return platform_data.port;
    }
#endif
    return -1;
}
