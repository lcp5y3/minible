#ifndef LOG_20261221
#define LOG_20261221

/**
* @file log
* @date 2026/12/21
* @author tanche
*
*/

#include <zephyr/logging/log.h>
/* macros ******************************************************************* */
#ifdef DEBUG_LOG_DISABLED
#define LOG(msg, ...)
#else
#define LOG(msg, ...) LOG_RAW(msg "\n", ##__VA_ARGS__)
#endif

#endif /* LOG_20261221 */

