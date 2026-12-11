#ifndef _SPDIF_APP_H_
#define _SPDIF_APP_H_

#include "system/event.h"

struct app_mode *app_enter_spdif_mode(int arg);
int spdif_app_msg_handler(int *msg);
u8 get_spdif_mute_state(void);

#if (LEA_BIG_CTRLER_TX_EN || LEA_BIG_CTRLER_RX_EN || LEA_CIG_CENTRAL_EN || LEA_CIG_PERIPHERAL_EN)
struct le_audio_stream_params *spdif_get_le_audio_params(void);
void *spdif_get_le_audio_hdl(void);
#endif
#endif


