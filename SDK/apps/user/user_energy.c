#include "user_Public.h"

#include "effects/effects_adj.h"
#include "media/audio_energy_detect.h"
#include "node_uuid.h"


int userenergy_Get(void)
{
    struct audio_get_energy energy = {0};
    memcpy(energy.name, "EnergyDeteA2481", strlen("EnergyDeteA2481"));//节点名称（节点内的第一参数，用户自定义,长度小于等于15byte）
    energy.tar_ch = BIT(0);//通道0
    int ret = jlstream_get_node_param(NODE_UUID_ENERGY_DETECT, energy.name, &energy, sizeof(energy));
//    printf("~~~~~~%s~~~line %d~ret = %d~~\n",__func__,__LINE__,ret);
    if (ret == sizeof(energy)) {
//        printf("!!!!!!!energy %d!!!!!!!!!!!!!\n", energy.energy);
        return energy.energy;
    }
    return 0;
}



