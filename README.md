# 🔘 Button Input Using Polling — Embedded C

A simple example that demonstrates reading a push button using polling in Embedded C and controlling an LED based on the button state. The CPU continuously checks the button status inside an infinite loop and updates the LED accordingly.

- Button pressed → LED ON  
- Button released → LED OFF

---

## Project Overview

This project is intended for beginners who want to learn:
- Basic GPIO input/output
- Bitwise operations
- Polling mechanism in embedded systems

Polling is a technique where the microcontroller repeatedly checks the status of an input pin (button) instead of waiting for an interrupt. It is simple to implement but not power-efficient.

---

## Hardware Requirements

- Microcontroller (generic concept; code is plain C and can be adapted to Arduino, STM32, AVR, 8051, etc.)
- Push button
- LED
- 220Ω resistor (for LED)
- Pull-up resistor (e.g., 10kΩ) if MCU doesn't provide internal pull-ups
- Breadboard & jumper wires

---

## Assumptions & Pin Mapping

- Button connected to PIN 0 (active LOW)
  - Pressed → 0
  - Released → 1
- LED connected to PIN 1

If using a real MCU, map `BUTTON_PIN` and `LED_PIN` to the correct hardware pin numbers or port bits for your platform.

---

## Wiring (conceptual)

- LED anode → MCU PIN 1 (via 220Ω resistor)  
- LED cathode → GND
- One side of the button → MCU PIN 0
- Other side of the button → GND
- Add pull-up:
  - If using external pull-up: connect PIN 0 to VCC via a 10kΩ resistor
  - Or enable the MCU internal pull-up for PIN 0 (if available)

Because the button is active LOW, pressing it connects PIN 0 to GND.

---

## Embedded C Example

The following is a minimal, platform-agnostic example using dummy GPIO registers for clarity. Adapt register names and initialization to your target MCU.

```c
#include <stdint.h>

/* Pin definitions */
#define BUTTON_PIN  0
#define LED_PIN     1

/* Dummy GPIO registers (for understanding) */
volatile uint32_t GPIO_DIR;
volatile uint32_t GPIO_IN;
volatile uint32_t GPIO_OUT;

int main(void)
{
    /* Configure LED pin as output */
    GPIO_DIR |= (1 << LED_PIN);

    /* Configure Button pin as input */
    GPIO_DIR &= ~(1 << BUTTON_PIN);

    while (1)
    {
        /* Poll button state */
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
```

---

## How it works (short)

- GPIO_DIR configures pin direction (input/output)
- GPIO_IN reads the button state
- GPIO_OUT controls the LED output
- The CPU loops forever and checks the button pin state (polling)
- If the button reads LOW (pressed), the LED bit is set; otherwise it is cleared

---

## Limitations of Polling

- CPU is always busy checking the input → not power efficient
- Not suitable for complex real-time systems or when the MCU must perform many tasks
- Button noise (bounce) may cause multiple transitions; software debounce is required in practical systems

---

## Improvements & Next Steps

- Add software debounce (simple delay or state-machine filter)
- Use interrupt-driven input for lower CPU usage and better responsiveness
- Port example to specific platforms:
  - Arduino (digitalRead/digitalWrite or direct port manipulation)
  - STM32 (HAL or direct register programming)
  - AVR / 8051
- Add multi-button support and edge detection
- Add low-power modes and wake-on-button

---

## Example: Simple Software Debounce (concept)

A common debounce approach is to sample the input and require it to be stable for N consecutive reads (with short delays) before accepting a state change. Implement platform-appropriate delay/timer functions for production use.

---

## Build & Run

1. Adapt the GPIO register names and pin definitions to your MCU (for example, use `PORTx`, `DDRx`, `PINx` on AVR).
2. Compile with your toolchain (e.g., avr-gcc, arm-none-eabi-gcc, platform SDK).
3. Flash the compiled binary to your target MCU.
4. Power up the circuit and verify LED responds to button presses.

---

## Author

Jenna  
Embedded Systems & LabVIEW Enthusiast

---

## License

MIT — adapt and reuse freely. Include attribution if sharing.
