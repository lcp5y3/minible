#ifndef LOG_20261222
#define LOG_20261222

/**
* @file log
* @date 2026/12/22
* @author tanche
*
*/

/* macros ******************************************************************* */
#ifdef DEBUG_LOG_DISABLED
  #define LOG_INIT()
  #define LOG(msg, ...)
#else
  #include "SEGGER_RTT.h"

  #define LOG_INIT() SEGGER_RTT_Init()
  #define LOG(msg, ...) SEGGER_RTT_printf(0, msg "\n", ##__VA_ARGS__)
#endif
/* constants **************************************************************** */
/* enums ******************************************************************** */
/* structures *************************************************************** */
/* types ******************************************************************** */
/* public variables ********************************************************* */
/* public function  ********************************************************* */

/**
* @brief
* @param
* @return
*/
#endif /* LOG_20261222 */

