// 주소 정의를 해주어야 함.

#define GPIOC_BASE	0x40020800UL
#define RCC_BASE	0x40023800UL


// GPIO Register Offset
#define GPIO_MODER_OFFSET	0x00UL
#define GPIO_OTYPER_OFFSET	0x04UL
#define GPIO_OSPEEDR_OFFSET		0x08UL
#define GPIO_PUPDR_OFFSET		0x0cUL
#define GPIO_IDR_OFFSET			0x10UL
#define GPIO_ODR_OFFSET			0x14UL

// RCC Register Offset
#define RCC_AHB1ENR_OFFSET		0x30UL

// Register 주소 정의 (포인터로 캐스팅)
#define RCC_AHB1ENR		(*((volatile uint32_t *)(RCC_BASE + RCC_AHB1ENR_OFFSET)))

#define GPIOC_MODER		(*((volatile uint32_t *)(GPIOC_BASE + GPIO_MODER_OFFSET)))

#define GPIOC_OTYPER	(*((volatile uint32_t *)(GPIOC_BASE + GPIO_OTYPER_OFFSET)))
#define GPIOC_OSPEEDR	(*((volatile uint32_t *)(GPIOC_BASE + GPIO_OSPEEDR_OFFSET)))
#define GPIO_PUPDR		(*((volatile uint32_t *)(GPIOC_BASE + GPIO_PUPDR_OFFSET)))
#define GPIO_IDR		(*((volatile uint32_t *)(GPIOC_BASE + GPIO_IDR_OFFSET)))
#define GPIO_ODR		(*((volatile uint32_t *)(GPIOC_BASE + GPIO_ODR_OFFSET)))
