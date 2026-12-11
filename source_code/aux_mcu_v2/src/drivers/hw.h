#ifndef HW_20261120
#define HW_20261120

/**
* @file HardWare dedicated interface
* @date 2026/11/20
* @author tanche
*
* This API allow you to implement your necessary hardware init process
*/

#include <stdint.h>

/* macros ******************************************************************* */
/* constants **************************************************************** */
/* enums ******************************************************************** */
/* structures *************************************************************** */
/* types ******************************************************************** */
/* public variables ********************************************************* */
/* public function  ********************************************************* */

/**
* @brief Function call in top of main. Allowing you to initialize peripherals
*
* This function can't Failed
*/
void hw_init(void);

/**
* @brief This function disable irq and call system reset to reboot mcu
*/
void hw_reset(void);

/**
* @brief This function must diable IRQ
* @return return a KEY that must be use to reenable IRQ
*
* @note if you don't want to use key mechanics simply return 0
*/
uint32_t hw_irq_disable(void);

/**
* @brief This function re-enable IRQ after an hw_irq_disable call
* @param[in] key: key to disable irq
*/
void hw_irq_enable(uint32_t key);

/**
* @brief This function return number of unused bytes on the stack
* @return Stack space never used
*/
uint32_t hw_get_stack_free_space(void);
#endif /* HW_20261120 */
