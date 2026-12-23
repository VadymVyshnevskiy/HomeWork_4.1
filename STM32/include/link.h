#ifndef LINK_H
#define LINK_H

#include <stdbool.h>
#include <stdint.h>

void link_init(void);

void link_send(uint8_t byte);

/* Never waits; returns true if a byte has arrived */
bool link_receive(uint8_t *byte);

#endif
