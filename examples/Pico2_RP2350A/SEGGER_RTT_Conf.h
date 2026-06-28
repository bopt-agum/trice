// SPDX-License-Identifier: MIT

#ifndef SEGGER_RTT_CONF_H
#define SEGGER_RTT_CONF_H

// Keep the RTT buffer size aligned with TRICE_BUFFER_SIZE_UP.
#ifndef BUFFER_SIZE_UP
#define BUFFER_SIZE_UP 2048
#endif

#ifndef BUFFER_SIZE_DOWN
#define BUFFER_SIZE_DOWN 0
#endif

#ifndef SEGGER_RTT_MAX_NUM_UP_BUFFERS
#define SEGGER_RTT_MAX_NUM_UP_BUFFERS 1
#endif

#ifndef SEGGER_RTT_MAX_NUM_DOWN_BUFFERS
#define SEGGER_RTT_MAX_NUM_DOWN_BUFFERS 1
#endif

#endif
