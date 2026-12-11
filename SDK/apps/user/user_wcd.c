#include "user_Public.h"


///充电中 高电平      	空闲 低电平   		充满 低电平         fod   360ms


static u8 WC15WHCheckCnt = 0;
static u8 WC5WHCheckCnt = 0;

static u8 WC15WLCheckCnt = 0;
static u8 WC5WLCheckCnt = 0;

static u8 wc5fodcnt = 0;
static u8 wc15fodcnt = 0;

u8 wc15wstate = 0;//0:idle 1:full  2:normal 3:fod
u8 wc5wstate = 0;

void UserWCD_15WGetState(void)
{
	if(UserComm_IsCharger() == 0)
	{
		return;
	}
	if(gpio_read(WC15PORT))
	{
		WC15WHCheckCnt ++;
		if(WC15WHCheckCnt >= 200)
		{
			WC15WHCheckCnt = 199;
			//充电中
			if(wc15wstate != 0x04)
			{
				wc15wstate = 0x04;
				printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~CHGING~~~~~~~~~~\n",__func__,__LINE__);
				wc15fodcnt = 0;
				UserSigLed_WCIconFlashCtrlEx();
			}
		}
		printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~~~~~WC15WLCheckCnt %d~~~~~~\n",__func__,__LINE__,WC15WLCheckCnt);
		if(WC15WLCheckCnt < 3)
		{
		}
		else if(WC15WLCheckCnt < 10)
		{//

		}
		else if(WC15WLCheckCnt < 20)
		{//

		}
		else if(WC15WLCheckCnt < 30)
		{//

		}
		else if(WC15WLCheckCnt < 40)
		{//fod
			printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~FOD~~~~~~~~~~2\n",__func__,__LINE__);
			wc15fodcnt ++;
			if(wc15fodcnt >= 5)
			{
				wc15fodcnt = 0;
				if(wc15wstate != 0x08)
				{
					wc15wstate = 0x08;
					printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~FOD~~~~~~~~~~2\n",__func__,__LINE__);
					UserSigLed_WCIconFlashCtrlEx();
				}
			}

		}
		WC15WLCheckCnt = 0;

	}
	else
	{
		WC15WLCheckCnt ++;
		if(WC15WLCheckCnt >= 200)
		{
			WC15WLCheckCnt = 199;
			//空闲或者充满
			if(wc15wstate != 0x01)
			{
				wc15wstate = 0x01;
				printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~IDLE~~~~~~~~~~\n",__func__,__LINE__);
				UserSigLed_WCIconFlashCtrlEx();
				wc15fodcnt = 0;
			}
		}
		WC15WHCheckCnt = 0;
	}

}

void UserWCD_5WGetState(void)
{
	if(UserComm_IsCharger() == 0)
	{
		return;
	}
	if(gpio_read(WC5PORT))
	{
		WC5WHCheckCnt ++;
		if(WC5WHCheckCnt >= 200)
		{
			WC5WHCheckCnt = 199;
//			printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~CHGING~~~~~~~~~~\n",__func__,__LINE__);
			if(wc5wstate != 0x04)
			{
				wc5wstate = 0x04;
//				printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~CHGING~~~~~~~~~~\n",__func__,__LINE__);
				UserSigLed_WCIconFlashCtrlEx();
				wc5fodcnt = 0;
			}
		}
		printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~WC5WHCheckCnt %d ~~~~WC5WLCheckCnt %d~~~~~~\n",__func__,__LINE__,WC5WHCheckCnt,WC5WLCheckCnt);
		if(WC5WLCheckCnt < 3)
		{
		}
		else if(WC5WLCheckCnt < 10)
		{//

		}
		else if(WC5WLCheckCnt < 20)
		{//

		}
		else if(WC5WLCheckCnt < 30)
		{//

		}
		else if(WC5WLCheckCnt < 40)
		{//fod
//			printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~FOD~~~~~~~~~~\n",__func__,__LINE__);
			wc5fodcnt ++;
			if(wc5fodcnt >= 5)
			{
				if(wc5wstate != 0x08)
				{
					wc5wstate = 0x08;
	//				printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~FOD~~~~~~~~~~\n",__func__,__LINE__);
					UserSigLed_WCIconFlashCtrlEx();
				}
			}

		}
		WC5WLCheckCnt = 0;

	}
	else
	{
		WC5WLCheckCnt ++;
		if(WC5WLCheckCnt >= 200)
		{
			WC5WLCheckCnt = 199;
//			printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~IDLE~~~~~~~~~~\n",__func__,__LINE__);
			if(wc5wstate != 0x01)
			{
				wc5wstate = 0x01;
//				printf("~~~~~~~~~~~~~~%s~~~line %d~~~~~IDLE~~~~~~~~~~\n",__func__,__LINE__);
				UserSigLed_WCIconFlashCtrlEx();
				wc5fodcnt = 0;
			}
		}

		WC5WHCheckCnt = 0;
	}
}





void UserWCD_WCUSBGetState(void)
{
//	if(!gpio_read(USBDETPort))
	if(!UserComm_IsCharger())
	{
		u8 temp = 0;
//		printf("\n Test Demo: %s:%d temp = %d\n", __func__, __LINE__,temp);
		temp = wc5wstate | wc15wstate;
		if(temp)
		{
			printf("\n Test Demo: %s:%d temp = %d\n", __func__, __LINE__,temp);
			wc5wstate = 0;
			wc15wstate = 0;
			UserSigLed_WCIconFlashCtrlEx();
		}
		return;
	}
}

