/**
* @file main
* @date 2026/11/20
* @author tanche
*
*
*/

#include <stdbool.h>

#include "comms_main_mcu.h"
#include "drivers/hw.h"
#include "drivers/timer.h"

#include <zephyr/logging/log.h>
/* macros ******************************************************************* */
LOG_MODULE_REGISTER(main, LOG_LEVEL_DBG);
/* constants **************************************************************** */
/* types - struct - enum **************************************************** */
/* private functions ******************************************************** */
/* private variables ******************************************************** */
/* public variables ********************************************************* */
/* extern functions ********************************************************* */
/* entry points ************************************************************* */


void main(void){
  hw_init();
  LOG_INF("\n\n\nWelcome to AUX Mcu from mooltipass\n\n");
  timer_init();
  comms_main_init_rx();

  timer_start_timer(TIMER_WAIT_FUNCTS, 10000);
  while(true){
    if(timer_has_timer_expired(TIMER_WAIT_FUNCTS, true) == TIMER_EXPIRED){
      timer_start_timer(TIMER_WAIT_FUNCTS, 5000);
      LOG_DBG("Alive");
    }
  }
  __builtin_unreachable();
}
/*******************************************************************************
*                       PRIVATE FUNCTIONS
*******************************************************************************/

/**
* @brief
* @param
* @return
*/
