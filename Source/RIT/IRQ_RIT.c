/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "game/game.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

extern int direction;
extern int pacman_x;
extern int pacman_y;
extern int map[MAP_ROWS][MAP_COLS];
extern int score;
extern int life;
extern int GameStatus;


void RIT_IRQHandler (void)
{	

	static int movement =0;	
	/* ------------------- GAME PAUSE ROUTINE ------------------- */
	/*if(GameStatus==PAUSE){
		
		GUI_Text(MAP_OFFSET_X*5, MAX_Y/2, (uint8_t *) "Use joystick to start", White, Red);
		if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){	
			GameStart();
			if(map[pacman_y-1][pacman_x]!=WALL)
				direction = UP;
		}
		if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){	
			GameStart();
			if(map[pacman_y][pacman_x+1]!=WALL)
				direction = RIGHT;
		}
		if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){
			if(map[pacman_y][pacman_x]-1!=WALL)
				direction = LEFT;
		}
		if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){
			GameStart();
			if(map[pacman_y+1][pacman_x]!=WALL)
				direction = DOWN;
		}
		if((LPC_GPIO1->FIOPIN & (1<<25)) == 0){	
			GameStart();
		}
	}*/
	
	
	
	/* ------------------- GAME START ROUTINE ------------------- */
	//if(GameStatus==START){
	
	movement++;
		/* Joytick UP pressed */
		if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){
				direction = UP;
				GameStart();
		}
	/* Joytick RIGHT pressed */
	if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){	
			direction = RIGHT;
			GameStart();
	}
	/* Joytick LEFT pressed */
 	if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){	
			direction = LEFT;
			GameStart();
	}
	/* Joytick DOWN pressed */
	if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){
			direction = DOWN;
			GameStart();
	}
	
	
		
	
	// Check that next position != WALL
	switch(direction){
			case UP:
				if(map[pacman_y-1][pacman_x]==WALL)
					direction=0;
				break;
			case DOWN:
				if(map[pacman_y+1][pacman_x]==WALL)
					direction=0;
				break;
			case RIGHT:
				if(map[pacman_y][pacman_x+1]==WALL)
					direction=0;
				break;
			case LEFT:
				if(map[pacman_y][pacman_x]-1==WALL)
					direction=0;
				break;
	}
	if(GameStatus==START){
		if(direction!=0){
			RefreshPacman(direction);
			RefreshScore();
		}
	// Victory check
	int x,y, count=0;
	for(x=0; x<MAP_ROWS-1; x++){
		for(y=0; y<MAP_COLS-1; y++){
			if(map[x][y]==PILLS || map[x][y]==POWER_PILLS){
				count++;
			}
		}
	}
	if(count==0){
		GameWin();
	}
}
	//}
	LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
