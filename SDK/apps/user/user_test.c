#include "user_Public.h"

#define VERSION1	MAINVERSION1
#define VERSION2	MAINVERSION2
#define VERSION3	USERVERSION1
#define VERSION4	USERVERSION2




u16 enterntestmodecnt1 = 0;
u16 enterntestmodecnt2 = 0;



//测试模式提示音
const char *usertone_table[] = {
    [TEST_KEY_0] 			= "tone_zh/key_00.*",
    [TEST_KEY_1] 			= "tone_zh/key_01.*",
    [TEST_KEY_2] 			= "tone_zh/key_02.*",
    [TEST_KEY_3] 			= "tone_zh/key_03.*",
    [TEST_KEY_4] 			= "tone_zh/key_04.*",
    [TEST_LOWPOWER] 		= "tone_zh/tlow.*",
    [TEST_MODE] 			= "tone_zh/tset_mode.*",
    [TEST_NUM_0] 			= "tone_zh/n00.*",
    [TEST_NUM_1] 			= "tone_zh/n01.*",
    [TEST_NUM_2] 			= "tone_zh/n02.*",
    [TEST_NUM_3] 			= "tone_zh/n03.*",
    [TEST_NUM_4] 			= "tone_zh/no4.*",
    [TEST_NUM_5] 			= "tone_zh/n05.*",
    [TEST_NUM_6] 			= "tone_zh/n06.*",
    [TEST_NUM_7]			= "tone_zh/n07.*",
    [TEST_NUM_8] 			= "tone_zh/n08.*",
    [TEST_NUM_9] 			= "tone_zh/n09.*",
    [TEST_PENFALL] 			= "tone_zh/penoff.*",
    [TEST_PENOK] 			= "tone_zh/penok.*",
    [TEST_POWEROFF] 		= "tone_zh/tpoweroff.*",
    [TEST_RECORD] 			= "tone_zh/trecord.*",
    [TEST_SDTESTFALL] 		= "tone_zh/sdoff.*",
    [TEST_SDTESTOK] 		= "tone_zh/sdok.*",
    [TEST_V] 				= "tone_zh/tv.*",
    [TEST_VERSION] 			= "tone_zh/tver.*",
};












/*****************************************************************************
 函 数 名  : UserTest_PlayKey
 功能描述  : 播放按键提示音
 输入参数  : void
 输出参数  : 无
 返 回 值  : void
 调用函数  :
 被调函数  :

 修改历史      :
  1.日    期   : 2024年9月25日
    作    者   : HYH
    修改内容   : 新生成函数

*****************************************************************************/
void UserTestMode_PlayNum(u8 num,tone_player_cb_t callback,void *evt_priv)
{
	if(num > 9)
	{
		return;
	}
	play_tone_file_callback(usertone_table[TEST_NUM_0 + num], evt_priv, callback);
}




void UserTestMode_CKTF(void)
{
	int ret = 0;
	if (dev_manager_get_total(1)) {
		  ret = true;
	  }
	if(ret)
	{
		play_tone_file_callback(usertone_table[TEST_SDTESTOK],NULL, NULL);
	}
	else
	{
		play_tone_file_callback(usertone_table[TEST_SDTESTFALL],NULL, NULL);
	}
}




/*****************************************************************************
 函 数 名  : UserTest_PlayKey
 功能描述  : 播放按键提示音
 输入参数  : void
 输出参数  : 无
 返 回 值  : void
 调用函数  :
 被调函数  :

 修改历史      :
  1.日    期   : 2024年9月25日
    作    者   : HYH
    修改内容   : 新生成函数

*****************************************************************************/
int UserTest_PlayKey(u8 num,void *priv, tone_player_cb_t callback)
{
	if(num > 4)
	{
		return 0;
	}
	return play_tone_file_callback(usertone_table[TEST_KEY_0 + num], priv, callback );
}


int play_files_callback(void *priv, enum stream_event event)
{
    if (event == STREAM_EVENT_STOP) {
        // 提示音播放结束，do something
    }
    return 0;
}



int UserTest_PlayVersion(void)
{
   const char *file_list[] = {
		usertone_table[TEST_VERSION],
		usertone_table[TEST_NUM_0 + VERSIONNUM1],
		usertone_table[TEST_NUM_0 + VERSIONNUM2],
		usertone_table[TEST_V],
		usertone_table[TEST_NUM_0 + VERSION1],
		usertone_table[TEST_NUM_0 + VERSION2],
		usertone_table[TEST_NUM_0 + VERSION3],
		usertone_table[TEST_NUM_0 + VERSION4]
	};
	return play_tone_files_callback(file_list, 8, NULL, play_files_callback);
}







//void main()
//{
//    play_tone_files(file_list, 4, NULL, play_files_callback);
//}




/*****************************************************************************
 函 数 名  : UserTest_LEDOnTest
 功能描述  : 产测模式主要用来测试硬件上是否有问题,所-
                 以此函数用于将LED全亮1S后恢复正常功能
 输入参数  : void
 输出参数  : 无
 返 回 值  : void
 调用函数  :
 被调函数  :

 修改历史      :
  1.日    期   : 2024年9月30日
    作    者   : HYH
    修改内容   : 新生成函数

*****************************************************************************/
void UserTest_LEDOnTest(void)
{
//	UserSingLed_Enable(1);
//	user_set_io_op_l(BT_LEDBLUEPORT);
//	user_set_io_op_l(BT_LEDWITHEPORT);
//	user_set_io_op_l(BT_LEDWCFODPORT);
//	UserPwmLed_Switch();
//	sys_timeout_add(0, UserSingLed_Enable, 5000);

}

void UserTest_LEDOOffTest(void)
{
//	user_set_io_op_h(BT_LEDBLUEPORT);
//	user_set_io_op_h(BT_LEDWITHEPORT);
//	user_set_io_op_h(BT_LEDWCFODPORT);
}
