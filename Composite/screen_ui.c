/*
 * screen_ui.c
 *
 *  Created on: Aug 2, 2026
 *      Author: Qinh
 */
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include "flash.h"
#include "mode_manager.h"
#include "Card_Reader.h"

void Screen_UI_Init(){
	OLED_Init();
	HAL_Delay(100);
	OLED_Fill(0,0,256,64,0x0);
	HAL_Delay(100);
	OLED_ShowString(64,16,0);
	OLED_PrintfCenter(16,"Monica Pro Init");
	HAL_Delay(100);
	OLED_PrintfCenter(32,"Firmware v0.%u",FIRMWARE_VISION);
	HAL_Delay(500);
	OLED_Fill(0,0,256,64,0x0);
}

void Screen_UI_Poll(){
	switch(Reader.Current_Mode){
		case MODE_IDLE: OLED_Printf(0, 0, "Mode_IDLE"); break;
		case MODE_SEGA_SERIAL: OLED_Printf(0, 0, "Mode_SEGA"); break;
		case MODE_SPICE_API: OLED_Printf(0, 0, "Mode_SPICE_API"); break;
		case MODE_NAMCO_SERIAL: OLED_Printf(0, 0, "Mode_NAMCO"); break;
		case MODE_KONAMI_SERIAL: OLED_Printf(0, 0, "Mode_KONAMI"); break;
		case MODE_AIME_IO: OLED_Printf(0, 0, "Mode_AIME_IO"); break;
	}
	if(Card.type == Card_None) OLED_Fill(0,16,256,64,0);
	else{
		switch(Card.feature){
			case Card_Feature_Aime:{
				OLED_Printf(0, 16, "Aime");
				break;
			}
			case Card_Feature_Bana_New:
			case Card_Feature_Bana_Old:{
				OLED_Printf(0, 16, "Banapass");
				break;
			}
			case Card_Feature_AIC:{
				OLED_Printf(0, 16, "AIC");
				break;
			}
			case Card_Feature_Nesica:{
				OLED_Printf(0, 16, "Nesica");
				break;
			}
			case Card_Feature_Epass:{
				OLED_Printf(0, 16, "E-Pass");
				break;
			}
			case Card_Feature_T_Union:{
				OLED_Printf(0, 16, "T-Union");
				break;
			}
			case Card_Feature_Jubeat:{
				OLED_Printf(0, 16, "Jubeat Card");
				break;
			}
			case Card_Feature_Blank_Mifare:{
				OLED_Printf(0, 16, "Blank Mifare");
				break;
			}
			case Card_Feature_Felica_Other:{
				OLED_Printf(0, 16, "Other Felica");
				break;
			}
			case Card_Feature_ISO14443A_Unknow:{
				OLED_Printf(0, 16, "ISO14443A Unknow");
				break;
			}
		}
	}
}
