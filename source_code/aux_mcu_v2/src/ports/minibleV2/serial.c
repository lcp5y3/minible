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
LOG_MODULE_REGISTER(uart, LOG_LEVEL_WRN);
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
  assert(cb != NULL);
  const struct uart_config cfg = {
    .baudrate = 1000000,
    .data_bits = UART_CFG_DATA_BITS_8,
    .parity = UART_CFG_PARITY_NONE,
    .stop_bits= UART_CFG_STOP_BITS_1,
    .flow_ctrl = UART_CFG_FLOW_CTRL_NONE,
  };
  int res = uart_configure(main_uart_device, &cfg);
  // LOG_ERR("uart conf: %d", res);
  __ASSERT(res == 0, "failed to configure uart");
  res = uart_callback_set(main_uart_device, main_uart_callback, NULL);
  __ASSERT(res == 0, "failed to set uart1 cb");
  res = uart_rx_enable(main_uart_device, wbuff[0], WBUFF_SIZE, SYS_FOREVER_US);
  __ASSERT(res == 0, "failed to init uart1 rx");
  LOG_DBG("Main MCU Uart Init!");
  rx_cb = cb;
  tx_available = TX_STATE_AVAILABLE;
}

void serial_enable(void){
  int res = uart_rx_enable(main_uart_device, wbuff[wbuff_flipflop], WBUFF_SIZE, SYS_FOREVER_US);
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
  (void)user_data;

  switch (evt->type) {
  case UART_TX_DONE:
    tx_available = TX_STATE_AVAILABLE;
    LOG_DBG("tx done!");
    break;
  case UART_RX_BUF_REQUEST:
    uart_rx_buf_rsp(main_uart_device, wbuff[wbuff_flipflop], WBUFF_SIZE);
    wbuff_flipflop = !wbuff_flipflop;
    LOG_DBG("rx buf req!");
    break;
  case UART_RX_RDY:
  {
    LOG_DBG("rcv msg from main!");
    aux_mcu_message_t const * const msg = (aux_mcu_message_t *) &wbuff[wbuff_flipflop];
    rx_cb(msg);
  }
    break;
  case UART_RX_BUF_RELEASED: //0x4
    wbuff_flipflop = 0;
    break;
  case UART_RX_DISABLED: //0x5
    LOG_ERR("Uart RX disable: %d", uart_err_check(dev));
    break;
  case UART_RX_STOPPED: //0x6
    LOG_ERR("UART RX stopped: %d", uart_err_check(dev));
    break;
  case UART_TX_ABORTED: // 0x1
  default:
    LOG_WRN("Evt not managed: %#x", evt->type);
    break;
  }
}
