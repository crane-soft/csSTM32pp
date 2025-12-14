#pragma once

#define PERIPH_BASE           0x40000000UL              /*!< Peripheral base address in the alias region */

/*!< Peripheral memory map */
#define APBPERIPH_BASE        PERIPH_BASE
#define AHBPERIPH_BASE        (PERIPH_BASE + 0x00020000UL)
#define AHB2PERIPH_BASE       (PERIPH_BASE + 0x08000000UL)

#define EXTI_BASE			(APBPERIPH_BASE + 0x00010400UL)
#define RCC_BASE			(AHBPERIPH_BASE + 0x00001000UL)
#define FLASH_R_BASE		(AHBPERIPH_BASE + 0x00002000UL) 
#define GPIOA_BASE			(AHB2PERIPH_BASE + 0x00000000UL)
#define GPIO_ADDRESS_OFFS	0x0400UL

#define USART1_BASE			(APBPERIPH_BASE + 0x00013800UL)
#define USART2_BASE			(APBPERIPH_BASE + 0x00004400UL)


