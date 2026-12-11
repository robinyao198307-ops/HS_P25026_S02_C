 #include "user_Public.h"
#define USERCHGFULLTIME 14400

bool mutestate = 0;

void UserCommVarInit(void)
{
//	app_var.auto_off_user_time =  TCFG_USER_AUTO_SHUT_DOWN_TIME;
}

void user_set_io_ip_h(u8 port)
{
//	gpio_set_direction(port, 1);
//	gpio_set_die(port, 1);
//	gpio_set_pull_down(port, 0);
//	gpio_set_pull_up(port, 1);
	gpio_set_mode(IO_PORT_SPILT(port), PORT_INPUT_PULLUP_10K);

}

void user_set_io_ip_l(u8 port)
{
//	gpio_set_direction(port, 1);
//	gpio_set_die(port, 1);
//	gpio_set_pull_down(port, 1);
//	gpio_set_pull_up(port, 0);
	gpio_set_mode(IO_PORT_SPILT(port), PORT_INPUT_PULLDOWN_10K);
}

void user_set_io_ip(u8 port)
{
//	gpio_set_direction(port, 1);
//	gpio_set_die(port, 1);
//	gpio_set_pull_down(port, 0);
//	gpio_set_pull_up(port, 0);
	gpio_set_mode(IO_PORT_SPILT(port), PORT_INPUT_FLOATING);

}

void user_set_io_ip_a(u8 port)
{
//	gpio_set_direction(port, 1);
//	gpio_set_die(port, 0);
//	gpio_set_pull_down(port, 0);
//	gpio_set_pull_up(port, 0);
//	gpio_set_mode(IO_PORT_SPILT(port), PORT_INPUT_FLOATING);
//	gpio_set_function(IO_PORT_SPILT(port), PORT_FUNC_SPI1_DA0);

}

void user_set_io_op_h(u8 port)
{
//	gpio_set_direction(port, 0);
//	gpio_set_die(port, 1);
//	gpio_set_pull_down(port, 0);
//	gpio_set_pull_up(port, 0);
//	gpio_write(port, 1);
	gpio_set_mode(IO_PORT_SPILT(port), PORT_OUTPUT_HIGH);

}

void user_set_io_op_l(u8 port)
{
//	gpio_set_direction(port, 0);
//	gpio_set_die(port, 1);
//	gpio_set_pull_down(port, 0);
//	gpio_set_pull_up(port, 0);
//	gpio_write(port, 0);
	gpio_set_mode(IO_PORT_SPILT(port), PORT_OUTPUT_LOW);
}

void user_enter_soft_poweroff(void)
{
    printf("%s", __func__);

    if (app_var.goto_poweroff_flag) {
        return;
    }
//	UserDsp_ClrTestMode();
    app_var.goto_poweroff_flag = 1;
    app_var.goto_poweroff_cnt = 0;

    app_task_switch_to(APP_POWEROFF_TASK,0);
}

void user_auto_shut_down_enable(void)
{
#if TCFG_USER_AUTO_SHUT_DOWN_TIME
	user_auto_shut_down_disable();
    //在时钟模式 关屏幕 夜灯不亮 且没有插USB 的情况下
//	printf("~~~~%s~#%d#~#%d#~#%d#~#%d#~#%d#~~~", __func__, app_check_curr_task(APP_USER_TASK), UserDsp_RetPwrLvl(), UserPwmLed_ReturnDuty(), UserAlarm_IsPlaying(), UserFunc_ReturnCHGState());
    if ((app_check_curr_task(APP_USER_TASK)) && (!UserDsp_RetPwrLvl()) && (!UserPwmLed_ReturnDuty()) && (!UserAlarm_IsPlaying()) && (!UserFunc_ReturnCHGState()))
    {
		printf("auto_shut_down_user_timer start \n");
		app_var.auto_shut_down_user_timer = sys_timeout_add(NULL, user_enter_soft_poweroff, (app_var.auto_off_user_time * 1000));
    }
#endif
}

void user_auto_shut_down_disable(void)
{
#if TCFG_USER_AUTO_SHUT_DOWN_TIME
    if (app_var.auto_shut_down_user_timer)
    {
        sys_timeout_del(app_var.auto_shut_down_user_timer);
        app_var.auto_shut_down_user_timer = 0;
    }
#endif
}


void UserComm_SavePwrLevelInfo(void)
{
//    u8 lv = UserDsp_RetPwrLvl();
//    syscfg_write(CFG_USER_SAVEPWRLEVEL, &lv, 1);
}

void UserComm_ReadPwrLevelInfo(void)
{
//    int ret = 0;
//    u8 va = 0;
//    ret = syscfg_read(CFG_USER_SAVEPWRLEVEL, &va, 1);
//    if (ret < 0)
//    {
//    	va = 2;
//    }
//    else
//    {
//    	if(va == 0)
//    	{
//    		va = 2;
//    	}
//    }
////	printf("~~~%s~~va= %d~ \r\n", __func__, va);
//	UserDsp_SetPwrLvl(va);
}


void UserComm_Save1224Info(void)
{
//	u8 va = 0;
//	if(CHK_TIME1224HFG)
//	{
//		va = 1;
//	}
////	printf("~~~%s~~va= %d~ \r\n", __func__, va);
//	syscfg_write(CFG_USER_SAVE1224H, &va, 1);

}

void UserComm_Read1224Info(void)
{
//    int ret = 0;
//	u8 va = 0;
//	ret = syscfg_read(CFG_USER_SAVE1224H, &va, 1);
//    if (ret < 0)
//    {
//    	va = 1;
//    }
////	printf("~~~%s~~va= %d~ \r\n", __func__, va);
//	if(va)
//	{
//		SET_TIME1224HFG;
//	}
//	else
//	{
//		CLR_TIME1224HFG;
//	}
}

u16 Amptimerid = 0;
extern void udelay(u32 us);

void UserComm_AmpOnTimerHandle(void *p)
{
	user_set_io_op_l(AmpPort);
	udelay(10);
	user_set_io_op_h(AmpPort);
	udelay(10);
	user_set_io_op_l(AmpPort);
	udelay(10);
	user_set_io_op_h(AmpPort);
}

static void UserComm_AmpOn(void)
{
	printf("~~~%s~~ \r\n", __func__);
	{
		user_set_io_op_h(AmpPort);
		if(Amptimerid)
		{
			sys_timeout_del(Amptimerid);
			Amptimerid = 0;
		}
		Amptimerid = sys_timeout_add(NULL, UserComm_AmpOnTimerHandle, 15);
	}
}

static void UserComm_AmpOff(void)
{
	printf("~~~%s~~ \r\n", __func__);
	if(Amptimerid)
	{
		sys_timeout_del(Amptimerid);
		Amptimerid = 0;
	}
	user_set_io_op_l(AmpPort);
}

static u16 dacpwroff_timer = 0;

static void UserComm_DacPowerOffTimerStop(void)
{
	if(dacpwroff_timer)
	{
    	sys_timeout_del(dacpwroff_timer);
		dacpwroff_timer = 0;
	}
}

static void UserComm_DacPowerOff(void *priv)
{
	UserComm_DacPowerOffTimerStop();
//	if(APP_USER_TASK == app_get_curr_task())
//	{
//    	dac_power_off();
//	}
}

static void UserComm_DacPowerOn(void *priv)
{
	UserComm_DacPowerOffTimerStop();
    UserComm_AmpOn();
}

//需要延迟一下开功放
void UserComm_AutoMute(u8 mute)
{
//	printf("~~~UserComm_AutoMute~~~mute=%d~~~~~~CHK_A2DPSTATEFG = %d~~~~~\n",mute,CHK_A2DPSTATEFG);
    if(mute)
    {//关
		UserComm_DacPowerOffTimerStop();
    	UserComm_AmpOff();
    	mutestate = 1;
    }
    else
    {//开
		UserComm_DacPowerOffTimerStop();
    	//需要延迟一下开功放
    	UserComm_AmpOn();
    	mutestate = 0;
//		dacpwroff_timer =  sys_timeout_add(NULL, UserComm_DacPowerOn, 10);
    }
//    if(CHK_A2DPSTATEFG)
//    {
//    	CLR_A2DPSTATEFG;
//	    if(mute)
//	    {
//			CLR_MUSICGOFG;
//			UserFunc_SetBTUseringTimeout();
//		}
//	    else
//	    {
//			SET_MUSICGOFG;
//			//UserAlarm_VoiceStopEx();
////			app_task_put_key_msg(COMM_VOICE_STOP, 0);
////			UserFunc_ClrBTUseringTimeout();
//		}
//    }
}

void UserComm_MusicPP(void)
{
//	if(CHK_BTCONNFG)
//	{
//    	if(a2dp_get_status() == BT_MUSIC_STATUS_STARTING)
//    	{//pause
//    		SET_A2DPSTATEFG;
//    		printf("UserComm_MusicPP 11\n");
//    	}
//    	else
//    	{
//    		printf("UserComm_MusicPP 22\n");
//    		CLR_A2DPSTATEFG;
//			SET_MUSICGOFG;
//			//UserAlarm_VoiceStopEx();
//			app_task_put_key_msg(COMM_VOICE_STOP, 0);
//			UserFunc_ClrBTUseringTimeout();
//    	}
//	}
}

void UserComm_Voice1On(void)
{
	play_tone_file_callback("tone_zh/1.*", NULL, NULL);
}

//void UserComm_Voice2On(void)
//{
//	app_task_put_key_msg(USER_SYS_VOICE2PLAY, 0);
//}

static void	UserComm_TonePlayEndCallback(void *priv, int flag)
{
	u32 index = (u32)priv;

	switch (index) {
//	case USERVOICE1:
//	case USERVOICE2:
			///提示音播放结束， 启动播放器播放
//			app_audio_set_volume(APP_AUDIO_STATE_WTONE, USER_TONE_MODE_DEFAULE_VOLUME, 1);
//			break;
	default:
			break;
	}
}

void UserComm_Voice1Play(void)
{
//    tone_dec_set_repeat(0);
//	tone_play_with_callback_by_name(tone_table[USERVOICE1], 1, UserComm_TonePlayEndCallback, (void *)USERVOICE1);
}

void UserComm_Voice1Stop(void)
{
//	tone_play_stop_by_path(tone_table[USERVOICE1]);
}

//void UserComm_Voice2Play(void)
//{
//	tone_play_with_callback_by_name(tone_table[USERVOICE2], 1, UserComm_TonePlayEndCallback, (void *)USERVOICE2);
//}

//void UserComm_Voice2Stop(void)
//{
//	tone_play_stop_by_path(tone_table[USERVOICE2]);
//}



u8 UserComm_UpdateBTIcon(void)
{
	if(CHK_BTMODEFG)
	{
//		printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~~~~~~~~~~\n",__func__,__LINE__);
		if(CHK_BTCONNFG)
		{
			printf("!!!!!!!!!!!!!!CHK_BTCONNFG!!!!!!!!!!!!!!\n");
			UserSigLed_BtFlashCtrl(0,1);
		}
		else
		{
			printf("!!!!!!!!!!!!!ON_BTCONNFG!!!!!!!!!!!!!\n");
			UserSigLed_BtFlashCtrl(1,1);
		}
	}
	else
	{
		printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~~~~~~~~~~\n",__func__,__LINE__);
		UserSigLed_BtFlashCtrl(0,0);
	}
	return 0;
}





bool usertonefg = 0;
bool usermusicfg = 0;
bool usertonexorfg = 0;

void UserComm_MuteCtr(void)
{
	if(usertonexorfg)
	{
		return;
	}
	if(usertonefg || usermusicfg) //鎻愮ず闊虫垨鑰呰摑鐗欓渶瑕佹挱鏀?
	{
		UserComm_AutoMute(0);
	}
	else if((usertonefg == 0)&&(usermusicfg == 0))
	{
		UserComm_AutoMute(1);
	}
}



void UserComm_MuteToneFgSet(bool tonefg)
{
	usertonefg = tonefg;
	printf("~~~~~~ UserComm_MuteToneFgSet~~usertonefg = %d~~~~ \n",usertonefg);
	UserComm_MuteCtr();
}

void UserComm_MuteMusicFgSet(bool musicfg)
{
	usermusicfg = musicfg;
	printf("~~~~~~ UserComm_MuteToneFgSet~~usermusicfg = %d~~~~ \n",usermusicfg);
	UserComm_MuteCtr();
}



u16 poweroffcnt = 0;
u16 poweroffid= 0;


void UserComm_PowerOffTimerHandle(void *p)
{
	printf("%s USBCHGFG = %d %d \n",__func__,USBCHGFG,UserPwmLed_ReturnMode());
	if((USBCHGFG == 0) && app_in_mode(APP_MODE_IDLE) &&(UserPwmLed_ReturnMode() == 0)) //涓嶅湪鍏呯數涓旂伅涓嶄寒
	{
		poweroffcnt ++;
		if(poweroffcnt == 10)
		{
			poweroffcnt = 0;
			app_power_off(NULL);
		}
	}
	else
	{
		poweroffcnt = 0;
	}
}





void UserComm_PowerOff(void)
{
	if(poweroffid)
	{
		sys_timer_del(poweroffid);
		poweroffid = 0;
	}

	poweroffid = sys_timer_add(NULL, UserComm_PowerOffTimerHandle, 1000);
}


bool AMfg = 0;

//
void UserComm_Test(void)
{
	if(AMfg == 0)
	{
		AMfg = 1;
		user_set_io_op_h(AmpPort);
	}
	else
	{
		AMfg = 0;
		user_set_io_op_l(AmpPort);
	}
}


bool userbleonoffctr=0;
void UserComm_UpdataCtr(void)
{
	if(userbleonoffctr)
	{
		userbleonoffctr = 0;
		play_tone_file_callback("tone_zh/1.*", NULL, NULL);

	}
	else
	{
		userbleonoffctr = 1;
		play_tone_file_callback("tone_zh/2.*", NULL, NULL);
	}
//	bt_ble_adv_enable(userbleonoffctr);
}
bool userfromtestmode = 0;
void UserComm_SetBleOff(void)
{
	if(userfromtestmode)
	{
		userfromtestmode = 0;
		play_tone_file_callback("tone_zh/2.*", NULL, NULL);
		return;
	}
	userbleonoffctr = 0;
//	bt_ble_adv_enable(userbleonoffctr);
}

u8 UserComm_IsCharger(void)
{
	user_set_io_ip_h(BT_CHGPORT);
	user_set_io_ip_h(BT_FULLPORT);
	if(gpio_read(BT_CHGPORT) == 0 || gpio_read(BT_FULLPORT) == 0)
	{
		return 1;
	}
	return 0;
}

u16 userchgid = 0;
u16 userchgfakeid = 0;
u16 userchgfakecnt = 0;

bool USBCHGFGBAK = 0;

void UserComm_FakerChgFullTimerHandle(void *p)
{
	if(USBCHGFGBAK == 1)
	{
		userchgfakecnt++;
//		printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~~CHGFULL~~userchgfakecnt %d~~~~~~\n",__func__,__LINE__,userchgfakecnt);
		if(userchgfakecnt == USERCHGFULLTIME) // 2H
		{
			USBCHGFG = 2;
			if(userchgfakeid)
			{
				sys_timer_del(userchgfakeid);
				userchgfakeid = 0;
			}
			userchgfakecnt = 0;
		}
	}
	else
	{
		if(userchgfakeid)
		{
			sys_timer_del(userchgfakeid);
			userchgfakeid = 0;
		}
		userchgfakecnt = 0;
	}
}



//假充满
void UserComm_FakerChgFull(void)
{
	if(userchgfakeid)
	{
		sys_timer_del(userchgfakeid);
		userchgfakeid = 0;
	}
	userchgfakecnt = 0;
	userchgfakeid = sys_timer_add(NULL,UserComm_FakerChgFullTimerHandle,500);
}

void UserComm_CkBatStateTimerHandle(void *p)
{
	user_set_io_ip_h(BT_CHGPORT);
	user_set_io_ip_h(BT_FULLPORT);
	if(gpio_read(BT_CHGPORT) == 0 && gpio_read(BT_FULLPORT) == 1)
//	if(gpio_read(BT_CHGPORT) == 0)
	{ //正在充电
		if(USBCHGFGBAK == 1 || USBCHGFG == 2)
		{
		}
		else
		{
			USBCHGFG = 1;
		}
	}
	else if(gpio_read(BT_CHGPORT) == 1 && gpio_read(BT_FULLPORT) == 0)
	{ //充满
		printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~~CHGFULL~~~~~~~~\n",__func__,__LINE__);
		USBCHGFG = 2;
	}
	else
	{
		USBCHGFG = 0;
	}
	if(USBCHGFGBAK != USBCHGFG)
	{
		USBCHGFGBAK = USBCHGFG;
		if(USBCHGFGBAK == 0)
		{
			printf("~~~~~~~~~~~~~~%s~~~line %d~~~~NOT CHG~~~~~~~~~~~\n",__func__,__LINE__);
			UserSigLed_ChgFlashCtrl(0,0);
		}
		else if(USBCHGFGBAK == 1)
		{
			printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~CHGING~~~~~~~~~~\n",__func__,__LINE__);
			UserSigLed_ChgFlashCtrl(1,1);
			UserComm_FakerChgFull();
		}
		else if(USBCHGFGBAK == 2)
		{
			printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~~CHGFULL~~~~~~~~\n",__func__,__LINE__);
			UserSigLed_ChgFlashCtrl(0,1);
		}
	}
}

void UserComm_CkBatTimer(void)
{
	if(userchgid)
	{
		sys_timer_del(userchgid);
		userchgid = 0;
	}
	userchgid = sys_timer_add(NULL, UserComm_CkBatStateTimerHandle, 10);
}


u8 UserComm_CkUsb(void)
{
	return UserComm_IsCharger();
}



extern bool touchlock;
void UserTouch_Unlock(void*p)
{
	touchlock = 0;
}



bool userphonevoiceplay = 0;
void UserComm_PlayPhoneInVoiceCallBack(void *priv, enum stream_event event)
{
	if (event == STREAM_EVENT_STOP) {
		   // 鎻愮ず闊虫挱鏀剧粨鏉燂紝do something
		if(userphonevoiceplay)
		{
			play_tone_file_alone_callback("tone_zh/ring.*",NULL,UserComm_PlayPhoneInVoiceCallBack);
		}
		else
		{
			tone_player_stop();
		}
	}
}



void UserComm_PlayPhoneInVoice(void)
{
	userphonevoiceplay = 1;
	play_tone_file_alone_callback("tone_zh/ring.*",NULL,UserComm_PlayPhoneInVoiceCallBack);
}

void UserComm_PlayPhoneInVoiceStop(void)
{
	printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~~~~~~~~~~\n",__func__,__LINE__);
	userphonevoiceplay = 0;
	tone_player_stop();
}

