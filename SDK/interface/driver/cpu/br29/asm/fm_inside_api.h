#ifndef __FM_INSIDE_API_H_
#define __FM_INSIDE_API_H_
#include "typedef.h"

enum {
    SET_FM_INSIDE_SCAN_ARG1,
    SET_FM_INSIDE_SCAN_ARG2,
    SET_FM_INSIDE_PRINTF,
    SET_FM_INSIDE_SYS_CLK,
};
void fm_inside_io_ctrl(int ctrl, ...);
void fm_inside_default_config(void);
void fm_inside_on(void);
void fm_inside_off(void);
u8   fm_inside_freq_set(u32 freq);
void fm_inside_int_set(u8 mute);
u16  fm_inside_id_read(void);
void fm_inside_mem_init(void);
void fm_inside_start(void);
void fm_inside_pause(void);
float fm_inside_cnr_read(void);
float fm_inside_rssi_read(void);
u32 fm_inside_agc_trim(u8 gain_sel);
void fm_inside_agc_en_set(u8 enable);
u32 fm_inside_agc_en_get();
void fm_inside_mute_set(u8 mute);
void fm_memory_init();
u8 fm_inside_set_scan_status(u8 status);
//more inside fm api function, see file fm_inside_api.h

//Following function Call is valid Only after fm_inside_on();
void fm_inside_set_stereo(u8 set);  //set[0,127], 0 mono, 127 stereo.
#endif

