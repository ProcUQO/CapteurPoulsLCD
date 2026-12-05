#ifndef MENU_H
#define MENU_H

#include <stdbool.h>
#include <stdint.h>

void menu_init(void);
void menu_update(uint32_t temps_ms);
bool menu_zigbee_actif(void);
bool menu_leds_actives(void);

#endif
