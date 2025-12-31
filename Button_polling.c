#include <stdint.h>

/* Define pin numbers */
#define BUTTON_PIN  0
#define LED_PIN     1

/* Dummy GPIO registers (for understanding) */
volatile uint32_t GPIO_DIR;   // Direction register
volatile uint32_t GPIO_IN;    // Input register
volatile uint32_t GPIO_OUT;   // Output register

int main(void)
{
    /* Configure LED pin as output */
    GPIO_DIR |= (1 << LED_PIN);

    /* Configure Button pin as input */
    GPIO_DIR &= ~(1 << BUTTON_PIN);

    while (1)
    {
        /* Check button state (polling) */
        if ((GPIO_IN & (1 << BUTTON_PIN)) == 0)
        {
            /* Button pressed → LED ON */
            GPIO_OUT |= (1 << LED_PIN);
        }
        else
        {
            /* Button released → LED OFF */
            GPIO_OUT &= ~(1 << LED_PIN);
        }
    }
}
