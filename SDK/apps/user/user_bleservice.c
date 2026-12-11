#include "user_Public.h"


u16 userbleduty = 0;


void UserBleService_RXProc(u8 *buf, u32 len)
{
//	if(buf == NULL)
//	{
//		printf("buf == NULL\n");
//		return;
//	}
////	printf_buf(buf, len);
//	if(buf[0] == 'l' && buf[1] == 'e' && buf[2] == 'd')
//	{
//		if(buf[3] == 'p')
//		{
//			userbleduty = (buf[4] - '0')*100 + (buf[5] - '0')*10 + (buf[6] - '0');
//			if(userbleduty > 100)
//			{
//				userbleduty = 100;
//			}
//			userbleduty *= (9999 / 100);
//			printf("userbleduty = %d\n",userbleduty);
////			UserPwm_OnSetDuty(userbleduty);
//		}
//		else if(buf[3] == 'n')
//		{
//			userbleduty = (buf[4] - '0')*10000 + (buf[5] - '0')*1000 + (buf[6] - '0')*100 + (buf[7] - '0')*10 + (buf[7] - '0')*1;
//			printf("userbleduty = %d\n",userbleduty);
////			UserPwm_OnSetDuty(userbleduty);
//		}
//
//	}

}


