/* Frankenstein (fx-CG50): the CG100 OS strings CG100+ reads from flash, by
   their OS 02.20 address (osnames.c) */
#pragma once
#include <stdint.h>

/* The string at addr in the CG100's OS, or "?" if it is not in the table */
char const *os_name50(uint32_t addr);
