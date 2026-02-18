#ifndef SERIAL_H
#define SERIAL_H

#define PORT 0x3f8 // COM1

// Init the port
int serial_init(void);

// Read from the port
int serial_received(void);
char serial_read(void);

// Write to a port
int is_transmit_empty(void);
void serial_write(char);

// Write a string to the port (loop)
void serial_print(const char *);

#endif
