#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".lib_btctrler_config.data.bss")
#pragma data_seg(".lib_btctrler_config.data")
#pragma const_seg(".lib_btctrler_config.text.const")
#pragma code_seg(".lib_btctrler_config.text")
#endif
/*********************************************************************************************
    *   Filename        : btctrler_config.c

    *   Description     : Optimized Code & RAM (编译优化配置)

    *   Author          : Bingquan

    *   Email           : caibingquan@zh-jieli.com

    *   Last modifiled  : 2019-03-16 11:49

    *   Copyright:(c)JIELI  2011-2019  @ , All Rights Reserved.
*********************************************************************************************/
#include "app_config.h"
#include "system/includes.h"
#include "btcontroller_config.h"
#include "bt_common.h"

/**
 * @brief Bluetooth Module
 */

const int CONFIG_DONGLE_SPEAK_ENABLE         = TCFG_BT_DONGLE_ENABLE;
//固定使用正常发射功率的等级:0-使用不同模式的各自等级;1~10-固定发射功率等级
const int config_force_bt_pwr_tab_using_normal_level  = 0;
//配置BLE广播发射功率的等级:0-最大功率等级;1~10-固定发射功率等级
const int config_ble_adv_tx_pwr_level  = 0;

const int CONFIG_BLE_SYNC_WORD_BIT = 30;
const int CONFIG_LNA_CHECK_VAL = -80;


#if TCFG_BT_DUAL_CONN_ENABLE
const int CONFIG_LMP_CONNECTION_NUM = 2;
#else
const int CONFIG_LMP_CONNECTION_NUM = 1;
#endif



#if TCFG_USER_TWS_ENABLE

#if (BT_FOR_APP_EN || TCFG_USER_BLE_ENABLE)
const int config_btctler_modules        = BT_MODULE_CLASSIC | BT_MODULE_LE;
#else
#ifdef CONFIG_NEW_BREDR_ENABLE
#if (BT_FOR_APP_EN)
const int config_btctler_modules        = (BT_MODULE_CLASSIC | BT_MODULE_LE);
#else
const int config_btctler_modules        = (BT_MODULE_CLASSIC);
#endif
#else
const int config_btctler_modules        = (BT_MODULE_CLASSIC | BT_MODULE_LE);
#endif
#endif


#ifdef CONFIG_NEW_BREDR_ENABLE
const int config_btctler_le_tws                 = 0;
const int CONFIG_BTCTLER_FAST_CONNECT_ENABLE     = 0;
#if TCFG_DEC2TWS_ENABLE
const int CONFIG_TWS_WORK_MODE                  = 1;
#else
const int CONFIG_TWS_WORK_MODE                  = 2;
#endif

#if TWS_PURE_MONITOR_MODE
const int CONFIG_TWS_FORWARD_RUN_SLOT = 28;
u8 get_extws_nack_adjust(u8 per_v, int a2dp_dly_paly_time, int msec)
{
    return 0;
}
#else
const int CONFIG_TWS_FORWARD_RUN_SLOT = 48;
#endif

#ifdef CONFIG_SUPPORT_EX_TWS_ADJUST
const int CONFIG_EX_TWS_ADJUST                  = 1;
#else
const int CONFIG_EX_TWS_ADJUST                  = 0;
#endif
#if TCFG_KBOX_1T3_MODE_EN
const int CONFIG_EXTWS_NACK_LIMIT_INT_CNT       = 63;
#else
const int CONFIG_EXTWS_NACK_LIMIT_INT_CNT       = 20;
#endif

const int CONFIG_TWS_RUN_SLOT                   = 200;
const int CONFIG_PHONE_RUN_SLOT                 = 160;
const int CONFIG_TWS_LOW_LATENCY_RUN_SLOT       = 8;
const int CONFIG_PHONE_LOW_LATENCY_RUN_SLOT     = 120;
#else
const int config_btctler_le_tws         = 1;
const int CONFIG_BTCTLER_FAST_CONNECT_ENABLE     = 0;
#endif

const int CONFIG_BTCTLER_TWS_ENABLE     = 1;


#ifdef CONFIG_256K_FLASH
const int CONFIG_TWS_POWER_BALANCE_ENABLE   = 0;
const int CONFIG_LOW_LATENCY_ENABLE         = 0;
#else
const int CONFIG_TWS_POWER_BALANCE_ENABLE   = TCFG_TWS_POWER_BALANCE_ENABLE;
const int CONFIG_LOW_LATENCY_ENABLE         = 1;
#endif
const int CONFIG_MASTER_MAX_RX_BULK_PERSENT = 70;

#else //TCFG_USER_TWS_ENABLE

/* #if (TCFG_USER_BLE_ENABLE || GMA_EN) */
#if (TCFG_USER_BLE_ENABLE)
const int config_btctler_modules        = BT_MODULE_CLASSIC | BT_MODULE_LE;
#else
const int config_btctler_modules        = BT_MODULE_CLASSIC;
#endif
const int config_btctler_le_tws         = 0;
const int CONFIG_BTCTLER_TWS_ENABLE     = 0;
const int CONFIG_LOW_LATENCY_ENABLE     = 0;
const int CONFIG_MASTER_MAX_RX_BULK_PERSENT = 0;
const int CONFIG_TWS_POWER_BALANCE_ENABLE   = 0;
const int CONFIG_BTCTLER_FAST_CONNECT_ENABLE     = 0;

#endif

#if (TCFG_BT_SUPPORT_LHDC || TCFG_BT_SUPPORT_LDAC)//LHDC/LDAC使用较高码率时需要增大蓝牙buf
const int CONFIG_A2DP_MAX_BUF_SIZE          = 30 * 1024;
#else
#if ((TCFG_KBOX_1T3_MODE_EN) && (defined CONFIG_CPU_BR29) && (TCFG_USER_TWS_ENABLE))
const int CONFIG_A2DP_MAX_BUF_SIZE          = 18 * 1024;
#else
const int CONFIG_A2DP_MAX_BUF_SIZE          = 20 * 1024;
#endif

#if (TCFG_KBOX_1T3_WITH_TWS_MODE == 3)
const int CONFIG_BT_DUAL_MODE_MANAGER_ENABLE = 1;
#else
const int CONFIG_BT_DUAL_MODE_MANAGER_ENABLE = 0;
#endif

#endif
const int CONFIG_TWS_SUPER_TIMEOUT          = 2000;
const int CONFIG_BTCTLER_QOS_ENABLE         = 0;
const int CONFIG_A2DP_DATA_CACHE_LOW_AAC    = 100;
const int CONFIG_A2DP_DATA_CACHE_HI_AAC     = 150;
const int CONFIG_A2DP_DATA_CACHE_LOW_SBC    = 120;
const int CONFIG_A2DP_DATA_CACHE_HI_SBC     = 160;
//const int CONFIG_A2DP_DELAY_TIME            = 200;
const int CONFIG_A2DP_DELAY_TIME_LO         = 100;
#ifdef CONFIG_A2DP_GAME_MODE_DELAY_TIME
const int CONFIG_A2DP_SBC_DELAY_TIME_LO     = CONFIG_A2DP_GAME_MODE_DELAY_TIME + 12;
#else
const int CONFIG_A2DP_SBC_DELAY_TIME_LO     = 75;
#endif
const int CONFIG_JL_DONGLE_PLAYBACK_DYNAMIC_LATENCY_ENABLE  = 1;    //jl_dongle 动态延时

const int CONFIG_PAGE_POWER                 = 9;
const int CONFIG_PAGE_SCAN_POWER            = 9;
const int CONFIG_INQUIRY_POWER              = 7;
const int CONFIG_INQUIRY_SCAN_POWER         = 7;
const int CONFIG_DUT_POWER                  = 10;

#if (CONFIG_BT_MODE != BT_NORMAL)
const int config_btctler_hci_standard   = 1;
#else
const int config_btctler_hci_standard   = 0;
#endif

const int config_btctler_mode        = CONFIG_BT_MODE;


const int CONFIG_BTCTLER_TWS_FUN     = TWS_ESCO_FORWARD ; // TWS_ESCO_FORWARD

#if TCFG_TWS_AUTO_ROLE_SWITCH_ENABLE
const int CONFIG_TWS_AUTO_ROLE_SWITCH_ENABLE = 1;
#else
const int CONFIG_TWS_AUTO_ROLE_SWITCH_ENABLE = 0;
#endif
/*-----------------------------------------------------------*/

/**
 * @brief Bluetooth Classic setting
 */
const u8 rx_fre_offset_adjust_enable = 1;

const int config_bredr_fcc_fix_fre = 0;
const int ble_disable_wait_enable = 1;

const int config_btctler_eir_version_info_len = 21;

#ifdef CONFIG_256K_FLASH
const int CONFIG_TEST_DUT_CODE            = 1;
const int CONFIG_TEST_FCC_CODE            = 0;
const int CONFIG_TEST_DUT_ONLY_BOX_CODE   = 1;
#else
const int CONFIG_TEST_DUT_CODE            = 1;
const int CONFIG_TEST_FCC_CODE            = 1;
const int CONFIG_TEST_DUT_ONLY_BOX_CODE   = 0;
#endif

const int CONFIG_ESCO_MUX_RX_BULK_ENABLE  =  0;

const int CONFIG_BREDR_INQUIRY   =  0;
const int CONFIG_INQUIRY_PAGE_OFFSET_ADJUST =  0;

const int CONFIG_LMP_NAME_REQ_ENABLE  =  0;
const int CONFIG_LMP_PASSKEY_ENABLE  =  0;
const int CONFIG_LMP_MASTER_ESCO_ENABLE  =  0;
const int CONFIG_LMP_OOB_ENABLE  =  0;

#if TCFG_BT_HFP_ONLY_DISPLAY_BAT_ENABLE
#if TCFG_BT_SNIFF_ENABLE
const int CONFIG_BTCTLER_FUN = EDR_LMP_SUPPORT_SNIFF;
#else
const int CONFIG_BTCTLER_FUN = 0;
#endif
#else
#if TCFG_BT_SNIFF_ENABLE && TCFG_BT_SUPPORT_HFP
const int CONFIG_BTCTLER_FUN = EDR_LMP_SUPPORT_ESCO | EDR_LMP_SUPPORT_SNIFF;
#elif TCFG_BT_SUPPORT_HFP
const int CONFIG_BTCTLER_FUN = EDR_LMP_SUPPORT_ESCO;
#elif TCFG_BT_SNIFF_ENABLE
const int CONFIG_BTCTLER_FUN = EDR_LMP_SUPPORT_SNIFF;
#else
const int CONFIG_BTCTLER_FUN = 0;
#endif
#endif

#ifdef CONFIG_SUPPORT_WIFI_DETECT
#if TCFG_USER_TWS_ENABLE
const int CONFIG_WIFI_DETECT_ENABLE = 1;
const int CONFIG_TWS_AFH_ENABLE     = 1;
#else
const int CONFIG_WIFI_DETECT_ENABLE = 0;
const int CONFIG_TWS_AFH_ENABLE     = 0;
#endif

#else
#if defined CONFIG_CPU_BR50 || defined CONFIG_CPU_BR29
/* #if defined CONFIG_CPU_BR50 || defined CONFIG_CPU_BR52 || defined CONFIG_CPU_BR29 */
const int CONFIG_WIFI_DETECT_ENABLE = 3;

#if TCFG_USER_TWS_ENABLE
const int CONFIG_TWS_AFH_ENABLE     = 1;
#else
const int CONFIG_TWS_AFH_ENABLE     = 0;
#endif

#else
const int CONFIG_WIFI_DETECT_ENABLE = 0;
const int CONFIG_TWS_AFH_ENABLE     = 0;
#endif
#endif//end CONFIG_SUPPORT_WIFI_DETECT


const int ESCO_FORWARD_ENABLE = 0;
// *INDENT-ON*


//经典蓝牙加密流程默认单独使用一个任务处理
const int config_bt_function  = BT_ENCTRY_TASK;

///bredr 强制 做 maseter
const int config_btctler_bredr_master = 0;
const int config_btctler_dual_a2dp  = 0;

///afh maseter 使用app设置的map 通过USER_CTRL_AFH_CHANNEL 设置
const int config_bredr_afh_user = 0;
//bt PLL 温度跟随trim
const int config_bt_temperature_pll_trim = 0;
/*security check*/
const int config_bt_security_vulnerability = 0;

const int config_delete_link_key          = 1;           //配置是否连接失败返回PIN or Link Key Missing时删除linkKey

#if TCFG_BT_DUAL_CONN_ENABLE
const int config_lmp_support_multi_conn = 1;
#else
const int config_lmp_support_multi_conn = 0;
#endif
/*-----------------------------------------------------------*/

/**
 * @brief Bluetooth LE setting
 */

#if (TCFG_USER_BLE_ENABLE)

#if (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN)

#if (TCFG_USER_TWS_ENABLE && TCFG_APP_BT_EN && TCFG_KBOX_1T3_MODE_EN && (TCFG_KBOX_1T3_WITH_TWS_MODE == 3))
const u32 config_tws_bst_monitor_param = BIT(0);
#else
const u32 config_tws_bst_monitor_param = 0;
#endif

const int config_btctler_le_roles =
#if LEA_BIG_CTRLER_TX_EN
    (LE_ADV | LE_SLAVE | LE_SCAN) |
#endif /* LEA_BIG_CTRLER_TX_EN */
#if LEA_BIG_CTRLER_RX_EN
    (LE_SCAN | LE_MASTER | LE_INIT | LE_ADV | LE_SLAVE) |
#endif /* LEA_BIG_CTRLER_RX_EN */
    0;

#if TCFG_KBOX_1T3_MODE_EN
const uint64_t config_btctler_le_features = LL_FEAT_ISO_SYNC | LE_2M_PHY | CHANNEL_SELECTION_ALGORITHM_2 | LL_FEAT_VENDOR_BIG_SYNC_TRANSFER;
#else
const uint64_t config_btctler_le_features = LL_FEAT_ISO_BROADCASTER | LL_FEAT_ISO_SYNC | LE_2M_PHY | CHANNEL_SELECTION_ALGORITHM_2 | LE_EXTENDED_ADVERTISING | LE_PERIODIC_ADVERTISING;
#endif

// LE RAM Control
const int config_btctler_le_rx_nums = LEA_BIG_CTRLER_RX_EN ? 20 : 5;
const int config_btctler_le_acl_packet_length = LEA_BIG_CTRLER_TX_EN ? 255 : 27;
const int config_btctler_le_acl_total_nums    = 10;

#if TCFG_KBOX_1T3_MODE_EN
//pkt_v3 optimized_en:BIT(18)
#if defined(TCFG_BB_PKT_V3_EN) && TCFG_BB_PKT_V3_EN
const int config_bb_optimized_ctrl = BIT(18) | BIT(19) | VENDOR_BB_ISO_DIRECT_PUSH | BIT(5); //BIT(7);//|BIT(8);
#else
const int config_bb_optimized_ctrl = VENDOR_BB_ISO_DIRECT_PUSH;//BIT(7);//|BIT(8);
#endif
#else
const int config_bb_optimized_ctrl = 0;//BIT(7);//|BIT(8);
#endif

#elif (LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN)

const int config_btctler_le_roles =
#if LEA_CIG_CENTRAL_EN
    (LE_SCAN | LE_INIT | LE_MASTER) | LE_ADV |    //添加LE_ADV是为了测试盒用
#endif /* LEA_CIG_CENTRAL_EN */
#if LEA_CIG_PERIPHERAL_EN
    (LE_ADV | LE_SLAVE) |
#endif /*  LEA_CIG_PERIPHERAL_EN*/
    0;

const uint64_t config_btctler_le_features = LE_FEATURES_CIS | LE_2M_PHY | CHANNEL_SELECTION_ALGORITHM_2;

// LE RAM Control
const int config_btctler_le_rx_nums = LEA_CIG_PERIPHERAL_EN ? 20 : 5;
const int config_btctler_le_acl_packet_length =  LEA_CIG_CENTRAL_EN ? 255 : 27;
const int config_btctler_le_acl_total_nums    = 10;
const int config_bb_optimized_ctrl = BIT(13) | BIT(14) | BIT(20) | VENDOR_BB_ISO_DIRECT_PUSH | VENDOR_BB_DUAL_BD_SWITCH;
const u32 config_tws_bst_monitor_param = 0;

#else

const int config_btctler_le_roles    = (LE_INIT | LE_ADV | LE_SLAVE);
const uint64_t config_btctler_le_features = 0;
const int config_btctler_le_rx_nums = 5;
const int config_btctler_le_acl_packet_length = 27;
const int config_btctler_le_acl_total_nums = 5;
const int config_bb_optimized_ctrl = 0;
const u32 config_tws_bst_monitor_param = 0;

#endif

#else
const int config_btctler_le_roles    = 0;
const uint64_t config_btctler_le_features = 0;
const int config_btctler_le_rx_nums = 5;
const int config_btctler_le_acl_packet_length = 27;
const int config_btctler_le_acl_total_nums = 5;
const int config_bb_optimized_ctrl = 0;
const u32 config_tws_bst_monitor_param = 0;
#endif

// Master multi-link
const int config_btctler_le_master_multilink = 0;
const int config_btctler_le_slave_multilink = 0;
// LE RAM Control

#ifdef CONFIG_NEW_BREDR_ENABLE

#if (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN)
const int config_btctler_le_hw_nums = 6;
#elif (LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN)
const int config_btctler_le_hw_nums = 5;
#else
const int config_btctler_le_hw_nums = 1;
#endif
#else
const int config_btctler_le_hw_nums = 2;
#endif

const int config_btctler_le_iso_tx = 512;
#if defined(TCFG_BB_PKT_V3_EN) && TCFG_BB_PKT_V3_EN
typedef struct  {
    int rssi_thd1;
    int rssi_thd2;
    float delay_thd1;
    float delay_thd2;

    float delay_thd3;
    float delay_thd4;
    float recover_thd1;
    float recover_thd2;

    float recover_thd3;
    float recover_thd4;
    float  per_thd;
    int    delay_num_max;
    int    delay_num_fast;

    u8     delay_count_period1;
    u8      delay_count_period2;
    u8      recover_count_period;
    u8      delay_control_period;

    u8    log_en;
} pkt_v3_delay_judge_params_t;

const pkt_v3_delay_judge_params_t config_pkt_v3_param = {
    .log_en = 2,
    .rssi_thd1 = 70,
    .rssi_thd2 = 75,
    .delay_thd1 = 0.001,
    .delay_thd2 = 0.001,
    .delay_thd3 = 0.001, ///
    .delay_thd4 = 0.001, //

    .recover_thd1 = 0.001,
    .recover_thd2 = 0.001,
    .recover_thd3 = 0.002,
    .recover_thd4 = 0.002,

    .delay_num_max = 3,
    .delay_num_fast = 2,
    .per_thd = 0.002,

    .delay_count_period1 = 2,
    .delay_count_period2 = 4,
    .recover_count_period = 12,
    .delay_control_period = 2,
};

const int config_btctler_le_iso_rx = 1512 + 512;
#else
const int config_btctler_le_iso_rx = 1512;
#endif

const u64 config_default_big_chmap = 0;//0x1DFFDFFBFF;

const int config_btctler_le_slave_conn_update_winden = 2500;//range:100 to 2500

const int config_btctler_le_afh_en = 0;
#if (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN)
const u32 config_vendor_le_bb = 0;//VENDOR_BB_PIS_EN | VENDOR_BB_PIS_HB | VENDOR_BB_PIS_HB_M;// | VENDOR_BB_VENDOR_AFH;
#else
const u32 config_vendor_le_bb = 0;
#endif
const bool config_le_high_priority = 0;
const bool config_tws_le_role_sw = 0;

/*-----------------------------------------------------------*/
/**
 * @brief Bluetooth Analog setting
 */
/*-----------------------------------------------------------*/

#define TCFG_USER_BT_CLASSIC_ENABLE      1    //经典蓝牙使能，用于下面单ble dut设置

#if ((!TCFG_USER_BT_CLASSIC_ENABLE) && TCFG_USER_BLE_ENABLE)
const int config_btctler_single_carrier_en = 1;   ////单模ble才设置
#else
const int config_btctler_single_carrier_en = 0;
#endif

const int sniff_support_reset_anchor_point = 0;   //sniff状态下是否支持reset到最近一次通信点，用于HID

const int sniff_long_interval = (500 / 0.625);    //sniff状态下进入long interval的通信间隔(ms)

const int config_rf_oob = 0;

/*-----------------------------------------------------------*/

/**
 * @brief Log (Verbose/Info/Debug/Warn/Error)
 */
/*-----------------------------------------------------------*/
//RF part
const char log_tag_const_v_Analog  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_Analog  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_Analog  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_Analog  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_Analog  = CONFIG_DEBUG_LIB(0);

const char log_tag_const_v_RF  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_RF  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_RF  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_RF  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_RF  = CONFIG_DEBUG_LIB(0);

const char log_tag_const_v_BDMGR   = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_BDMGR   = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_BDMGR   = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_BDMGR   = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_BDMGR   = CONFIG_DEBUG_LIB(1);

//Classic part
const char log_tag_const_v_HCI_LMP   = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_HCI_LMP   = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_HCI_LMP   = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_HCI_LMP   = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_HCI_LMP   = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LMP  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LMP  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_LMP  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LMP  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LMP  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LINK   = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LINK   = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_LINK   = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_LINK   = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_LINK   = CONFIG_DEBUG_LIB(0);

//LE part
const char log_tag_const_v_LE_BB  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LE_BB  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LE_BB  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_LE_BB  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_LE_BB  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LE5_BB  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LE5_BB  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LE5_BB  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LE5_BB  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LE5_BB  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_HCI_LL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_HCI_LL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_HCI_LL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_HCI_LL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_HCI_LL  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_LL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_LL  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_E  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_E  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_E  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_E  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_E  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_M  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_M  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_M  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_M  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_M  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_ADV  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_ADV  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_ADV  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_ADV  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_ADV  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_SCAN  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_SCAN  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_SCAN  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_SCAN  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_SCAN  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_INIT  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_INIT  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_INIT  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_INIT  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_INIT  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_EXT_ADV  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_EXT_ADV  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_EXT_ADV  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_EXT_ADV  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_EXT_ADV  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_EXT_SCAN  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_EXT_SCAN  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_EXT_SCAN  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_EXT_SCAN  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_EXT_SCAN  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_EXT_INIT  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_EXT_INIT  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_EXT_INIT  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_EXT_INIT  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_EXT_INIT  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_TWS_ADV  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_TWS_ADV  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_TWS_ADV  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_TWS_ADV  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_TWS_ADV  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_TWS_SCAN  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_TWS_SCAN  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_TWS_SCAN  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_TWS_SCAN  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_TWS_SCAN  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_S  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_S  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_LL_S  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_S  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_S  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_RL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_RL  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_LL_RL  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_RL  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_RL  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_WL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_WL  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_LL_WL  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_WL  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_WL  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_AES  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_AES  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_AES  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_AES  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_AES  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_PADV  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_PADV  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_PADV  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_PADV  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_PADV  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_DX  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_DX  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_DX  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_DX  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_DX  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_PHY  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_PHY  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_PHY  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_PHY  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_PHY  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_AFH  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_i_LL_AFH  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_LL_AFH  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_LL_AFH  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_AFH  = CONFIG_DEBUG_LIB(1);

//HCI part
const char log_tag_const_v_Thread  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_Thread  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_Thread  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_Thread  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_Thread  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_HCI_STD  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_HCI_STD  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_HCI_STD  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_HCI_STD  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_HCI_STD  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_HCI_LL5  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_HCI_LL5  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_HCI_LL5  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_HCI_LL5  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_HCI_LL5  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_ISO  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_ISO  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_ISO  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_LL_ISO  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_LL_ISO  = CONFIG_DEBUG_LIB(0);

const char log_tag_const_v_LL_BIS  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_BIS  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_BIS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_BIS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_BIS  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_LL_CIS  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_LL_CIS  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_LL_CIS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_LL_CIS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_LL_CIS  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_BL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_BL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_BL  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_w_BL  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_BL  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_c_BL  = CONFIG_DEBUG_LIB(1);


const char log_tag_const_v_TWS_LE  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_i_TWS_LE  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_d_TWS_LE  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_TWS_LE  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_TWS_LE  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_c_TWS_LE  = CONFIG_DEBUG_LIB(1);


const char log_tag_const_v_TWS_LMP  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_i_TWS_LMP  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_TWS_LMP  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_TWS_LMP  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_TWS_LMP  = CONFIG_DEBUG_LIB(0);

const char log_tag_const_v_TWS  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_TWS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_TWS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_TWS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_TWS  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_BIS  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_i_BIS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_BIS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_BIS  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_e_BIS  = CONFIG_DEBUG_LIB(1);

const char log_tag_const_v_TWS_ESCO  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_i_TWS_ESCO  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_d_TWS_ESCO  = CONFIG_DEBUG_LIB(1);
const char log_tag_const_w_TWS_ESCO  = CONFIG_DEBUG_LIB(0);
const char log_tag_const_e_TWS_ESCO  = CONFIG_DEBUG_LIB(1);
