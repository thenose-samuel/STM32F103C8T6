#include <inttypes.h>
#include <stdbool.h>

#define BIT(x) (1UL << (x))
#define PIN(bank, num) ((((bank) - 'A') << 8) | (num))
#define PINNO(pin) (pin & 255)
#define PINBANK(pin) (pin >> 8)
#define GPIOAEN (1U << 2)
#define GPIOBEN (1U << 3)
#define GPIOCEN (1U << 4)
#define GPIO(bank) ((struct gpio *) (0x40010800 + 0x400 * (bank)))


#define GPIOA ((struct gpio *) 0x40010800) // GPIO Port A

#define RCC ((struct rcc *) 0x40021000) // RCC address

// #define APB2 ((struct APB2 *) (0x40021000 + 0x18)) // APB2 peripheral clock enable register (RCC_APB2ENR)

struct gpio {
	volatile uint32_t CRL, CRH, IDR, ODR, BSRR, BRR, LCKR;
};

struct rcc {
	volatile uint32_t CR;
	volatile uint32_t CFGR;
	volatile uint32_t CIR;
	volatile uint32_t APB2RSTR;
	volatile uint32_t APB1RSTR;
	volatile uint32_t AHBENR;
	volatile uint32_t APB2;
	volatile uint32_t APB1ENR;
	volatile uint32_t BDRC;
	volatile uint32_t CSR;
};



enum { 
	GPIO_MODE_INPUT = 0x04,
	GPIO_MODE_OUTPUT = 0x02
};

static inline void gpio_set_mode_low(uint16_t pin, uint8_t mode) {
	struct gpio *gpio = GPIO(PINBANK(pin));
	int n = PINNO(pin);
	// if (n >= 8) { return; }
	gpio->CRL &= ~(0xF << (n * 4)); // Clear existing setting for this register
	gpio->CRL |= (mode & 0xF) << (n * 4); // Set new mode
}

static inline void gpio_set_mode_high(uint16_t pin, uint8_t mode) {
	struct gpio *gpio = GPIO(PINBANK(pin));
	int n = PINNO(pin);
	// if(n < 8) { return; }
	gpio->CRH &= ~(0xF << ((n - 8) * 4));
	gpio->CRH |= (mode & 0xF) << ((n - 8) * 4);
}

static inline void gpio_write(uint16_t pin, bool val) {
	struct gpio *gpio = GPIO(PINBANK(pin));
	gpio->BSRR = (1U << PINNO(pin)) << (val ? 0 : 16);
}

static inline void spin(volatile uint32_t count) {
	while (count--) (void) 0;
}


/** 
 * Blinky program for STM32F103C8T6
 * 
 * Reference: https://github.com/cpq/bare-metal-programming-guide
 */
int main() {
	uint16_t led = PIN('C', 13);
	RCC->APB2 |= GPIOCEN;
	gpio_set_mode_high(led, GPIO_MODE_OUTPUT);
	for (;;) {
		gpio_write(led, false);
		spin(99999);
		gpio_write(led, true);
		spin(99999);
	}
	return 0;
}


__attribute__((naked, noreturn)) void _reset(void) {
	extern long _sbss, _ebss, _sdata, _edata, _sidata;
	for (long *dst = &_sbss; dst < &_ebss; dst++) *dst = 0;
	for (long *dst = &_sdata, *src = &_sidata; dst < &_edata;) *dst++ = *src++;
	main(); 
	for (;;) (void) 0;
}

extern void _estack(void);

__attribute__((section(".vectors"))) void (*const tab[13 + 59]) (void) = { _estack, _reset };