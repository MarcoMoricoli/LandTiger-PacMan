/****************************************Copyright (c)****************************************************
**                                      
**                                 http://www.powermcu.com
**
**--------------File Info---------------------------------------------------------------------------------
** File name:               main.c
** Descriptions:            The GLCD application function
**
**--------------------------------------------------------------------------------------------------------
** Created by:              AVRman
** Created date:            2010-11-7
** Version:                 v1.0
** Descriptions:            The original version
**
**--------------------------------------------------------------------------------------------------------
** Modified by:             Paolo Bernardi
** Modified date:           03/01/2020
** Version:                 v2.0
** Descriptions:            basic program for LCD and Touch Panel teaching
**
*********************************************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include "GLCD/GLCD.h" 
#include "timer/timer.h"
#include "stdio.h"
#include "game/game.h"
#include "button.h"
#include "RIT/RIT.h"
#include "joystick/joystick.h"
#define m_second  0x61A8
#define m_second_50 0x1312D0
#define m_second_100 0x2625A0
#define second 0x17D7840
#define second_3 0x47868C0
#define second_60 0x59682F00

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
	
	
	joystick_init();
	init_RIT(0x004C4B40);									/* RIT Initialization 50 msec       */
	//init_RIT(m_second);
	//init_timer(0, 0x17D7840);			//1s = 25M --> 0x17D7840
	init_timer(0, second); 						/* 50ms * 25MHz = 1.25*10^6 = 0x1312D0 */
	init_timer(1, second_60);	//60s
	init_timer(2, second_3);	//3s
	//init_timer(0, 0x6108 ); 						    /* 1ms * 25MHz = 25*10^3 = 0x6108 */
	//init_timer(0, 0x4E2 ); 						    /* 500us * 25MHz = 1.25*10^3 = 0x4E2 */
	//init_timer(0, 0xC8 ); 						    /* 8us * 25MHz = 200 ~= 0xC8 */
	//init_timer(0, 0x19);	// 1us
	LCD_Initialization();
	LCD_Clear(Black);
	init_game();
	
	LPC_SC->PCON |= 0x1;									/* power-down	mode */
	LPC_SC->PCON &= ~(0x2);						
	
  while (1)	
  {
		__ASM("wfi");
  }
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
