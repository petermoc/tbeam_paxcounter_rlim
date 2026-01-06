#pragma once
#include <stdint.h>

void rssi_init_index_from_cfg();
void cycle_rssi_limit();

extern const int8_t  rssi_levels[];
extern const uint8_t rssi_levels_count;
extern uint8_t       pax_rssi_index;
