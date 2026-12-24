/* System > Version > TOOLS > CG100+ Update: only where CG100+ is in its own part of the flash (the last 5 MB, flash5/).
   Everywhere else the row isn't there and nothing here can be reached. */
#pragma once
#include "os.h"
bool cgu_here(void);                /* this calculator's OS image has the updater */
os_next_t cgu_page(void);
extern bool cgu_go;                 /* an update was started: leave CG100+, the launcher does it */
void cgu_leave(void);               /* after cg_quit(): the note for the launcher */
