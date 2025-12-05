#include "LPC17xx.h"
#include "GLCD/GLCD.h" 
#include "timer/timer.h"
#include "stdio.h"

// Game status
#define PAUSE 0
#define START 1
#define WIN 2
#define GAMEOVER 3

// Map's elements
#define WALL 0
#define EMPTY 1
#define PILLS 2
#define	PACMAN 3
#define	POWER_PILLS 4
#define PORTAL 5
#define MAX_PILLS 240
#define MAX_POWER_PILLS 6

// Map's parameters
#define MAP_OFFSET_X 7
#define MAP_OFFSET_Y 45
#define CELL_SIZE 10  // Size of each cell in pixels
#define MAP_ROWS 26   // Number of rows in the map
#define MAP_COLS 22   // Number of columns in the map

// Pacman movements
#define UP 1
#define DOWN 2
#define RIGHT 3
#define LEFT 4

// Game status
void init_game();
void GameStart();
void GamePause();
void GameOver();
void GameWin();


// Draw functions
void DrawMap();
void DrawPacman(uint16_t x_center, uint16_t y_center, uint16_t color);
void DrawLife(uint16_t x_center, uint16_t y_center);
	
// Fill functions
void FillOfPills();
void FillOfPowerPills();	
	
// Refresh functions	
void RefreshPacman(uint8_t command);
void RefreshTime(int ok);
void RefreshScore();
void RefreshLife();
void start(int ok1);