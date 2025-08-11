// labyrinth.c
#include "GAME_display.h"
#include <stdlib.h> // For malloc
#include <stdbool.h>
#include <stdio.h>
#include <GLCD.h>
#include <string.h>
#include <time.h>
#include "../RIT.h"


#include "LPC17xx.h"
#include "../joystick.h"
#include <string.h>
#include "button_EXINT/button.h"



#include <stddef.h>  // Standard way to define NULL



void game_init (void) {
	SystemInit();  												/* System Initialization (i.e., PLL)  */
	
  LCD_Initialization();
	BUTTON_init();	
	

	
  init_timer(0,0x002625A0);
	enable_timer(0);
	seed_random_with_timer();
	disable_timer(0);
	reset_timer(0);
	
	LCD_Clear(Black);
		

	/*	INITIALIZING SCORE AND TIME	*/

	GUI_Text(timeText_start, 0, (uint8_t *) "Time", Blue, Black);
	
	char timeCountStr[10];
  sprintf(timeCountStr, "%d", remainingTime); // Convert the heart count to a string
	GUI_Text(timeCount_start, 0, (uint8_t *) timeCountStr, Blue, Black);
	
	drawHeart(110, Red);
	GUI_Text(heartNumber_start, 0, (uint8_t *) "1", Red, Black);
	
	GUI_Text(scoreText_start, 0, (uint8_t *) "Score ", Blue, Black);
	GUI_Text(scoreNumber_start, 0, (uint8_t *) "0", Blue, Black);
			
	/*	Drawing labyrinth	*/
			
	drawLabyrinth(labyrinth);
	
	/*	Calculating pills and power pills locations	*/
	
	find_pills_location(walls,pills);
	generatePowerPills(pills,power_pills);

	/*	Draw pills	*/
	drawPills(pills,NULL);
	drawPills(power_pills,"power");
	
	drawPacman(xPos,yPos + PADDING,PACMAN_COLOR);
	
	joystick_init();											/* Joystick Initialization            */
	init_RIT(0x004C4B40);									/* RIT Initialization 50 msec       	*/
	enable_RIT();	
	
	init_timer(1, 0x17D7840); // 1 second = 25,000,000 ticks (0x17D7840 in hex)
  enable_timer(1);
	
	
//		init_timer(1, 0x5B8D8); // to be used on emulator
//		enable_timer(1);
		
	
	LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	LPC_SC->PCON &= ~(0x2);
}


void drawLabyrinth(int labyrinth[GRID_ROWS][GRID_COLS]) {
    uint16_t row, col;
    //padding = (CELL_HEIGHT * 2) - 4;
    for (row = 0; row < GRID_ROWS; row++) {
        for (col = 0; col < GRID_COLS; col++) {
            if (labyrinth[row][col] == 1) { // It's a wall
                int x0 = col * CELL_WIDTH;
                int y0 = row * CELL_HEIGHT + PADDING;
                int x1 = x0 + CELL_WIDTH - 1;
                int y1 = y0 + CELL_HEIGHT - 1;

                // Fill the rectangle for the wall
                uint16_t y, x;
                for (y = y0; y <= y1; y++) {
                    for (x = x0; x <= x1; x++) {
                        LCD_SetPoint(x, y, WALL_COLOR); // Set each pixel to wall color
                    }
                }
            }
        }
    }
}

void find_pills_location(int input[GRID_ROWS][GRID_COLS], int output[GRID_ROWS][GRID_COLS]) {
    int i, j;
    for (i = 0; i < GRID_ROWS; i++) {
        for (j = 0; j < GRID_COLS; j++) {
            output[i][j] = (input[i][j] == 0) ? 1 : 0;
        }
    }
}

void drawPills(int pills[GRID_ROWS][GRID_COLS], const char *message) {
    uint16_t row, col, pillSize, color;
		if (message != NULL && strcmp(message, "power") == 0){
			pillSize = 5;
			color = Magenta;
		} else {
			pillSize = 3; // Size of the pill (adjust as needed)
			color = Yellow;
		}
    //padding = (CELL_HEIGHT * 2) - 4;
    uint16_t offsetX = (CELL_WIDTH - pillSize) / 2; // Center the pill horizontally
    uint16_t offsetY = (CELL_HEIGHT - pillSize) / 2; // Center the pill vertically

    for (row = 0; row < GRID_ROWS; row++) {
        for (col = 0; col < GRID_COLS; col++) {
            if (pills[row][col] == 1) { // There is a pill in this grid cell
                int x0 = col * CELL_WIDTH + offsetX;
                int y0 = row * CELL_HEIGHT + offsetY + PADDING;
                int x1 = x0 + pillSize - 1;
                int y1 = y0 + pillSize - 1;

                // Fill the rectangle for the pill
                uint16_t y, x;
                for (y = y0; y <= y1; y++) {
                    for (x = x0; x <= x1; x++) {
                        LCD_SetPoint(x, y, color); // Set each pixel to pill color
                    }
                }
            }
        }
    }
}

void generatePowerPills(int input[GRID_ROWS][GRID_COLS], int output[GRID_ROWS][GRID_COLS]) {

    int count = 0;
		//srand(time(NULL));
    while (count < 6) {
        // Generate random row and column
        int row = rand() % GRID_ROWS;
        int col = rand() % GRID_COLS;

        // Check if the input element is 1
        if (input[row][col] == 1) {
            // Set the corresponding element in the output matrix to 1
            output[row][col] = 1;

            // Turn the input element to 0
            input[row][col] = 0;

            // Increment the count
            count++;
        }
    }
}



void updatePacmanPosition(void) {
	
		if (gamePaused){
			return;
		}
		
    int previousXpos = xPos;
    int previousYpos = yPos;
	

    // Check if the requested direction is valid
    _Bool moved = 0; // Flag to track if Pac-Man moved
	
		if (xPos >= (GRID_COLS - 1) * CELL_WIDTH) {
        // Right teleport: Move Pac-Man to the left teleport
        xPos = 0; // Leftmost column
        moved = 1;
    } else if (xPos <= 0) {
        // Left teleport: Move Pac-Man to the right teleport
        xPos = (GRID_COLS - 1) * CELL_WIDTH; // Rightmost column
        moved = 1;
    }

    switch (requestedDirection) {
        case UP:
            if (//xPos % CELL_WIDTH/2 == 0 && 
								(xPos - CELL_WIDTH / 2) % CELL_WIDTH == 0 &&
								yPos > 0 &&
								labyrinth[(yPos - MOVE_SPEED - CELL_HEIGHT / 2) / CELL_HEIGHT][xPos / CELL_WIDTH] == 0) {
									yPos -= MOVE_SPEED;
									currentDirection = UP; // Update current direction
									moved = 1;
            }
            break;

        case DOWN:
            if (//xPos % CELL_WIDTH/2 == 0 && 
								(xPos - CELL_WIDTH / 2) % CELL_WIDTH == 0 &&
								yPos < (GRID_ROWS - 1) * CELL_HEIGHT &&
								labyrinth[(yPos + CELL_HEIGHT / 2) / CELL_HEIGHT][xPos / CELL_WIDTH] == 0) {
									yPos += MOVE_SPEED;
									currentDirection = DOWN;
									moved = 1;
            }
            break;

        case LEFT:
            if (//yPos % CELL_HEIGHT/2 == 0 &&
								(yPos - CELL_HEIGHT / 2) % CELL_HEIGHT == 0 &&
								xPos > 0 && 
								labyrinth[yPos / CELL_HEIGHT][(xPos - MOVE_SPEED - CELL_WIDTH / 2) / CELL_WIDTH] == 0 ) {
									
									xPos -= MOVE_SPEED;
									currentDirection = LEFT;
									moved = 1;
            }
            break;

        case RIGHT:
            if (//yPos % CELL_HEIGHT/2 == 0 &&
								(yPos - CELL_HEIGHT / 2) % CELL_HEIGHT == 0 &&
								xPos < (GRID_COLS - 1) * CELL_WIDTH &&
								labyrinth[yPos / CELL_HEIGHT][(xPos + CELL_WIDTH / 2) / CELL_WIDTH] == 0) {
									xPos += MOVE_SPEED;
									currentDirection = RIGHT;
									moved = 1;
            }
            break;

        case STOP:
        default:
            // Do nothing
            break;
    }

    // If the requested direction wasn't valid, continue in the current direction
    if (!moved) {
        switch (currentDirection) {
            case UP:
                if (yPos > 0 && labyrinth[(yPos - MOVE_SPEED - CELL_HEIGHT / 2) / CELL_HEIGHT][xPos / CELL_WIDTH] == 0) {
                    yPos -= MOVE_SPEED;
                    moved = 1;
                }
                break;

            case DOWN:
                if (yPos < (GRID_ROWS - 1) * CELL_HEIGHT && labyrinth[(yPos + CELL_HEIGHT / 2) / CELL_HEIGHT][xPos / CELL_WIDTH] == 0) {
                    yPos += MOVE_SPEED;
                    moved = 1;
                }
                break;

            case LEFT:
                if ((xPos > 0) && 
									labyrinth[yPos / CELL_HEIGHT][(xPos - MOVE_SPEED - CELL_WIDTH / 2) / CELL_WIDTH] == 0) {
                    xPos -= MOVE_SPEED;
                    moved = 1;
                }
                break;

            case RIGHT:
                if (xPos < (GRID_COLS - 1) * CELL_WIDTH && labyrinth[yPos / CELL_HEIGHT][(xPos + CELL_WIDTH / 2) / CELL_WIDTH] == 0) {
                    xPos += MOVE_SPEED;
                    moved = 1;
                }
                break;

            case STOP:
            default:
                // Do nothing
                break;
        }
    }

    // If neither requested nor current direction is valid, stop
    if (!moved) {
        setDirection("stop");
    }

    // Clear the previous position and redraw Pac-Man
    if (previousXpos != xPos || previousYpos != yPos) {
        drawPacman(previousXpos, previousYpos + PADDING, PATH_COLOR);
        drawPacman(xPos, yPos + PADDING, PACMAN_COLOR);
			
				int currentRow = yPos / CELL_HEIGHT;
        int currentCol = xPos / CELL_WIDTH;

        // Check for a pill in the current cell
        if (pills[currentRow][currentCol] == 1) {
            pills[currentRow][currentCol] = 0; // Remove the pill
            score+=10; // Increment the score
            updateScoreDisplay(); // Update the score on screen
        }
				if (power_pills[currentRow][currentCol]==1) {
					power_pills[currentRow][currentCol] = 0;
					score += 50;
					updateScoreDisplay();
				}
				
				if (score >= nextHeartScore) {
					heart++;
					nextHeartScore+=1000;
					updateHeartDisplay();
				}
    }
		endGame();
}




void drawPacman(int x, int y, uint16_t color) {
    int x0 = x - CELL_WIDTH / 2;  // Adjust to center
    int y0 = y - CELL_HEIGHT / 2;
    int x1 = x0 + CELL_WIDTH - 1;
    int y1 = y0 + CELL_HEIGHT - 1;

		int row, col;
    for (row = y0; row <= y1; row++) {
        for (col = x0; col <= x1; col++) {
            LCD_SetPoint(col, row, color);
        }
    }
}


void setDirection(const char *direction) {
    if (strcmp(direction, "up") == 0) {
        requestedDirection = UP;
    } else if (strcmp(direction, "down") == 0) {
        requestedDirection = DOWN;
    } else if (strcmp(direction, "right") == 0) {
        requestedDirection = RIGHT;
    } else if (strcmp(direction, "left") == 0) {
        requestedDirection = LEFT;
    } else if (strcmp(direction, "stop") == 0) {
        requestedDirection = STOP;
    }
}

/* DISPLAYING TIME , SCORE AND HEART  */

void updateScoreDisplay(void) {
    char scoreStr[10];
    sprintf(scoreStr, "%d", score); // Convert score to a string
    GUI_Text(scoreNumber_start, 0, (uint8_t *)scoreStr, Blue, Black);
}

void updateTimeDisplay(void) {
    char timeStr[10];
    sprintf(timeStr, "%02d", remainingTime); // Convert time to a string
    GUI_Text(timeCount_start, 0, (uint8_t *)timeStr, Blue, Black);
}

void updateHeartDisplay(void) {
    char heartStr[10];
    sprintf(heartStr, "%d", heart); // Convert the heart count to a string
    GUI_Text(heartNumber_start, 0, (uint8_t *)heartStr, Red, Black); // Display hearts on the screen
}


void endGame(void) {
		if (remainingTime == 0) {
			disable_timer(1); // Stop the timer
			disable_RIT();
			setDirection("stop");
		}
    

    int i, j;
    _Bool success = 1; // Assume game is over unless we find a 1

    // Iterate over the matrices
    for (i = 0; i < GRID_ROWS; i++) {
        for (j = 0; j < GRID_COLS; j++) {
            if (pills[i][j] == 1 || power_pills[i][j] == 1) {
                success = 0; // Found a 1, so game is not over
                break; // Exit the inner loop
            }
        }
        if (success == 0) {
            break; // Exit the outer loop if we found a 1
        }
    }

    if (success) {
        disable_timer(1); // Stop the timer
				disable_RIT();
				setDirection("stop");
				displayCenteredText((uint8_t *)"WINNER",Green,Black);
    } else {
        if (remainingTime == 0) {
					displayCenteredText((uint8_t *)"Game OVER!",Red,Black);
				}
				
    }
}







	int labyrinth[GRID_ROWS][GRID_COLS] = {
			{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // Top border
			{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
			{1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1}, 
			{1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1}, 
			{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
			{1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1}, 
			{1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1}, 
			{1, 0, 1, 1, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 1, 1, 0, 1}, 
			{1, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1}, 
			{1, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1},
			{1, 0, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 0, 1},
			{0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
			{1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 0, 1}, // Center (enemy spawn area)
			{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
			{1, 0, 1, 1, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 0, 1},
			{1, 0, 1, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 1, 0, 1},
			{1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
			{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
			{1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
			{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
			{1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
			{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
			{1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
			{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
			{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
	};
	
	// walls matrix is same as labyrinth matrix but it also has some more ones in places in which I dont want any pills
	
		int walls[GRID_ROWS][GRID_COLS] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // Top border
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1}, 
    {1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1}, 
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, 
    {1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1}, 
    {1, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 1}, 
    {1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1}, 
    {1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1}, 
    {1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 0, 1}, // Center (enemy spawn area)
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	  {1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

int score = 0;		//INITIAL SCORE

int pills[GRID_ROWS][GRID_COLS]; // THIS MATRIX WILL LATER WILL BE FILLED BY find_pills_location


//INITIAL PACMAN POSITION

int xPos =  PACMAN_COL * CELL_WIDTH + CELL_WIDTH / 2;		
int yPos = (PACMAN_ROW * CELL_HEIGHT + CELL_HEIGHT / 2) ;



Direction currentDirection = STOP;
Direction requestedDirection = STOP;

//// THIS MATRIX WILL LATER WILL BE FILLED BY generatePowerPills

int power_pills[GRID_ROWS][GRID_COLS] = {0};

int heart = 1;
int nextHeartScore  = 1000;

volatile int remainingTime = 60;
volatile _Bool gamePaused = 0;
