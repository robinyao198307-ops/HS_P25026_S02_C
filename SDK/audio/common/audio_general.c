#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".audio_general.data.bss")
#pragma data_seg(".audio_general.data")
#pragma const_seg(".audio_general.text.const")
#pragma code_seg(".audio_general.text")
#endif

#include "system/init.h"
#include "media/audio_general.h"
#include "app_config.h"
#include "media/audio_def.h"
#include "jlstream.h"
#include "effects/voiceChanger_api.h"

/*音频配置在线调试配置*/
const int config_audio_cfg_debug_online = TCFG_CFG_TOOL_ENABLE;

#if TCFG_USER_TWS_ENABLE
const int config_media_tws_en = 1;
#else
const int config_media_tws_en = 0;
#endif


#ifdef TCFG_AUDIO_EFX_4E5B_RUN_MODE
const int limiter_run_mode = TCFG_AUDIO_EFX_4E5B_RUN_MODE | EFx_PRECISION_PRO;
#else
const int limiter_run_mode = 0xFFFF;
#endif



/*控制 eq_design.c中的butterworth 函数 设计的系数是定点还是浮点 */
#if defined(EQ_CORE_V1)
const int butterworth_iir_filter_coeff_type_select = 0;//虚拟低音根据此变量使用相应的滤波器设计函数 0:float  1:int
#else
const int butterworth_iir_filter_coeff_type_select = 1;//虚拟低音根据此变量使用相应的滤波器设计函数 0:float  1:int
#endif

#ifdef TCFG_AUDIO_EFX_6195_RUN_MODE
const  int frequency_shift_run_mode      = TCFG_AUDIO_EFX_6195_RUN_MODE;
#else
const  int frequency_shift_run_mode      = EFx_BW_16t16 /* | EFx_BW_32t32 */;//只有 16进16出， 或者 32进32出
#endif



#ifdef TCFG_AUDIO_EFX_A48F_RUN_MODE
const  int plate_reverb_lite_run_mode    = TCFG_AUDIO_EFX_A48F_RUN_MODE;
#else
const  int plate_reverb_lite_run_mode    = EFx_BW_16t16 /* | EFx_BW_32t32 */;//只有 16进16出， 或者 32进32出
#endif

#ifdef TCFG_AUDIO_EFX_98A4_RUN_MODE
const  int echo_run_mode                 = TCFG_AUDIO_EFX_98A4_RUN_MODE;
#else
const  int echo_run_mode                 = EFx_BW_16t16 /* | EFx_BW_32t32 */;//只有 16进16出， 或者 32进32出
#endif

#ifdef TCFG_AUDIO_EFX_7293_RUN_MODE
const  int voicechanger_run_mode         = TCFG_AUDIO_EFX_7293_RUN_MODE;
#else
const  int voicechanger_run_mode         = EFx_BW_16t16 /* | EFx_BW_32t32 */;//变声位宽控制
#endif

#ifdef TCFG_AUDIO_EFX_C07A_RUN_MODE
const  int autotune_run_mode             = TCFG_AUDIO_EFX_C07A_RUN_MODE;
#else
const  int autotune_run_mode             = EFx_BW_16t16 /* | EFx_BW_32t32 */;//autoTune位宽控制
#endif

#ifdef TCFG_AUDIO_EFX_24AB_RUN_MODE
const  int reverb_run_mode               = TCFG_AUDIO_EFX_24AB_RUN_MODE;
#else
const  int reverb_run_mode               = EFx_BW_16t16 /* | EFx_BW_32t32 */;//lib_Reverb.a
#endif

#ifdef TCFG_AUDIO_EFX_5101_RUN_MODE
const  int plate_reverb_run_mode         = TCFG_AUDIO_EFX_5101_RUN_MODE;
#else
const  int plate_reverb_run_mode         = EFx_BW_16t16 /* | EFx_BW_32t32 */;//lib_reverb_cal.a
#endif
#ifdef TCFG_AUDIO_EFX_0753_RUN_MODE
const  int plate_reverb_adv_run_mode     = TCFG_AUDIO_EFX_0753_RUN_MODE;
#else
const  int plate_reverb_adv_run_mode     = EFx_BW_16t16 /* | EFx_BW_32t32 */;//lib_plateReverb_adv.a
#endif

#ifdef TCFG_AUDIO_EFX_E955_RUN_MODE
const  int noisegate_pro_run_mode        = TCFG_AUDIO_EFX_E955_RUN_MODE;
#else
const  int noisegate_pro_run_mode        = EFx_BW_16t16 /* | EFx_BW_32t32 */;
#endif

#ifdef TCFG_AUDIO_EFX_B7C4_RUN_MODE
const  int noisegate_run_mode            = TCFG_AUDIO_EFX_B7C4_RUN_MODE;
#else
const  int noisegate_run_mode            = EFx_BW_16t16 /* | EFx_BW_32t32 */;
#endif

#ifdef TCFG_AUDIO_EFX_B0D5_RUN_MODE
const  int virtual_bass_run_mode         = TCFG_AUDIO_EFX_B0D5_RUN_MODE;
#else
const  int virtual_bass_run_mode         = EFx_BW_16t16 | EFx_BW_16t32/* | EFx_BW_32t32 */;
#endif

#ifdef TCFG_AUDIO_EFX_55C9_RUN_MODE
const  int virtual_bass_classic_run_mode = TCFG_AUDIO_EFX_55C9_RUN_MODE;
#else
const  int virtual_bass_classic_run_mode = EFx_BW_16t16 /* | EFx_BW_32t32 */;
#endif

#ifdef TCFG_AUDIO_EFX_4250_RUN_MODE
const  int drc_advance_run_mode          = TCFG_AUDIO_EFX_4250_RUN_MODE | EFx_PRECISION_NOR;
#else
const  int drc_advance_run_mode          = EFx_BW_16t16 | EFx_BW_32t16 | EFx_PRECISION_NOR/* | EFx_BW_32t32 */;
#endif

#ifdef TCFG_AUDIO_EFX_9A58_RUN_MODE
const  int drc_detect_run_mode           = TCFG_AUDIO_EFX_9A58_RUN_MODE | EFx_PRECISION_NOR;
#else
const  int drc_detect_run_mode           = EFx_BW_16t16 | EFx_BW_32t16 | EFx_PRECISION_NOR/* | EFx_BW_32t32 */;
#endif

#ifdef TCFG_AUDIO_EFX_DEFE_RUN_MODE
const  int drc_run_mode                  = TCFG_AUDIO_EFX_DEFE_RUN_MODE | EFx_PRECISION_NOR;
#else
const  int drc_run_mode                  = EFx_BW_16t16 | EFx_BW_32t16 | EFx_PRECISION_NOR/* | EFx_BW_32t32 */;
#endif

/*变声模式使能*/
const int voicechanger_effect_v_config = (0
        | BIT(EFFECT_VOICECHANGE_PITCHSHIFT)
        /* | BIT(EFFECT_VOICECHANGE_CARTOON) */
        /* | BIT(EFFECT_VOICECHANGE_SPECTRUM) */
        /* | BIT(EFFECT_VOICECHANGE_ROBORT) */
        /* | BIT(EFFECT_VOICECHANGE_MELODY) */
        /* | BIT(EFFECT_VOICECHANGE_WHISPER) */
        /* | BIT(EFFECT_VOICECHANGE_F0_DOMAIN) */
        /* | BIT(EFFECT_VOICECHANGE_F0_TD) */
        /* | BIT(EFFECT_VOICECHANGE_FEEDBACK) */
                                         );

/*mb limiter 3带使能(1.2k) */
const int mb_limiter_3band_run_en       = 0;



/*
 *******************************************************************
 *						Audio Mic Capless Config
 *******************************************************************
 */
/*
 *          用于debug需要配置多长的mic_capless_delay
 * 部分mic 需要更多延时才能达到稳定的电压值
 * debug步骤：
 * 1、打开 const_mic_capless_open_delay_debug，可打印打开adc后，mic_bias需要多长时间才能达到/接近稳定的电压值
 * 2、将该延时配置到 open_delay_ms 中
 * 3、关闭 const_mic_capless_open_delay_debug

 * 4、打开 const_mic_capless_trim_delay_debug，可打印第一次trim后，mic_bias需要多长时间才能达到/接近稳定的电压值
 * 5、将该延时配置到 trim_delay_ms 中
 * 6、关闭 const_mic_capless_trim_delay_debug
 */
const u8 const_mic_capless_open_delay_debug = 0;
const u8 const_mic_capless_trim_delay_debug = 0;


__attribute__((weak))
int get_system_stream_bit_width(void *par)
{
    return 0;
}
__attribute__((weak))
int get_media_stream_bit_width(void *par)
{
    return 0;
}
__attribute__((weak))
int get_esco_stream_bit_width(void *par)
{
    return 0;
}
__attribute__((weak))
int get_mic_eff_stream_bit_width(void *par)
{
    return 0;
}

static struct audio_general_params audio_general_param = {0};

struct audio_general_params *audio_general_get_param(void)
{
    return &audio_general_param;
}
/*
 *输出设备硬件位宽
 * */
int audio_general_out_dev_bit_width()
{
    if (audio_general_param.system_bit_width || audio_general_param.media_bit_width ||
        audio_general_param.esco_bit_width || audio_general_param.mic_bit_width) {
        return DATA_BIT_WIDE_24BIT;
    }
    return DATA_BIT_WIDE_16BIT;
}
/*
 *输入设备硬件位宽
 * */
int audio_general_in_dev_bit_width()
{
    if (audio_general_param.media_bit_width || audio_general_param.mic_bit_width) {
        return DATA_BIT_WIDE_24BIT;
    }
    return DATA_BIT_WIDE_16BIT;
}

int audio_general_init()
{
    struct stream_bit_width stream_par = {0};
    if (get_system_stream_bit_width(&stream_par)) {
        audio_general_param.system_bit_width = stream_par.bit_width;
    }

    if (get_media_stream_bit_width(&stream_par)) {
        audio_general_param.media_bit_width = stream_par.bit_width;
    }

    if (get_esco_stream_bit_width(&stream_par)) {
        audio_general_param.esco_bit_width = stream_par.bit_width;
    }

    if (get_mic_eff_stream_bit_width(&stream_par)) {
        audio_general_param.mic_bit_width = stream_par.bit_width;
    }

#if defined(TCFG_AUDIO_GLOBAL_SAMPLE_RATE) &&TCFG_AUDIO_GLOBAL_SAMPLE_RATE
    audio_general_param.sample_rate = TCFG_AUDIO_GLOBAL_SAMPLE_RATE;
#endif
    return 0;
}
