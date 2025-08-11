// GAME_display.h
#ifndef __GAME_display_H
#define __GAME_display_H

#include <stdint.h> // For uint16_t type
#include <stdbool.h>
#include "GLCD.h" 

// Define constants for grid size and cell dimensions
#define GRID_ROWS 25
#define GRID_COLS 20
#define CELL_WIDTH 12
#define CELL_HEIGHT 12
#define WALL_COLOR  Blue  // White
#define PATH_COLOR  Black  // Black
#define PACMAN_COLOR Cyan
#define MOVE_SPEED 6
#define PACMAN_COL 10
#define PACMAN_ROW 11
#define PADDING (CELL_HEIGHT * 2) - 4


// Function prototypes
void drawLabyrinth(int labyrinth[GRID_ROWS][GRID_COLS]);
void find_pills_location(int input[GRID_ROWS][GRID_COLS], int output[GRID_ROWS][GRID_COLS]);
void drawPills(int pills[GRID_ROWS][GRID_COLS],const char *message);
void generatePowerPills(int input[GRID_ROWS][GRID_COLS], int output[GRID_ROWS][GRID_COLS]);
void updatePacmanPosition(void);
void drawPacman(int x, int y, uint16_t color);
void updateTargets(int pacmanCol, int pacmanRow, int cellwidth, int cellheight);
void setDirection(const char *direction);
void updateScoreDisplay(void);
void updateTimeDisplay(void);
void updateHeartDisplay(void);
void endGame(void);
void game_init (void);

// Global variables (optional, if you want them to be shared)
extern int labyrinth[GRID_ROWS][GRID_COLS];
extern int pills[GRID_ROWS][GRID_COLS];
extern int walls[GRID_ROWS][GRID_COLS];
extern int power_pills[GRID_ROWS][GRID_COLS];
extern int xPos, yPos;      // Current position (in pixels)
extern int xTarget, yTarget; // Target position (in pixels)
extern int score;
extern volatile int remainingTime;
extern int heart;
extern int nextHeartScore;
extern volatile _Bool gamePaused;


typedef enum {
    STOP,  // No movement
    UP,    // Move up
    DOWN,  // Move down
    LEFT,  // Move left
    RIGHT  // Move right
} Direction;

extern Direction currentDirection;
extern Direction requestedDirection;

#endif // GAME_DISPLAY_H
// Set initial target and position to the center of the starting grid cell

