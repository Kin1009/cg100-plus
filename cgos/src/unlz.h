/* V200SIZE: n packed bytes of a part to out; how many they are there (unlz.S). The byte behind them is looked at too: it may be anything, but must be there */
#pragma once
#include <stdint.h>
int unlz(uint8_t *out, uint8_t const *z, int n);
