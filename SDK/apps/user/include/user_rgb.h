#ifndef __USER_RGB_H
#define __USER_RGB_H


void UserRGB_VarInit(void);
void UserRGB_Mode1Start(u32 level);
void UserRGB_Mode2Start(u32 level);
void UserRGB_Mode3Start(u32 level);
void UserRGB_Mode4Start(u32 level);
void UserRGB_Mode5Start(u32 level);
void UserRGB_Mode6Start(u32 level);
void UserRGB_Mode7Start(u32 level);
void UserRGB_Mode8Start(u32 level);
void UserRGB_Mode9Start(u32 level);
void UserRGB_Mode10Start(u32 level);
void UserRGB_Mode11Start(u32 level);
void UserRGB_Stop(void);
void UserRGB_Exit(void);
void UserSpi_Init(void);
void UserRgbLed_Switch(void);
void UserRGB_Test(void);
void UserRGB_MusicTest(void);
void UserRGB_MusicOff(void);

#endif
