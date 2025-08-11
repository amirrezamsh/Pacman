#include "button.h"
#include "LPC17xx.h"
#include "../GAME_display.h"
#include "timer/timer.h"



//	#include "../led/led.h" 					/* do not needed anymore, make your project clean */
#include "../RIT.h"		  			/* you now need RIT library 			 */

void EINT0_IRQHandler (void)	  	/* INT0														 */
{	
	reset_timer(0);
	enable_timer(0);
	
	NVIC_DisableIRQ(EINT0_IRQn);      // Disable further INT0 interrupts temporarily
  LPC_PINCON->PINSEL4 &= ~(1 << 20); // GPIO pin selection (set as GPIO)
	LPC_SC->EXTINT |= (1 << 0);     /* clear pending interrupt         */
}





