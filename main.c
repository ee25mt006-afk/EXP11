#include <stdint.h>
#include "tm4c123gh6pm.h"

void UART_setup(void);
void UART_send(uint8_t data);

int main(void)
{
    UART_setup();

    volatile int delay;

    while(1)
    {
        UART_send(0x55);

        for(delay = 0; delay < 200000; delay++);

        UART_send(0xAA);

        for(delay = 0; delay < 200000; delay++);
    }
}

void UART_setup(void)
{
    SYSCTL_RCGCUART_R |= (1<<0);
    SYSCTL_RCGCGPIO_R |= (1<<0);
    while((SYSCTL_PRGPIO_R & 0x01) == 0);

    GPIO_PORTA_AFSEL_R |= (1<<0) | (1<<1);
    GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & 0xFFFFFF00) | 0x00000011;
    GPIO_PORTA_DEN_R |= (1<<0) | (1<<1);

    UART0_CTL_R &= ~(1<<0);

    UART0_IBRD_R = 104;
    UART0_FBRD_R = 11;

    UART0_LCRH_R = (0x3 << 5);
    UART0_CC_R = 0x0;

    UART0_CTL_R |= (1<<0) | (1<<8) | (1<<9);
}

void UART_send(uint8_t data)
{
    while(UART0_FR_R & (1<<5));
    UART0_DR_R = data;
}

