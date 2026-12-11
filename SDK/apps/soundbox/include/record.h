#ifndef _RECORD_H_
#define _RECORD_H_

#include "system/event.h"

//录音去头时间,单位ms
#define CUT_HEAD_TIME   (0)
//录音去尾时间,单位ms
#define CUT_TAIL_TIME   (0)
//wav 头的大小
#define WAV_HEAD_SIZE   (13 * 4)

struct app_mode *app_enter_record_mode(int arg);
int record_app_msg_handler(int *msg);
int record_device_msg_handler(int *msg);
u8 is_recorder_runing(void);
int app_recorder_get_enc_time(void);
int app_recorder_get_play_file_time(void);
void record_ui_del_mutex(void);		//仅供record_ui使用

#endif
