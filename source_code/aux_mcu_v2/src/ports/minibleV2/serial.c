/**
* @file serial
* @date 2026/12/10
* @author tanche
*
*
*/
#include <assert.h>
#include <stdbool.h>

#include "comms_main_mcu.h"
#include "zephyr/kernel.h"
#include "zephyr/logging/log.h"
#include "zephyr/sys/time_units.h"
#include <zephyr/drivers/uart.h>

#include "drivers/serial.h"

/* macros ******************************************************************* */
LOG_MODULE_REGISTER(uart, LOG_LEVEL_DBG);
/* constants **************************************************************** */
#define WBUFF_SIZE sizeof(aux_mcu_message_t)
/* types - struct - enum **************************************************** */
static const struct device *main_uart_device =
    DEVICE_DT_GET(DT_NODELABEL(uart1));
static uint8_t wbuff[2][WBUFF_SIZE] = {0};
static uint32_t wbuff_flipflop = 1;

enum TxState {
  TX_STATE_BUSY,
  TX_STATE_AVAILABLE,
};
//*! @note using mutex or futex if we want to multithread the app */
static volatile enum TxState tx_available = TX_STATE_BUSY;
/* private functions ******************************************************** */
static void main_uart_callback(const struct device *dev, struct uart_event *evt,
                               void *user_data);
static serial_rx_cb_t rx_cb = NULL;
/* private variables ******************************************************** */
/* public variables ********************************************************* */
/* extern functions ********************************************************* */
/* entry points ************************************************************* */

void serial_init(serial_rx_cb_t cb){
  int res = -1;
  rx_cb = cb;
  res = uart_callback_set(main_uart_device, main_uart_callback, NULL);
  __ASSERT(res == 0, "failed to set uart1 cb");
  wbuff_flipflop = 1;
  res = uart_rx_enable(main_uart_device, wbuff[0], WBUFF_SIZE, SYS_FOREVER_MS);
  __ASSERT(res == 0, "failed to init uart1 rx");
  tx_available = TX_STATE_AVAILABLE;
}

void serial_enable(void){
  int res = uart_rx_enable(main_uart_device, wbuff[wbuff_flipflop], WBUFF_SIZE, SYS_FOREVER_MS);
  __ASSERT(res == 0, "failed to enable uart1");
}

void serial_disable(void){
  int res = uart_rx_disable(main_uart_device);
  __ASSERT(res == 0, "failed to disable uart1");
}

void serial_wait_tx_ready(void){
  while(tx_available != TX_STATE_AVAILABLE);
}

void serial_send(aux_mcu_message_t const * const msg) {
  // @todo if uart_tx return value assert failed maybe we should enable this assert to
  // check if there is more than one send at a time ???
  // __ASSERT(tx_available == TX_STATE_AVAILABLE, "UART Tx Busy");
  tx_available = TX_STATE_BUSY;
  int res = uart_tx(main_uart_device, (uint8_t *)msg, sizeof(*msg), SYS_FOREVER_US);
  LOG_INF("MAIN UART Send");
  __ASSERT(res == 0, "uart1 failed to send data: %i", res);
}
/*******************************************************************************
*                       PRIVATE FUNCTIONS
*******************************************************************************/

/**
* @brief
* @param
* @return
*/
static void main_uart_callback(const struct device *dev, struct uart_event *evt,
                               void *user_data) {

  __ASSERT(dev == main_uart_device, "UART cb device err");

  switch (evt->type) {
  case UART_TX_DONE:
    tx_available = TX_STATE_AVAILABLE;
    LOG_DBG("tx done!");
    break;
  case UART_RX_BUF_REQUEST:
    // no overiding protection here
    uart_rx_buf_rsp(main_uart_device, wbuff[wbuff_flipflop], WBUFF_SIZE);
    wbuff_flipflop = !wbuff_flipflop;
    LOG_DBG("UART_RX_BUF_REQUEST");
    break;
  case UART_RX_RDY:
    LOG_DBG("UART_RX_RDY");
    rx_cb((aux_mcu_message_t const*const) evt->data.rx.buf);
    break;
  case UART_RX_BUF_RELEASED: //0x4
    wbuff_flipflop = 0;
    LOG_DBG("UART_RX_BUF_RELEASED");
    break;
  case UART_RX_DISABLED: //0x5
    LOG_DBG("UART_RX_DISABLED: %d", uart_err_check(dev));
    break;
  case UART_RX_STOPPED: //0x6
    LOG_DBG("UART_RX_STOPPED: %d", uart_err_check(dev));
    break;
  case UART_TX_ABORTED: // 0x1
  default:
    LOG_WRN("Evt not managed: %#x", evt->type);
    break;
  }
}
