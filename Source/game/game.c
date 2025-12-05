#include "game.h"
#include "RIT/RIT.h"
#include "timer/timer.h"

volatile int pacman_x;
volatile int pacman_y;
volatile int life;
volatile int time;
volatile int score;
volatile int GameStatus=-1;
volatile int direction=-1;
volatile int n_P_pills = MAX_POWER_PILLS;
volatile int ok=0;
volatile int ok1=0;
volatile int map[MAP_ROWS][MAP_COLS] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0},
    {0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0},
		{0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0},
		{0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
		{0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
		{0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
		{0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0},
		{5, 1, 1, 1, 1, 1, 1, 1, 1, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5},
		{5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5},
		{0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0},
		{0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0},
		{0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0},
		{0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0},
		{0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0},
		{0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0},
		{0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0},
		{0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 0},
		{0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
		{0, 1, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0},
		{0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};




// GRAFIC FUNCTIONS
void DrawLife(uint16_t x_center, uint16_t y_center){
	LCD_DrawLine(x_center - 2, y_center, x_center + 2, y_center, Red);
	LCD_DrawLine(x_center - 3, y_center + 1, x_center + 3, y_center + 1, Red);
	LCD_DrawLine(x_center - 4, y_center + 2, x_center + 4, y_center + 2, Red);
	LCD_DrawLine(x_center - 3, y_center + 3, x_center + 3, y_center + 3, Red);
	LCD_DrawLine(x_center - 2, y_center + 4, x_center + 2, y_center + 4, Red);
	LCD_DrawLine(x_center - 1, y_center + 5, x_center + 1, y_center + 5, Red);
	LCD_DrawLine(x_center, y_center + 6, x_center, y_center + 6, Red);
}
void DrawPacman(uint16_t x, uint16_t y, uint16_t color) {
    int x_r = CELL_SIZE/2-1;
		int x_center = x*CELL_SIZE + MAP_OFFSET_X + CELL_SIZE/2;
		int y_center = y*CELL_SIZE + MAP_OFFSET_Y + CELL_SIZE/2;
		int i;
    int y_r = 0;
    int err = 0;

    while (x_r >= y_r) {
        // Disegna linee orizzontali per riempire il cerchio
        LCD_DrawLine(x_center - x_r, y_center + y_r, x_center + x_r, y_center + y_r, color);
        LCD_DrawLine(x_center - y_r, y_center + x_r, x_center + y_r, y_center + x_r, color);
        LCD_DrawLine(x_center - x_r, y_center - y_r, x_center + x_r, y_center - y_r, color);
        LCD_DrawLine(x_center - y_r, y_center - x_r, x_center + y_r, y_center - x_r, color);
        if (err <= 0) {
            y_r += 1;
            err += 2 * y_r + 1;
        }
        if (err > 0) {
            x_r -= 1;
            err -= 2 * x_r + 1;
        }
    }
}
void DrawMap(){
		int row, col, i;
		int x_r = 3;
    int y_r = 0;
    int err = 0;
	
    for (row = 0; row < MAP_ROWS; row++) {
        for (col = 0; col < MAP_COLS; col++) {
            // Calculate the top-left corner of the current cell
            uint16_t x = col * CELL_SIZE;
            uint16_t y = row * CELL_SIZE;
						x += MAP_OFFSET_X;
						y += MAP_OFFSET_Y;
						uint16_t pills_x;
					
						switch(map[row][col]){
							case EMPTY:
								break;
							case WALL:
								for(i=0; i<CELL_SIZE; i++){
									LCD_DrawLine(x, y+i, x + CELL_SIZE, y+i, Blue);
								}
								break;
								
							case PILLS:
								pills_x = x + CELL_SIZE / 2;
                uint16_t pellet_y = y + CELL_SIZE / 2;
                LCD_DrawLine(pills_x - 1, pellet_y, pills_x + 1, pellet_y, Yellow);
                LCD_DrawLine(pills_x, pellet_y - 1, pills_x, pellet_y + 1, Yellow);
								break;
							case PACMAN:
								pacman_x = col;
								pacman_y = row;
								DrawPacman(col, row, Yellow);
								break;
							case PORTAL:
								break;
							default:
								break;
						}
        }
    }
}
void DrawEmpty(int x, int y){
	int i;
	x=x*CELL_SIZE + MAP_OFFSET_X;
	y=y*CELL_SIZE + MAP_OFFSET_Y;
	for(i=0; i<CELL_SIZE; i++){
		LCD_DrawLine(x, y+i, x + CELL_SIZE, y+i, Black);
	}
}



// STATUS FUNCTIONS
void GameStart(){
	int i;
	ok1=1;
	
	ok = 1;
	RefreshTime(ok);
	enable_timer(0); // 1s - Game Clock
	enable_timer(1); // 60s - Time to game over
	enable_timer(2); // 5s - Try to spawn 1 power pills
	GameStatus = START;
}
void GamePause(){
	disable_timer(0);
	disable_timer(1);
	disable_timer(2);
	direction = 0;
	GUI_Text(MAP_OFFSET_X*5, MAX_Y/2, (uint8_t *) "Use joystick to start", Black, Red);
	GameStatus = PAUSE;
}
void GameOver(){
	disable_RIT();
	disable_timer(0);
	disable_timer(1);
	disable_timer(2);
	LCD_Clear(Red);
	GUI_Text(MAX_X/4, MAX_Y/2, (uint8_t*) " - Game Over - ", Red, Black);
	GUI_Text(40, 20, (uint8_t *) " Final score:    ", White, Black);
	RefreshScore();
	GameStatus = GAMEOVER;
}
void GameWin(){
	disable_RIT();
	disable_timer(0);
	disable_timer(1);
	disable_timer(2);
	LCD_Clear(White);
	GUI_Text(MAX_X/4, MAX_Y/2, (uint8_t*) " - Victory - ", White, Black);
	GUI_Text(40, 20, (uint8_t *) " Final score:    ", White, Black);
	RefreshScore();
	GameStatus = WIN;
}

void init_game(){
	uint8_t i;
	char time_s[5], score_s[5];
	life = 1;
	time = 60;
	score = 0;
	DrawMap();
	FillOfPills();
	
	DrawLife(MAP_OFFSET_X + CELL_SIZE/2 + CELL_SIZE*i*2, MAP_OFFSET_Y + CELL_SIZE*MAP_ROWS + CELL_SIZE/2);
	sprintf(time_s, "%2d", time);
	sprintf(score_s, "%4d", score);
	GUI_Text(10, 5, (uint8_t *) "GameOver in:", White, Black);
	GUI_Text(10, 20, (uint8_t *) time_s, White, Black);
	GUI_Text(150, 5, (uint8_t *) "Score:", White, Black);
	GUI_Text(150, 20, (uint8_t *) score_s, White, Black);
	
	enable_RIT();
	GamePause();
}



// PLAY FUNCTIONS
void FillOfPills(){
		int row, col, i, n_pills = MAX_PILLS;
		int x_center, y_center;
	
    for (row = 0; row < MAP_ROWS-1; row++) {
        for (col = 0; col < MAP_COLS-1; col++) {
            // Calculate the top-left corner of the current cell
            uint16_t x = col * CELL_SIZE;
            uint16_t y = row * CELL_SIZE;
						x += MAP_OFFSET_X;
						y += MAP_OFFSET_Y;
						uint16_t pills_x;
					
					if(map[row][col]==EMPTY && n_pills>0){
						n_pills --;
						map[row][col]=PILLS;
						pills_x = x + CELL_SIZE / 2;
            uint16_t pills_y = y + CELL_SIZE / 2;
            LCD_DrawLine(pills_x - 1, pills_y, pills_x + 1, pills_y, Yellow);
            LCD_DrawLine(pills_x, pills_y - 1, pills_x, pills_y + 1, Yellow);
					}
				}
		}
		if(n_pills>0)
			GUI_Text(MAX_X/2, MAX_Y/2, (uint8_t *) "INVALID MAP", White, Red);
}

void RefreshPacman(uint8_t command){
		int temp_score = score;
		switch(command){
			case UP:
				if(map[pacman_y-1][pacman_x]!=WALL){
					if(map[pacman_y-1][pacman_x]==PILLS){
						score+=10;
					}
					if(map[pacman_y-1][pacman_x]==POWER_PILLS){
						score+=50;
					}
					map[pacman_y][pacman_x]=EMPTY;
					DrawEmpty(pacman_x,pacman_y);
					pacman_y--;
					map[pacman_y][pacman_x]=PACMAN;
					DrawPacman(pacman_x,  pacman_y, Yellow);
				}
				break;
			case DOWN:
				if(map[pacman_y+1][pacman_x]!=WALL){
					if(map[pacman_y+1][pacman_x]==PILLS){
						score+=10;
					}
					if(map[pacman_y+1][pacman_x]==POWER_PILLS){
						score+=50;
					}
					map[pacman_y][pacman_x]=EMPTY;
					DrawEmpty(pacman_x,pacman_y);
					pacman_y++;
					map[pacman_y][pacman_x]=PACMAN;
					DrawPacman(pacman_x,  pacman_y, Yellow);
				}
				break;
			case RIGHT:
				if(map[pacman_y][pacman_x+1]!=WALL){
					if(map[pacman_y][pacman_x+1]==PORTAL){
						DrawEmpty(pacman_x,pacman_y);
						pacman_x = 0;
						DrawPacman(pacman_x,  pacman_y, Yellow);
					} else {
						if(map[pacman_y][pacman_x+1]==PILLS){
							score+=10;
						}
						if(map[pacman_y][pacman_x+1]==POWER_PILLS){
							score+=50;
						}
						map[pacman_y][pacman_x]=EMPTY;
						DrawEmpty(pacman_x,pacman_y);
						pacman_x++;
						map[pacman_y][pacman_x]=PACMAN;
						DrawPacman(pacman_x,  pacman_y, Yellow);
					}
				}
				break;
			case LEFT:
				if(map[pacman_y][pacman_x-1]!=WALL){
					if(map[pacman_y][pacman_x-1]==PORTAL){
						DrawEmpty(pacman_x,pacman_y);
						pacman_x = MAP_COLS-1;
						DrawPacman(pacman_x,  pacman_y, Yellow);
					} else {
						if(map[pacman_y][pacman_x-1]==PILLS){
							score+=10;
							
						}
						if(map[pacman_y][pacman_x-1]==POWER_PILLS){
							score+=50;
						}
						map[pacman_y][pacman_x]=EMPTY;
						DrawEmpty(pacman_x,pacman_y);
						pacman_x--;
						map[pacman_y][pacman_x]=PACMAN;
						DrawPacman(pacman_x,  pacman_y, Yellow);
					}
				}
				break;
			default:
				break;
		}
		if(score>temp_score && score%1000==0){
				DrawLife(MAP_OFFSET_X + CELL_SIZE/2 + CELL_SIZE*life*2, MAP_OFFSET_Y + CELL_SIZE*MAP_ROWS + CELL_SIZE/2);
				life++;
		}

	
}

void FillOfPowerPills(){
		int row=0, col, i;
		int x_center, y_center;
		int temp_P_pills = n_P_pills;
	
		n_P_pills--;
	
		while((temp_P_pills>0 && temp_P_pills!=n_P_pills) && row<MAP_ROWS-1){
				row+=2*temp_P_pills;
				col=rand()%MAP_COLS;
        while(col < MAP_COLS-1 && temp_P_pills!=n_P_pills) {
						col++;
            uint16_t x = col * CELL_SIZE;
            uint16_t y = row * CELL_SIZE;
						x += MAP_OFFSET_X;
						y += MAP_OFFSET_Y;
						uint16_t pills_x;
					
					if(map[row][col]==PILLS && (col+row)%3==0){
						map[row][col]=POWER_PILLS;
						pills_x = x + CELL_SIZE / 2;
            uint16_t pills_y = y + CELL_SIZE / 2;
						for(i=-3; i<=3; i++){
							LCD_DrawLine(pills_x+i, pills_y-2, pills_x+i, pills_y+2, Green);
							LCD_DrawLine(pills_x-2, pills_y+i, pills_x+2, pills_y+i, Green);
						}
						temp_P_pills=n_P_pills;
					}
				}
		}
}

void RefreshTime(int ok){
	if (ok==1){
	char time_s[5];
	time--;
	sprintf(time_s, "%2d", time);	
	GUI_Text(10, 20, (uint8_t *) time_s, White, Black);	
	}
	ok=0;
}

void RefreshScore(){
	char score_s[5];
	sprintf(score_s, "%4d", score);
	//GUI_Text(150, 20, (uint8_t *) score_s, White, Black);
	
}

void start(int ok1){
	if (ok1=1){
	GUI_Text(MAP_OFFSET_X*5, MAX_Y/2, (uint8_t *) "Use joystick to start", Black, Black);
	GUI_Text(MAP_OFFSET_X*CELL_SIZE, MAX_Y/2, (uint8_t *) "Start", Yellow, Black);
	GUI_Text(MAP_OFFSET_X*CELL_SIZE, MAX_Y/2, (uint8_t *) "Start", Black, Black);
	DrawMap();
	}
	ok1=0;
	
}
