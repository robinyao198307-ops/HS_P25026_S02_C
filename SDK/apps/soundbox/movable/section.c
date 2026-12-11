#ifdef SUPPORT_MS_EXTENSIONS
#pragma bss_seg(".section.data.bss")
#pragma data_seg(".section.data")
#pragma const_seg(".section.text.const")
#pragma code_seg(".section.text")
#endif
#include "app_config.h"
#include "audio_config_def.h"

1:
#if TCFG_CODE_RUN_RAM_FM_CODE
.fm.text.cache.L2
.channel_adapter.text.cache.L2.run
.stream.text.cache.L2
.pcm_dec.text.cache.L2.run
/* .dac.text.cache.L2 */
.audio_cfifo.text.cache.L2.run
.circular_buf.text
.timer.text.cache.L2
.os_code.text.cache.L2
#endif

2:
#if TCFG_CODE_RUN_RAM_FM_CODE
.dac_node.text.cache.L2.run
.audio_dac.text.cache.L2.dac
.mixer.text.cache.L2
.mixer.text.cache.L2.run
.eq_ram_code.text.cache.L1
.audio_src.text.cache.L2.run
.hw_eq_ram_code.text.cache.L1
.audio_wdrc.text.cache.L2.run
.digital_vol.text.cache.L2.run
.audio_echo.text.cache.L2.run
.VocalRemove.text.cache.L2.code
.audio_src_coef.text.const
.audio_src_coef.text
.systimer.text.cache.L2
.key_driver.text.cache.L2
.usrtimer.text.cache.L2
.pdown.text.cache.L2
.sdx_driver.text.cache.L2
.sdx_dev.text.cache.L2
.usb.text.cache.L2
.gpadc_utils.text.cache.L2
.adkey.text.cache.L2
.gptimer.text.cache.L2
.gain.text
.crossover.text
.drc.text.cache.L2.code
.soc_sync.text.cache.L2.run
#endif

3:
#if TCFG_CODE_RUN_RAM_BT_CODE
.classic.text.cache.L2.irq
#endif

// *INDENT-OFF*
4:
#if TCFG_CODE_RUN_RAM_AAC_CODE
.bt_aac_dec_code
.bt_aac_dec_sparse_code
. = ALIGN(4)
.bt_aac_dec_data
#endif

5:
#if TCFG_CODE_RUN_RAM_AEC_CODE
.cvp.text.cache.L2.cpp
.aec_code
.res_code
.ns_code
.fft_code
.nlp_code
.der_code
.qmf_code
.dms_code
.agc_code
.opcore_maskrom
#endif


6:
#ifdef TCFG_PLATE_REVERB_ADVANCE_NODE_ENABLE
.plateReverb_adv.text.cache.L2.run            //0x114c
#endif
#ifdef TCFG_PLATE_REVERB_NODE_ENABLE
.reverb_cal.text.cache.L2.run                 //0x70c
#endif
#ifdef TCFG_NOTCH_HOWLING_NODE_ENABLE
.notchhowling.text.cache.L2.code             //0x428
#endif
#ifdef TCFG_FREQUENCY_SHIFT_HOWLING_NODE_ENABLE
.FrequencyShift.text.cache.L2.run           //13e
#endif

#if TCFG_JLSTREAM_TURBO_ENABLE
#define INCLUDE_FROM_SECTION_C
#include "media/framework/movable_node_section.c"
#endif



 // *INDENT-ON*
