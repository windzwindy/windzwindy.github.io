#include "led8.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

static volatile int keep_running = 1;

void signal_handler(int sig) {
    (void)sig;
    keep_running = 0;
}

int main(void) {
    port_device_t *gph2_device = NULL;
    port_device_t *gph3_device = NULL;
    
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    gph2_device = open_port_device(GPH2_BASE);
    if (!gph2_device) {
        fprintf(stderr, "Failed to open GPH2 device\n");
        return EXIT_FAILURE;
    }
    
    gph3_device = open_port_device(GPH3_BASE);
    if (!gph3_device) {
        fprintf(stderr, "Failed to open GPH3 device\n");
        close_port_device(gph2_device);
        free_port_device(gph2_device);
        return EXIT_FAILURE;
    }
    
    uint8_t led_sequence[] = {0x05, 0x0A, 0x14, 0x28, 0x50, 0xA0};
    int sequence_length = sizeof(led_sequence) / sizeof(led_sequence[0]);
    
    printf("LED sequence started. Press Ctrl+C to stop.\n");
    printf("Sequence: 13 -> 24 -> 35 -> 46 -> 57 -> 68\n");
    
    while (keep_running) {
        for (int i = 0; i < sequence_length && keep_running; i++) {
            uint8_t led_bits = led_sequence[i];
            uint8_t gph2_bits = led_bits & 0x0F;
            uint8_t gph3_bits = (led_bits >> 4) & 0x0F;
            
            port_write(gph2_device, ~gph2_bits & 0x0F);
            port_write(gph3_device, ~gph3_bits & 0x0F);
            
            usleep(300000);
        }
    }
    
    port_write(gph2_device, 0x0F);
    port_write(gph3_device, 0x0F);
    
    close_port_device(gph2_device);
    free_port_device(gph2_device);
    close_port_device(gph3_device);
    free_port_device(gph3_device);
    
    printf("\nLED sequence stopped.\n");
    
    return EXIT_SUCCESS;
}
