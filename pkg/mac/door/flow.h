// Two stacks on one thread.
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct RgTwo {
    void *first, *second; // where each of them stopped
    void (*work)(void *);
    void *arg;
    bool on_second, sleeps;
} RgTwo;
bool rg_two_open(RgTwo *t);                                 // Takes the lower half of the stack of this thread. False if it cannot.
bool rg_two_run(RgTwo *t, void (*work)(void *), void *arg); // On the second stack. False if `work` sleeps.
bool rg_two_wake(RgTwo *t);                                 // Goes on with it. False if it sleeps again.
void rg_two_sleep(RgTwo *t);                                // In `work`: back to the first stack.

extern RgTwo rg_two;        // the one of `rg_mac_go_on`
extern int64_t rg_two_naps; // how often it slept
