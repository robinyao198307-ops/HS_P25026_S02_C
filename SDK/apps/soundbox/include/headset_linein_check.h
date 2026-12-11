#ifndef APP_MODE_HEADSET_LINEIN_CHECK_H
#define APP_MODE_HEADSET_LINEIN_CHECK_H

#if ((TCFG_PRODUCT_HEADSET_EN) && (TCFG_LINEIN_MULTIPLEX_WITH_SD) && (TCFG_APP_LINEIN_EN))


struct app_mode *app_enter_headset_linein_check_mode(int arg);

#endif
#endif
