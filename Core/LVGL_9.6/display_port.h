#ifndef DISPLAY_PORT_H
#define DISPLAY_PORT_H
#include <stdint.h>
void display_port_init(void);
void display_key_release(unsigned key, uint32_t held, uint32_t now);
#endif
