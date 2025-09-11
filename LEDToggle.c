/* Using the STM32F103 nucleo board Toggling the onboard LED connected on
 * PA5, refered to datasheet and reference manual for exact register addresses
 */

#define RCC_BASE 		(0x40021000UL)
#define APB2_OFFSET 	(0x18UL)
#define RCC_APB2_EN 	(*(volatile unsigned int *)(RCC_BASE + APB2_OFFSET))

#define GPIOA_BASE 		(0x40010800UL)

#define DIR_OFFSET		(0x00UL)
#define GPIOA_DIR 		(*(volatile unsigned int *)(GPIOA_BASE + DIR_OFFSET))
//To set PIN as output pin

#define ODR_OFFSET		(0x0CUL)
#define GPIOA_ODR (*(volatile unsigned int *)(GPIOA_BASE + ODR_OFFSET))
//To write data to pin

int main(void)
{
    // 1. Enable clock for GPIOA (bit 2 in RCC _ APB2ENR)
	RCC_APB2_EN |= (1U << 2);

    // 2. Configure PA5 as General purpose output push-pull, 2 MHz
    // Each pin has 4 bits in CRL (for pins 0–7). PA5 is bits [23:20].
	GPIOA_DIR &= ~(1U << 20);
	GPIOA_DIR |= (1U << 21);
	GPIOA_DIR &= ~(1U << 22);
	GPIOA_DIR &= ~(1U << 23);

//	GPIOA_DIR &= ~(0xF << 20);
//	GPIOA_DIR |= (0x3 << 20);



    while (1)
    {
        // LED ON PIN5
    	GPIOA_ODR |= (1U << 5);
    	for(int i=0; i<100000; i++){}

        // LED OFF
    	GPIOA_ODR &= ~(1U << 5);
        for(int i=0; i<100000; i++){}
    }
}

