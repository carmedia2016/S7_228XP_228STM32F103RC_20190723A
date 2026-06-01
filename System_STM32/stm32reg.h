



#ifndef _STM32REG_H_
#define _STM32REG_H_




#include "system_stm32.h"
#include "cortexm3reg.h"



#define TIM2_CR1                     (*(volatile u16*)0x40000000)
#define TIM2_CR2                     (*(volatile u16*)0x40000004)
#define TIM2_SMCR                    (*(volatile u16*)0x40000008)
#define TIM2_DIER                    (*(volatile u16*)0x4000000c)
#define TIM2_SR                      (*(volatile u16*)0x40000010)
#define TIM2_EGR                     (*(volatile u16*)0x40000014)
#define TIM2_CCMR1                   (*(volatile u16*)0x40000018)
#define TIM2_CCMR2                   (*(volatile u16*)0x4000001c)
#define TIM2_CCER                    (*(volatile u16*)0x40000020)
#define TIM2_CNT                     (*(volatile u16*)0x40000024)
#define TIM2_PSC                     (*(volatile u16*)0x40000028)
#define TIM2_ARR                     (*(volatile u16*)0x4000002c)
#define TIM2_CCR1                    (*(volatile u16*)0x40000034)
#define TIM2_CCR2                    (*(volatile u16*)0x40000038)
#define TIM2_CCR3                    (*(volatile u16*)0x4000003c)
#define TIM2_CCR4                    (*(volatile u16*)0x40000040)
#define TIM2_DCR                     (*(volatile u16*)0x40000048)
#define TIM2_DMAR                    (*(volatile u16*)0x4000004c)


#define TIM3_CR1                     (*(volatile u16*)0x40000400)
#define TIM3_CR2                     (*(volatile u16*)0x40000404)
#define TIM3_SMCR                    (*(volatile u16*)0x40000408)
#define TIM3_DIER                    (*(volatile u16*)0x4000040c)
#define TIM3_SR                      (*(volatile u16*)0x40000410)
#define TIM3_EGR                     (*(volatile u16*)0x40000414)
#define TIM3_CCMR1                   (*(volatile u16*)0x40000418)
#define TIM3_CCMR2                   (*(volatile u16*)0x4000041c)
#define TIM3_CCER                    (*(volatile u16*)0x40000420)
#define TIM3_CNT                     (*(volatile u16*)0x40000424)
#define TIM3_PSC                     (*(volatile u16*)0x40000428)
#define TIM3_ARR                     (*(volatile u16*)0x4000042c)
#define TIM3_CCR1                    (*(volatile u16*)0x40000434)
#define TIM3_CCR2                    (*(volatile u16*)0x40000438)
#define TIM3_CCR3                    (*(volatile u16*)0x4000043c)
#define TIM3_CCR4                    (*(volatile u16*)0x40000440)
#define TIM3_DCR                     (*(volatile u16*)0x40000448)
#define TIM3_DMAR                    (*(volatile u16*)0x4000044c)


#define TIM4_CR1                     (*(volatile u16*)0x40000800)
#define TIM4_CR2                     (*(volatile u16*)0x40000804)
#define TIM4_SMCR                    (*(volatile u16*)0x40000808)
#define TIM4_DIER                    (*(volatile u16*)0x4000080c)
#define TIM4_SR                      (*(volatile u16*)0x40000810)
#define TIM4_EGR                     (*(volatile u16*)0x40000814)
#define TIM4_CCMR1                   (*(volatile u16*)0x40000818)
#define TIM4_CCMR2                   (*(volatile u16*)0x4000081c)
#define TIM4_CCER                    (*(volatile u16*)0x40000820)
#define TIM4_CNT                     (*(volatile u16*)0x40000824)
#define TIM4_PSC                     (*(volatile u16*)0x40000828)
#define TIM4_ARR                     (*(volatile u16*)0x4000082c)
#define TIM4_CCR1                    (*(volatile u16*)0x40000834)
#define TIM4_CCR2                    (*(volatile u16*)0x40000838)
#define TIM4_CCR3                    (*(volatile u16*)0x4000083c)
#define TIM4_CCR4                    (*(volatile u16*)0x40000840)
#define TIM4_DCR                     (*(volatile u16*)0x40000848)
#define TIM4_DMAR                    (*(volatile u16*)0x4000084c)







/*
#define USART2_SR                     (*(volatile u32*)0x40004400)
#define USART2_DR                     (*(volatile u32*)0x40004404)
#define USART2_BRR                    (*(volatile u32*)0x40004408)
#define USART2_CR1                    (*(volatile u32*)0x4000440c)
#define USART2_CR2                    (*(volatile u32*)0x40004410)
#define USART2_CR3                    (*(volatile u32*)0x40004414)
#define USART2_GTPR                   (*(volatile u32*)0x40004418)
*/







#define GPIOA_CRL                     (*(volatile u32*)0x40010800)
#define GPIOA_CRH                     (*(volatile u32*)0x40010804)
#define GPIOA_IDR                     (*(volatile u32*)0x40010808)
#define GPIOA_ODR                     (*(volatile u32*)0x4001080c)
#define GPIOA_BSRR                    (*(volatile u32*)0x40010810)
#define GPIOA_BRR                     (*(volatile u32*)0x40010814)
#define GPIOA_LCKR                    (*(volatile u32*)0x40010818)


#define GPIOB_CRL                     (*(volatile u32*)0x40010c00)
#define GPIOB_CRH                     (*(volatile u32*)0x40010c04)
#define GPIOB_IDR                     (*(volatile u32*)0x40010c08)
#define GPIOB_ODR                     (*(volatile u32*)0x40010c0c)
#define GPIOB_BSRR                    (*(volatile u32*)0x40010c10)
#define GPIOB_BRR                     (*(volatile u32*)0x40010c14)
#define GPIOB_LCKR                    (*(volatile u32*)0x40010c18)


#define GPIOC_CRL                     (*(volatile u32*)0x40011000)
#define GPIOC_CRH                     (*(volatile u32*)0x40011004)
#define GPIOC_IDR                     (*(volatile u32*)0x40011008)
#define GPIOC_ODR                     (*(volatile u32*)0x4001100c)
#define GPIOC_BSRR                    (*(volatile u32*)0x40011010)
#define GPIOC_BRR                     (*(volatile u32*)0x40011014)
#define GPIOC_LCKR                    (*(volatile u32*)0x40011018)


#define GPIOD_CRL                     (*(volatile u32*)0x40011400)
#define GPIOD_CRH                     (*(volatile u32*)0x40011404)
#define GPIOD_IDR                     (*(volatile u32*)0x40011408)
#define GPIOD_ODR                     (*(volatile u32*)0x4001140c)
#define GPIOD_BSRR                    (*(volatile u32*)0x40011410)
#define GPIOD_BRR                     (*(volatile u32*)0x40011414)
#define GPIOD_LCKR                    (*(volatile u32*)0x40011418)

#define GPIOE_CRL                     (*(volatile u32*)0x40011800)
#define GPIOE_CRH                     (*(volatile u32*)0x40011804)
#define GPIOE_IDR                     (*(volatile u32*)0x40011808)
#define GPIOE_ODR                     (*(volatile u32*)0x4001180c)
#define GPIOE_BSRR                    (*(volatile u32*)0x40011810)
#define GPIOE_BRR                     (*(volatile u32*)0x40011814)
#define GPIOE_LCKR                    (*(volatile u32*)0x40011818)


#define GPIOF_CRL                     (*(volatile u32*)0x40011c00)
#define GPIOF_CRH                     (*(volatile u32*)0x40011c04)
#define GPIOF_IDR                     (*(volatile u32*)0x40011c08)
#define GPIOF_ODR                     (*(volatile u32*)0x40011c0c)
#define GPIOF_BSRR                    (*(volatile u32*)0x40011c10)
#define GPIOF_BRR                     (*(volatile u32*)0x40011c14)
#define GPIOF_LCKR                    (*(volatile u32*)0x40011c18)


#define GPIOG_CRL                     (*(volatile u32*)0x40012000)
#define GPIOG_CRH                     (*(volatile u32*)0x40012004)
#define GPIOG_IDR                     (*(volatile u32*)0x40012008)
#define GPIOG_ODR                     (*(volatile u32*)0x4001200c)
#define GPIOG_BSRR                    (*(volatile u32*)0x40012010)
#define GPIOG_BRR                     (*(volatile u32*)0x40012014)
#define GPIOG_LCKR                    (*(volatile u32*)0x40012018)




#define USART1_SR                     (*(volatile u32*)0x40013800)
#define USART1_DR                     (*(volatile u32*)0x40013804)
#define USART1_BRR                    (*(volatile u32*)0x40013808)
#define USART1_CR1                    (*(volatile u32*)0x4001380c)
#define USART1_CR2                    (*(volatile u32*)0x40013810)
#define USART1_CR3                    (*(volatile u32*)0x40013814)
#define USART1_GTPR                   (*(volatile u32*)0x40013818)









#define EXTI_IMR                      (*(volatile u32*)0x40010400)
#define EXTI_EMR                      (*(volatile u32*)0x40010404)
#define EXTI_RTSR                     (*(volatile u32*)0x40010408)
#define EXTI_FTSR                     (*(volatile u32*)0x4001040c)
#define EXTI_SWIER                    (*(volatile u32*)0x40010410)
#define EXTI_PR                       (*(volatile u32*)0x40010414)







#define AFIO_EVCR                     (*(volatile u32*)0x40010000)
#define AFIO_MAPR                     (*(volatile u32*)0x40010004)
                  
#define AFIO_EXTICR                   ((volatile u32*)0x40010008)








#define RCC_CR                         (*(volatile u32*)0x40021000)
#define RCC_CFGR                       (*(volatile u32*)0x40021004)
#define RCC_CIR                        (*(volatile u32*)0x40021008)
#define RCC_APB2RSTR                   (*(volatile u32*)0x4002100c)
#define RCC_APB1RSTR                   (*(volatile u32*)0x40021010)
#define RCC_AHBENR                     (*(volatile u32*)0x40021014)
#define RCC_APB2ENR                    (*(volatile u32*)0x40021018)
#define RCC_APB1ENR                    (*(volatile u32*)0x4002101c)
#define RCC_BDCR                       (*(volatile u32*)0x40021020)
#define RCC_CSR                        (*(volatile u32*)0x40021024)







#define FLASH_ACR                     (*(volatile u32*)0x40022000)
#define FLASH_KEYR                    (*(volatile u32*)0x40022004)
#define FLASH_OPTKEYR                 (*(volatile u32*)0x40022008)
#define FLASH_SR                      (*(volatile u32*)0x4002200c)
#define FLASH_CR                      (*(volatile u32*)0x40022010)
#define FLASH_AR                      (*(volatile u32*)0x40022014)
#define FLASH_OBR                     (*(volatile u32*)0x4002201c)
#define FLASH_WRPR                    (*(volatile u32*)0x40022020)


#endif








