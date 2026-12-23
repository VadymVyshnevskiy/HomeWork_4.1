#ifndef PROTOCOL_H
#define PROTOCOL_H

/* Shared by both boards: UART 8N1, one byte per button press */
#define LINK_BAUDRATE 115200U
#define CMD_TOGGLE_LED 'T' /* "change the state of your LED" */

#endif
