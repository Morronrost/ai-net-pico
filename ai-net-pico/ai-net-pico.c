#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pio.h"

#include "read.pio.h"

#define AINET_IN 3




int main()
{
    stdio_init_all();

    PIO pio = pio0;
    uint sm = 0;

    uint offset = pio_add_program(pio, &read_program);
    pio_sm_config c = read_program_get_default_config(offset);

    sm_config_set_in_pins(&c, AINET_IN);
    pio_gpio_init(pio, AINET_IN);

    gpio_pull_down(AINET_IN);
    pio_sm_set_consecutive_pindirs(pio, sm, AINET_IN, 1, false);
    sm_config_set_clkdiv(&c, 125.0f);

    pio_sm_init(pio, sm, offset, &c);
    pio_sm_set_jmp_pin(pio, sm, AINET_IN);

    pio_sm_set_enabled(pio, sm, true);
    uint8_t byte = 0;
    int count = 0;
    int bytes = 0;
    while(true) {

        if(!pio_sm_is_rx_fifo_empty(pio, sm)) {
            uint32_t raw = pio_sm_get(pio, sm);
            int bit = raw - 7;
            if (raw == 5) {
                printf("\nSOF ");
                byte = 0;
                count = 0;
                bytes = 0;
            }
            else {
                if (bit == 0 || bit == 1){
                    byte = (byte << 1) | bit;
                    count++;
                }
                if (count == 8) {
                    printf("%02X ", byte);
                    byte = 0;
                    count = 0;
                    bytes++;
                }
                
            }
            
        }
    };
}
