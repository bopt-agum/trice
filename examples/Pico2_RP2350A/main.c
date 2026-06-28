// SPDX-License-Identifier: MIT

//! \file main.c
//! \brief Pico 2 (RP2350A) Trice demo using direct RTT output.

#include "pico/stdlib.h"
#include "trice.h"

int main(void) {
    stdio_init_all();
    // Trice must be initialized early so RTT logging is available before the main loop starts.
    TriceInit();

    TRice(iD(16205), "msg:Pico 2 RP2350A Trice example started\n");
    uint32_t counter = 0;
    for (;;) {
        TRice(iD(15936), "dbg:heartbeat=%u\n", counter++);
        sleep_ms(1000);
    }
}
