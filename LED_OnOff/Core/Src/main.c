#include "stm32f767xx.h"  // CMSIS 디바이스 헤더

uint8_t Test = 0;

int main(void)
{
    // 1) GPIOC 클럭 활성화
    RCC->AHB1ENR |= 0x00000004;    // GPIOCEN

    // 2) PC6을 General-purpose output 모드로 설정 (MODER6[1:0] = 01)
    GPIOC->MODER  &= ~0x00003000;  // clear bits 13:12
    GPIOC->MODER  |=  0x00001000;  // set bit 12

    // 3) PC6 중간 속도 설정 (OSPEEDR6[1:0] = 01)
    GPIOC->OSPEEDR &= ~0x00003000;  // clear bits 13:12
    GPIOC->OSPEEDR |=  0x00001000;  // set bit 12

    while (1)
    {
        if (Test == 1)
        {
            // 출력 1 → LED OFF
            GPIOC->ODR |=  0x00000040; // set bit 6
        }
        else
        {
            // 출력 0 → LED ON
            GPIOC->ODR &= ~0x00000040; // clear bit 6
        }
    }
}
