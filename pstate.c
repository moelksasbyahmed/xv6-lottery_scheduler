#include "pstate.h"
void pstate_init(struct pstate *ps) {
    for (int i = 0; i < NPROC; i++) {
        ps->inuse[i] = 0;      // Initialize all slots as not in use
        ps->tickets[i] = 0;   // Initialize ticket count to 0
        ps->pid[i] = -1;      // Initialize PIDs to -1 (indicating no process)
        ps->ticks[i] = 0;     // Initialize ticks to 0
    }
}