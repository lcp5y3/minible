/**
* @file hw
* @date 2026/11/20
* @author tanche
*
*
*/

#include <assert.h>

#include <zephyr/irq.h>
#include "drivers/hw.h"
#include "mdk/nrf52833.h"

/* macros ******************************************************************* */
/* constants **************************************************************** */
/* types - struct - enum **************************************************** */
/* private functions ******************************************************** */
/* private variables ******************************************************** */
/* public variables ********************************************************* */
/* extern functions ********************************************************* */
/* entry points ************************************************************* */

void hw_init(void){}

void hw_reset(void){
  irq_lock();
  NVIC_SystemReset();
}

uint32_t hw_irq_disable(void){
  return irq_lock();
}

void hw_irq_enable(uint32_t key){
  irq_unlock(key);
}

uint32_t hw_get_stack_free_space(void){
  __ASSERT(0, "Unimplemented function");
}
/*******************************************************************************
*                       PRIVATE FUNCTIONS
*******************************************************************************/

/**
* @brief
* @param
* @return
*/

