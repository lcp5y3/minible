#ifndef SERIAL_20261120
#define SERIAL_20261120

/**
* @file serial
* @date 2026/11/20
* @author tanche
*
*/

#include <stdint.h>

/** @fixme find a way to put aux_mcu_message_t in lower level */
#include "comms_main_mcu.h"
/* macros ******************************************************************* */
/* constants **************************************************************** */
/* enums ******************************************************************** */
/* structures *************************************************************** */
/* types ******************************************************************** */
typedef void (*serial_rx_cb_t)(aux_mcu_message_t const*const msg);
/* public variables ********************************************************* */
/* public function  ********************************************************* */

/**
* @brief initialize main mcu uart communication peripheral
* @param[in] cb: pointer on function to call when we received a message from main mcu
*/
void serial_init(serial_rx_cb_t cb);
/**
* @brief
* @param[in] msg: pointer on message to send to main mcu. the msg value must
*                 be internally saved before this function return!
*/ 
void serial_send(aux_mcu_message_t const * const msg);
/**
* @brief blocking function waiting for a free space in fifo
*/
void serial_wait_tx_ready(void);

/**
* @brief Enable uart RX
*/
void serial_enable(void);

/**
* @brief Disable uart RX
*/
void serial_disable(void);
#endif /* SERIAL_20261120 */
