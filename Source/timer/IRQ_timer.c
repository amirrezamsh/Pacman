/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include <string.h>
#include "LPC17xx.h"
#include "timer.h"
#include "../GLCD/GLCD.h" 
#include <stdio.h> /*for sprintf*/
#include "../GAME_display.h"
#include "../RIT.h"


/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/for handling Debouncing of pause and resume button
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

void TIMER0_IRQHandler(void) {

    // Check if button is still pressed and debounce isn't handled
    if ((LPC_GPIO2->FIOPIN & (1 << 10)) == 0 ) {
        gamePaused = !gamePaused;               // Toggle game state
				if (gamePaused) {
					displayCenteredText((uint8_t *)"PAUSE", Yellow, Black);
				} else {
					displayCenteredText((uint8_t *)"     ", Black, Black);
				}
				
    } else {
				if (gamePaused) {
					disable_RIT();
					disable_timer(1);
				} else {
					enable_RIT();
					enable_timer(1);
					drawPacman(xPos,yPos + PADDING,PACMAN_COLOR);
				}
				disable_timer(0);
				reset_timer(0);
				NVIC_EnableIRQ(EINT0_IRQn);                // Re-enable INT0 interrupt
				LPC_PINCON->PINSEL4 |= (1 << 20);          // Restore INT0 pin selection
			}
		
    LPC_TIM0->IR = 1;                          // Clear timer interrupt flag
    return;
}



/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Game time handler (every 1sec)
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER1_IRQHandler (void)
{
		if (gamePaused) {
			return;
		}
		if (remainingTime > 0) {
        remainingTime--; // Decrement the remaining time
        updateTimeDisplay(); // Update time on the screen
    }

    if (remainingTime == 0) {
        endGame(); // Handle game over
    }
	
  LPC_TIM1->IR = 1;			/* clear interrupt flag */
  return;
}



/******************************************************************************
**                            End Of File
******************************************************************************/
