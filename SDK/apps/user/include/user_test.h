#ifndef __USER_TEST_H__
#define __USER_TEST_H__

enum {
    TEST_KEY_0,
    TEST_KEY_1,
    TEST_KEY_2,
    TEST_KEY_3,
    TEST_KEY_4,
    TEST_LOWPOWER,
    TEST_MODE,
    TEST_NUM_0,
    TEST_NUM_1,
    TEST_NUM_2,
    TEST_NUM_3,
    TEST_NUM_4,
    TEST_NUM_5,
    TEST_NUM_6,
    TEST_NUM_7,
    TEST_NUM_8,
    TEST_NUM_9,
    TEST_PENFALL,
    TEST_PENOK,
	TEST_POWEROFF,
	TEST_RECORD,
	TEST_SDTESTFALL,
	TEST_SDTESTOK,
	TEST_V,
	TEST_VERSION,
    TEST_TONE_NONE = 0xFF,
};

extern u16 enterntestmodecnt1;
extern u16 enterntestmodecnt2;


extern const char *usertone_table[];



void UserTestMode_CKTF(void);
int UserTest_PlayKey(u8 num,void *priv, tone_player_cb_t callback);



void UserTest_LEDOnTest(void);
void UserTest_LEDOOffTest(void);

int UserTest_PlayVersion(void);

#endif

