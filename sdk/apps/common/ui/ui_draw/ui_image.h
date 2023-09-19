#ifndef _UI_IMAGE_
#define _UI_IMAGE_

#include "typedef.h"
#include "ui_resfile.h"

//PAGE 0

//PAGE 1
#define  PAGE1_5419_BG_00            0x010001 //  config\oximeter\bg_00.bmp
#define  PAGE1_3b5c_BG_01            0x010002 //  config\oximeter\bg_01.bmp
#define  PAGE1_8a93_BG_02            0x010003 //  config\oximeter\bg_02.bmp
#define  PAGE1_e5d6_BG_03            0x010004 //  config\oximeter\bg_03.bmp
#define  PAGE1_f92c_BG_04            0x010005 //  config\oximeter\bg_04.bmp
#define  PAGE1_55f0_ICON_CELL_01     0x010006 //  config\oximeter\icon_cell_01.bmp
#define  PAGE1_e43f_ICON_CELL_02     0x010007 //  config\oximeter\icon_cell_02.bmp
#define  PAGE1_8b7a_ICON_CELL_03     0x010008 //  config\oximeter\icon_cell_03.bmp
#define  PAGE1_9780_ICON_CELL_04     0x010009 //  config\oximeter\icon_cell_04.bmp
#define  PAGE1_9a35_TEXT_0           0x01000a //  config\oximeter\text_0.bmp
#define  PAGE1_f570_TEXT_1           0x01000b //  config\oximeter\text_1.bmp
#define  PAGE1_44bf_TEXT_2           0x01000c //  config\oximeter\text_2.bmp
#define  PAGE1_2bfa_TEXT_3           0x01000d //  config\oximeter\text_3.bmp
#define  PAGE1_3700_TEXT_4           0x01000e //  config\oximeter\text_4.bmp
#define  PAGE1_5845_TEXT_5           0x01000f //  config\oximeter\text_5.bmp
#define  PAGE1_e98a_TEXT_6           0x010010 //  config\oximeter\text_6.bmp
#define  PAGE1_86cf_TEXT_7           0x010011 //  config\oximeter\text_7.bmp
#define  PAGE1_d07e_TEXT_8           0x010012 //  config\oximeter\text_8.bmp
#define  PAGE1_bf3b_TEXT_9           0x010013 //  config\oximeter\text_9.bmp
#define  PAGE1_1f05_TEXT_OXIMETER    0x010014 //  config\oximeter\text_oximeter.bmp
#define  PAGE1_2a6a_TEXT_PI          0x010015 //  config\oximeter\text_pi.bmp
#define  PAGE1_12d5_TEXT_PR          0x010016 //  config\oximeter\text_PR.bmp
#define  PAGE1_422a_TEXT_SPO2        0x010017 //  config\oximeter\text_spo2.bmp

int ui_show_image_by_id(u32 id, u16 x, u16 y);

#endif
