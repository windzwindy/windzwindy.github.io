#include "led8.h"
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>

#define MAP_SIZE 4096
#define MAP_MASK (MAP_SIZE - 1)

port_device_t* open_port_device(uint32_t port_address) {
    port_device_t *device = (port_device_t*)malloc(sizeof(port_device_t));
    if (!device) {
        perror("Failed to allocate memory for device");
        return NULL;
    }
    
    device->port_address = port_address;
    device->fd = open("/dev/mem", O_RDWR | O_SYNC);
    
    if (device->fd == -1) {
        perror("Failed to open /dev/mem");
        free(device);
        return NULL;
    }
    
    device->map_base = mmap(0, MAP_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, 
                           device->fd, port_address & ~MAP_MASK);
    
    if (device->map_base == MAP_FAILED) {
        perror("Failed to mmap");
        close(device->fd);
        free(device);
        return NULL;
    }
    
    return device;
}

void port_write(port_device_t *device, uint32_t value) {
    if (!device || !device->map_base) {
        fprintf(stderr, "Invalid device\n");
        return;
    }
    
    void *virt_addr = device->map_base + (device->port_address & MAP_MASK);
    *((uint32_t*)virt_addr) = value;
}

void close_port_device(port_device_t *device) {
    if (!device) {
        return;
    }
    
    if (device->map_base != NULL && device->map_base != MAP_FAILED) {
        munmap(device->map_base, MAP_SIZE);
    }
    
    if (device->fd != -1) {
        close(device->fd);
    }
}

void free_port_device(port_device_t *device) {
    if (device) {
        free(device);
    }
}
