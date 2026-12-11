#ifndef __POWER_TRIM_H__
#define __POWER_TRIM_H__

struct trim_param {
    u8 force_trim;
    u8 iovdd_tieup_vbat;
    u8 iovdd_level;
};


void pmu_trim(struct trim_param *param);




#endif
