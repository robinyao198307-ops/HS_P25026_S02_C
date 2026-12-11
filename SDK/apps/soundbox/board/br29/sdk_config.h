#ifndef SDK_CONFIG_H
#define SDK_CONFIG_H


// 表单配置宏定义
// group enable 
#define TCFG_DEBUG_UART_ENABLE                    0                // 调试串口
#define TCFG_PWMLED_ENABLE                        0                // LED配置
#define TCFG_CFG_TOOL_ENABLE                      0                // FW编辑、在线调音
#define TCFG_SD0_ENABLE                           0                // SD配置
#define TCFG_HW_SPI1_ENABLE                       0                // 硬件SPI1
#define TCFG_HW_SPI2_ENABLE                       0                // 硬件SPI2
#define TCFG_FM_INSIDE_ENABLE                     0                // 内置FM配置
#define TCFG_FM_OUTSIDE_ENABLE                    0                // 外置FM配置
#define TCFG_AUDIO_AUX_ANALOG_PATH_ENABLE         0                // 模拟AUX配置
#define TCFG_IO_CFG_AT_POWER_ON                   1                // 开机时IO配置
#define TCFG_IO_CFG_AT_POWER_OFF                  1                // 关机时IO配置
#define TCFG_PA_CONTROL_EN                        0                // 功放控制
#define TCFG_LONG_PRESS_RESET_ENABLE              0                // 非按键长按复位配置
#define TCFG_IOKEY_ENABLE                         1                // IO按键配置
#define TCFG_ADKEY_ENABLE                         0                // AD按键配置
#define TCFG_IRKEY_ENABLE                         0                // IR按键配置
#define TCFG_SYS_LVD_EN                           1                // 电池电量检测
#define TCFG_CHARGE_ENABLE                        0                // 充电配置
#define TCFG_BATTERY_CURVE_ENABLE                 1                // 电池曲线配置
#define TCFG_UI_ENABLE                            0                // UI配置
#define TCFG_BT_NAME_SEL_BY_AD_ENABLE             0                // 蓝牙名(AD采样)
#define TCFG_USER_TWS_ENABLE                      0                // TWS
#define TCFG_BT_SNIFF_ENABLE                      0                // sniff
#define TCFG_USER_BLE_ENABLE                      0                // BLE
#define TCFG_BT_AI_ENABLE                         0                // AI配置
#define TCFG_UPDATE_ENABLE                        1                // 升级选择

// ------------流程图宏定义------------
#define TCFG_AUDIO_BIT_WIDTH                      0                // 位宽
#define TCFG_TONE_NODE_ENABLE                     
#define TCFG_KEY_TONE_NODE_ENABLE                 
#define TCFG_RING_TONE_NODE_ENABLE                
#define TCFG_DAC_NODE_ENABLE                      
#define TCFG_MIXER_NODE_ENABLE                    
#define TCFG_VOCAL_REMOVER_NODE_ENABLE            
#define TCFG_LIMITER_NODE_ENABLE                  
#define TCFG_EQ_ENABLE                            
#define TCFG_ENERGY_DETECT_NODE_ENABLE            
#define TCFG_VBASS_NODE_ENABLE                    
#define TCFG_PLC_NODE_ENABLE                      
#define EQ_SECTION_MAX                            0xc              // EQ_SECTION_MAX
#define TCFG_STREAM_BIN_ENC_ENABLE                0                // stream.bin加密使能
// ------------流程图宏定义------------

// ------------表单节点全局配置宏------------
#define MULTI_BAND_PHASE_COMPENSATION_EN          1                // MDRC 相位补偿
// ------------表单节点全局配置宏------------

// ------------流程图EQ节点类型宏定义------------
#define EQ_CFG_TYPE_HIGH_PASS                     0                // High Pass
#define EQ_CFG_TYPE_LOW_PASS                      0                // Low Pass
#define EQ_CFG_TYPE_PEAKING                       1                // Peaking
#define EQ_CFG_TYPE_HIGH_SHELF                    0                // High Shelf
#define EQ_CFG_TYPE_LOW_SHELF                     0                // Low Shelf
#define EQ_CFG_TYPE_HIGH_SHELF_Q                  0                // High Shelf Q
#define EQ_CFG_TYPE_LOW_SHELF_Q                   0                // Low Shelf Q
#define EQ_CFG_TYPE_HP                            0                // Hp
#define EQ_CFG_TYPE_LP                            0                // Lp
// ------------流程图EQ节点类型宏定义------------
// 板级配置.json
#define CONFIG_SPI_DATA_WIDTH                     2                // flash通信
#define CONFIG_SPI_MODE                           0                // flash模式
#define CONFIG_FLASH_SIZE                         1048576          // flash容量
#define TCFG_VM_SIZE                              32               // VM大小（K）
#define FUSB_MODE                                 1                // USB工作模式
#define TCFG_USB_HOST_ENABLE                      0                // USB主机总开关
#define USB_H_MALLOC_ENABLE                       0                // 主机使用malloc
#define TCFG_USB_HOST_MOUNT_RESET                 40               // usb reset时间
#define TCFG_USB_HOST_MOUNT_TIMEOUT               50               // 握手超时时间
#define TCFG_USB_HOST_MOUNT_RETRY                 3                // 枚举失败重试次数
#define TCFG_UDISK_ENABLE                         0                // U盘使能
#define USB_MALLOC_ENABLE                         0                // 从机使用malloc
#define TCFG_USB_SLAVE_MSD_ENABLE                 0                // 读卡器使能
#define TCFG_USB_SLAVE_HID_ENABLE                 0                // HID使能
#define MSD_BLOCK_NUM                             1                // MSD缓存块数
#define USB_MSD_BULK_DEV_USB_ASYNC                1                // MSD读写方式
#define USB_AUDIO_VERSION                         USB_AUDIO_VERSION_1_0 // UAC协议版本
#define TCFG_USB_SLAVE_AUDIO_SPK_ENABLE           0                // USB扬声器使能
#define SPK_AUDIO_RATE_NUM                        1                // SPK采样率列表
#define SPK_AUDIO_RES                             16               // SPK位宽1
#define SPK_AUDIO_RES_2                           0                // SPK位宽2
#define TCFG_USB_SLAVE_AUDIO_MIC_ENABLE           0                // USB麦克风使能
#define MIC_AUDIO_RATE_NUM                        1                // MIC采样率列表
#define MIC_AUDIO_RES                             16               // MIC位宽1
#define MIC_AUDIO_RES_2                           0                // MIC位宽2
#define TCFG_SW_I2C0_CLK_PORT                     NO_CONFIG_PORT   // 软件iic CLK脚
#define TCFG_SW_I2C0_DAT_PORT                     NO_CONFIG_PORT   // 软件iic DATA脚
#define TCFG_SW_I2C0_DELAY_CNT                    50               // iic 延时
#define TCFG_HW_I2C0_CLK_PORT                     NO_CONFIG_PORT   // 硬件iic CLK脚
#define TCFG_HW_I2C0_DAT_PORT                     NO_CONFIG_PORT   // 硬件iic DATA脚
#define TCFG_HW_I2C0_CLK                          100000           // 硬件iic波特率
// 功能配置.json
#define TCFG_PRODUCT_HEADSET_EN                   0                // 头戴耳机
#define TCFG_APP_BT_EN                            1                // 蓝牙模式
#define TCFG_APP_MUSIC_EN                         0                // 音乐模式
#define TCFG_APP_LINEIN_EN                        0                // LINEIN模式
#define TCFG_APP_FM_EN                            0                // FM模式
#define TCFG_APP_PC_EN                            0                // PC模式
#define TCFG_APP_IIS_EN                           0                // IIS模式
#define TCFG_APP_RTC_EN                           0                // RTC模式
#define TCFG_APP_RECORD_EN                        0                // 录音模式
#define TCFG_DEV_MANAGER_ALONE_DEVICE_LIMIT       0                // 使能开关
#define TCFG_MIC_EFFECT_ENABLE                    0                // 混响使能
#define TCFG_DEC_ID3_V2_ENABLE                    0                // ID3_V2
#define TCFG_DEC_ID3_V1_ENABLE                    0                // ID3_V1
#define FILE_DEC_REPEAT_EN                        0                // 无缝循环播放
#define FILE_DEC_DEST_PLAY                        0                // 指定时间播放
#define FILE_DEC_AB_REPEAT_EN                     0                // AB点复读
#define TCFG_DEC_DECRYPT_ENABLE                   0                // 加密文件播
#define TCFG_DEC_DECRYPT_KEY                      0x12345678       // 加密KEY
#define MUSIC_PLAYER_CYCLE_ALL_DEV_EN             0                // 循环播放模式是否循环所有设备
#define MUSIC_PLAYER_PLAY_FOLDER_PREV_FIRST_FILE_EN 0                // 切换文件夹播放时从第一首歌开始
#define TWFG_APP_POWERON_IGNORE_DEV               4000             // 设备忽略时间（单位：ms）
#define TCFG_RECORD_AUDIO_REPLAY_EN               0                // 录音回播使能
#define TCFG_FIX_CLOCK_FREQ                       192000000        // 固定时钟频率
// 按键配置.json
// 电源配置.json
#define TCFG_CLOCK_OSC_HZ                         24000000         // 晶振频率
#define TCFG_LOWPOWER_POWER_SEL                   PWR_LDO15        // 电源模式
#define TCFG_LOWPOWER_OSC_TYPE                    OSC_TYPE_LRC     // 低功耗时钟源
#define TCFG_CLOCK_MODE                           CLOCK_MODE_ADAPTIVE // 时钟模式
#define TCFG_LOWPOWER_VDDIOM_LEVEL                VDDIOM_VOL_33V   // IOVDD
#define TCFG_LOWPOWER_VDDIOW_LEVEL                VDDIOW_VOL_26V   // 弱IOVDD
#define CONFIG_LVD_LEVEL                          2.5v             // LVD档位
#define TCFG_SOFTOFF_VDDIO_STATE                  1                // 软关机IOVDD状态
#define TCFG_LOWPOWER_LOWPOWER_SEL                0                // 低功耗模式
#define TCFG_AUTO_POWERON_ENABLE                  1                // 上电自动开机
#define TCFG_SHORT_PRESS_RESET_EN                 0                // 短按复位
#define TCFG_POWER_OFF_VOLTAGE                    3450             // 关机电压(mV)
#define TCFG_POWER_WARN_VOLTAGE                   3550             // 低电电压(mV)
// UI配置.json
// 蓝牙配置.json
#define TCFG_BT_PAGE_TIMEOUT                      4                // 单次回连时间(s)
#define TCFG_BT_POWERON_PAGE_TIME                 1000             // 开机回连超时(s)
#define TCFG_BT_TIMEOUT_PAGE_TIME                 1000             // 超距断开回连超时(s)
#define TCFG_DUAL_CONN_INQUIRY_SCAN_TIME          120              // 开机可被发现时间 (s)
#define TCFG_DUAL_CONN_PAGE_SCAN_TIME             0                // 等待第二台连接时间(s)
#define TCFG_AUTO_SHUT_DOWN_TIME                  1200             // 无连接关机时间(s)
#define TCFG_BT_VOL_SYNC_ENABLE                   1                // 音量同步
#define TCFG_BT_DISPLAY_BAT_ENABLE                1                // 电量显示
#define TCFG_BT_HFP_ONLY_DISPLAY_BAT_ENABLE       1                // 仅保留电量显示
#define TCFG_BT_DUAL_CONN_ENABLE                  0                // 一拖二
#define TCFG_BT_INBAND_RING                       0                // 手机铃声
#define TCFG_BT_PHONE_NUMBER_ENABLE               0                // 来电报号
#define TCFG_BT_MUSIC_INFO_ENABLE                 0                // 歌曲信息显示
#define TCFG_A2DP_PREEMPTED_ENABLE                0                // 音频抢播
#define TCFG_BT_SUPPORT_AAC                       0                // AAC
#define TCFG_BT_MSBC_EN                           1                // MSBC
#define TCFG_BT_SBC_BITPOOL                       53               // sbcBitPool
#define TCFG_AAC_BITRATE                          320000           // AAC码率
#define TCFG_BT_SUPPORT_HFP                       1                // HFP
#define TCFG_BT_SUPPORT_AVCTP                     1                // AVRCP
#define TCFG_BT_SUPPORT_A2DP                      1                // A2DP
#define TCFG_BT_SUPPORT_HID                       0                // HID
#define TCFG_BT_SUPPORT_SPP                       0                // SPP
#define TCFG_BT_SUPPORT_PNP                       0                // PNP
#define TCFG_BT_SUPPORT_PBAP                      0                // PBAP
#define TCFG_BT_SUPPORT_MAP                       0                // MAP
#define TCFG_BT_BACKGROUND_ENABLE                 0                // 蓝牙后台
#define TCFG_BT_BACKGROUND_GOBACK                 0                // 蓝牙后台连接断开返回
#define TCFG_BT_BACKGROUND_DETECT_TIME            1940             // 音乐检测时间
#define CONFIG_BT_MODE                            1                // 模式选择
#define TCFG_NORMAL_SET_DUT_MODE                  0                // NORMAL模式下使能DUT测试
// 升级配置.json
#define TCFG_TEST_BOX_ENABLE                      0                // 测试盒串口升级、测试盒串口升级
#define TCFG_UPDATE_UART_IO_EN                    0                // 普通io串口升级
#define TCFG_UPDATE_UART_ROLE                     0                // 串口升级主从机选择
#define CONFIG_UPDATE_JUMP_TO_MASK                0                // 升级维持io使能
#define CONFIG_SD_LATCH_IO                        PB02_PB08        // SD卡升级需要维持的IO
// 音频配置.json
#define TCFG_AUDIO_DAC_CONNECT_MODE               DAC_OUTPUT_MONO_L // 声道配置
#define TCFG_AUDIO_DAC_MODE                       DAC_MODE_SINGLE  // 输出模式
#define TCFG_DAC_PERFORMANCE_MODE                 DAC_MODE_HIGH_PERFORMANCE // 性能模式
#define TCFG_AUDIO_DAC_HP_PA_ISEL0                4                // PA_ISEL0
#define TCFG_AUDIO_DAC_HP_PA_ISEL1                4                // PA_ISEL1
#define TCFG_AUDIO_DAC_HP_PA_ISEL2                4                // PA_ISEL2
#define TCFG_AUDIO_DAC_LP_PA_ISEL0                2                // PA_ISEL0
#define TCFG_AUDIO_DAC_LP_PA_ISEL1                2                // PA_ISEL1
#define TCFG_AUDIO_DAC_LP_PA_ISEL2                3                // PA_ISEL2
#define TCFG_DAC_POWER_LEVEL                      0x3              // 音频供电档位
#define TCFG_AUDIO_VCM_CAP_EN                     0x1              // VCM电容
#define TCFG_AUDIO_DAC_BUFFER_TIME_MS             50               // DMA缓存大小
#define TCFG_AUDIO_L_CHANNEL_GAIN                 0x03             // L Channel
#define TCFG_AUDIO_R_CHANNEL_GAIN                 0x03             // R Channel
#define TCFG_AUDIO_CAPLESS_MIC_EN                 0                // 省电容MIC
#define TCFG_AUDIO_MIC_LDO_VSEL                   2                // MIC LDO 电压
#define TCFG_AUDIO_GLOBAL_SAMPLE_RATE             44100            // 全局采样率
#define TCFG_AEC_TOOL_ONLINE_ENABLE               0                // 手机APP在线调试
#define TCFG_AUDIO_CVP_SYNC                       0                // 通话上行同步
#define TCFG_AUDIO_DMS_DUT_ENABLE                 0                // 通话产测
#define TCFG_ESCO_DL_CVSD_SR_USE_16K              0                // 通话下行固定16K
#define TCFG_TWS_ESCO_MODE                        TWS_ESCO_MASTER_AND_SLAVE // 通话模式
#define TCFG_AUDIO_SMS_SEL                        SMS_DEFAULT      // 1mic算法选择
#define TCFG_MUSIC_PLC_TYPE                       1                // PLC 类型选择
#define TCFG_KWS_VOICE_RECOGNITION_ENABLE         0                // 关键词检测KWS
#define TCFG_KWS_MIC_CHA_SELECT                   AUDIO_ADC_MIC_0  // 麦克风选择
#define TCFG_DEC_WAV_ENABLE                       0                // WAV
#define TCFG_DEC_MP3_ENABLE                       1                // MP3
#define TCFG_DEC_FLAC_ENABLE                      0                // FLAC
#define TCFG_DEC_WMA_ENABLE                       0                // WMA
#define TCFG_DEC_APE_ENABLE                       0                // APE
#define TCFG_DEC_F2A_ENABLE                       0                // F2A
#define TCFG_DEC_WTG_ENABLE                       0                // WTG
#define TCFG_DEC_MTY_ENABLE                       0                // MTY
#define TCFG_DEC_WTS_ENABLE                       0                // WTS
#define TCFG_DEC_JLA_ENABLE                       0                // JLA
#define TCFG_ENC_MSBC_ENABLE                      0                // MSBC
#define TCFG_ENC_CVSD_ENABLE                      0                // CVSD
#define TCFG_ENC_JLA_ENABLE                       0                // JLA
#define TCFG_ENC_SBC_ENABLE                       0                // SBC
#define TCFG_ENC_MP3_ENABLE                       0                // MP3
#define TCFG_ENC_MP3_TYPE                         0                // MP3格式选择
#define TCFG_ENC_ADPCM_ENABLE                     0                // ADPCM
#define TCFG_ENC_ADPCM_TYPE                       0                // ADPCM格式选择
// string2uuid的宏
// 提示音宏定义
#define TCFG_TONE_EN_ENABLE                       0               
#define TCFG_TONE_ZH_ENABLE                       1               
#define TCFG_DEC_SIN_ENABLE                       1               
#endif