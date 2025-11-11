#ifndef LED8_H
#define LED8_H

#include <stdint.h>

#define GPH2_BASE 0x56000070
#define GPH3_BASE 0x56000074

typedef struct {
    int fd;
    void *map_base;
    uint32_t port_address;
} port_device_t;

port_device_t* open_port_device(uint32_t port_address);
void port_write(port_device_t *device, uint32_t value);
void close_port_device(port_device_t *device);
void free_port_device(port_device_t *device);

#endif
