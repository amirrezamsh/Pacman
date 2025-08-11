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
#include "../GAME_display.h"
#include <GLCD.h>
#include "timer/timer.h"



/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/



void RIT_IRQHandler(void) {

    if ((LPC_GPIO1->FIOPIN & (1 << 29)) == 0) {	
        // Joystick UP pressed
        setDirection("up");
    } else if ((LPC_GPIO1->FIOPIN & (1 << 28)) == 0) {
        // Joystick RIGHT pressed
        setDirection("right");
    } else if ((LPC_GPIO1->FIOPIN & (1 << 27)) == 0) {
        // Joystick LEFT pressed
        setDirection("left");
    } else if ((LPC_GPIO1->FIOPIN & (1 << 26)) == 0) {
        // Joystick DOWN pressed
        setDirection("down");
    }

    LPC_RIT->RICTRL |= 0x1;	/* Clear interrupt flag */
}



/******************************************************************************
**                            End Of File
******************************************************************************/
