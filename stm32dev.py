#ifndef INC_STM32F401XX_H_
#define INC_STM32F401XX_H_

#include <stdint.h>

// basic types / macros 
#define __IO volatile

typedef enum {
    STATUS_OK = 0,
    STATUS_ERR,
    STATUS_INVALID_PARAM,
    STATUS_TIMEOUT,
    STATUS_NACK,
    STATUS_BUS_ERR
} Status_t;

 #define SET_BIT(REG, BIT)     ((REG) |= (BIT))
 #define CLEAR_BIT(REG, BIT)   ((REG) &= ~(BIT))
 #define READ_BIT(REG, BIT)    ((REG) & (BIT))
 #define TOGGLE_BIT(REG, BIT)  ((REG) ^= (BIT))
 #define WRITE_REG(REG, VAL)   ((REG) = (VAL))
 #define MODIFY_REG(REG, CLEARMASK, SETMASK) \
    WRITE_REG((REG), ((REG) & (~(CLEARMASK))) | (SETMASK))

// memory map stuff from RM0368
#define PERIPH_BASE           0x40000000UL
#define APB1PERIPH_BASE       (PERIPH_BASE + 0x00000000UL)
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x00010000UL)
#define AHB1PERIPH_BASE       (PERIPH_BASE + 0x00020000UL)

// AHB1 Peripherals 
#define GPIOA_BASE            (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE            (AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE            (AHB1PERIPH_BASE + 0x0800UL)
#define RCC_BASE              (AHB1PERIPH_BASE + 0x3800UL)

// APB1 Peripherals 
#define TIM2_BASE             (APB1PERIPH_BASE + 0x0000UL)
#define IWDG_BASE             (APB1PERIPH_BASE + 0x3000UL)
#define USART2_BASE           (APB1PERIPH_BASE + 0x4400UL)
#define I2C1_BASE             (APB1PERIPH_BASE + 0x5400UL)

// APB2 Peripherals 
#define SYSCFG_BASE           (APB2PERIPH_BASE + 0x3800UL)
#define EXTI_BASE             (APB2PERIPH_BASE + 0x3C00UL)

// Bit masks for clocks 
#define RCC_AHB1ENR_GPIOAEN   (1UL << 0)
#define RCC_AHB1ENR_GPIOBEN   (1UL << 1)
#define RCC_AHB1ENR_GPIOCEN   (1UL << 2)

#define RCC_APB1ENR_TIM2EN    (1UL << 0)
#define RCC_APB1ENR_USART2EN  (1UL << 17)
#define RCC_APB1ENR_I2C1EN    (1UL << 21)

#define RCC_APB2ENR_SYSCFGEN  (1UL << 14)

// structs for regs
typedef struct {
    __IO uint32_t CR;         
    __IO uint32_t PLLCFGR;    
    __IO uint32_t CFGR;       
    __IO uint32_t CIR;        
    __IO uint32_t AHB1RSTR;   
    __IO uint32_t AHB2RSTR;   
    uint32_t      RESERVED0[2];
    __IO uint32_t APB1RSTR;   
    __IO uint32_t APB2RSTR;   
    uint32_t      RESERVED1[2];
    __IO uint32_t AHB1ENR;    
    __IO uint32_t AHB2ENR;    
    uint32_t      RESERVED2[2];
    __IO uint32_t APB1ENR;    
    __IO uint32_t APB2ENR;    
} RCC_RegDef_t;

typedef struct {
    __IO uint32_t MODER;      
    __IO uint32_t OTYPER;     
    __IO uint32_t OSPEEDR;    
    __IO uint32_t PUPDR;      
    __IO uint32_t IDR;        
    __IO uint32_t ODR;        
    __IO uint32_t BSRR;       
    __IO uint32_t LCKR;       
    __IO uint32_t AFR[2];     // AFR[0] = AFRL, AFR[1] = AFRH
} GPIO_RegDef_t;

// pointers
#define RCC                   ((RCC_RegDef_t *)RCC_BASE)
#define GPIOA                 ((GPIO_RegDef_t *)GPIOA_BASE)
#define GPIOB                 ((GPIO_RegDef_t *)GPIOB_BASE)
#define GPIOC                 ((GPIO_RegDef_t *)GPIOC_BASE)
typedef struct {
    __IO uint32_t CR1;        // 0x00: Control register 1 
    __IO uint32_t CR2;        // 0x04: Control register 2 
    __IO uint32_t OAR1;       // 0x08: Own address register 1 
    __IO uint32_t OAR2;       // 0x0C: Own address register 2 
    __IO uint32_t DR;         // 0x10: Data register 
    __IO uint32_t SR1;        // 0x14: Status register 1 
    __IO uint32_t SR2;        // 0x18: Status register 2 
    __IO uint32_t CCR;        // 0x1C: Clock control register 
    __IO uint32_t TRISE;      // 0x20: Rise time register 
    __IO uint32_t FLTR;       // 0x24: Filter register 
} I2C_RegDef_t;

#define I2C1                  ((I2C_RegDef_t *)I2C1_BASE)

//I2C_CR1 Bits 
#define I2C_CR1_PE            (1UL << 0)
#define I2C_CR1_START         (1UL << 8)
#define I2C_CR1_STOP          (1UL << 9)
#define I2C_CR1_ACK           (1UL << 10)
#define I2C_CR1_SWRST         (1UL << 15)

// I2C_SR1 Bits 
#define I2C_SR1_SB            (1UL << 0)
#define I2C_SR1_ADDR          (1UL << 1)
#define I2C_SR1_BTF           (1UL << 2)
#define I2C_SR1_RXNE          (1UL << 6)
#define I2C_SR1_TXE           (1UL << 7)
#define I2C_SR1_BERR          (1UL << 8)
#define I2C_SR1_ARLO          (1UL << 9)
#define I2C_SR1_AF            (1UL << 10) 

// I2C_SR2 Bits 
#define I2C_SR2_BUSY          (1UL << 1)
typedef struct 
    __IO uint32_t SR;         // 0x00: Status register 
    __IO uint32_t DR;         // 0x04: Data register 
    __IO uint32_t BRR;        // 0x08: Baud rate register 
    __IO uint32_t CR1;        // 0x0C: Control register 1 
    __IO uint32_t CR2;        // 0x10: Control register 2 
    __IO uint32_t CR3;        // 0x14: Control register 3 
    __IO uint32_t GTPR;       // 0x18: Guard time and prescaler register 
} USART_RegDef_t;

#define USART2                ((USART_RegDef_t *)USART2_BASE)

// USART_SR Bits 
#define USART_SR_ORE          (1UL << 3)   // Overrun Error 
#define USART_SR_RXNE         (1UL << 5)   // Read Data Register Not Empty 
#define USART_SR_TC           (1UL << 6)   // Transmission Complete 
#define USART_SR_TXE          (1UL << 7)   // Transmit Data Register Empty 

// USART_CR1 Bits 
#define USART_CR1_RE          (1UL << 2)   // Receiver Enable 
#define USART_CR1_TE          (1UL << 3)   // Transmitter Enable 
#define USART_CR1_RXNEIE      (1UL << 5)   // RXNE Interrupt Enable 
#define USART_CR1_UE          (1UL << 13)  // USART Enable 

// Cortex-M4 NVIC Interrupt Set-Enable Registers 
#define NVIC_ISER0            (*(__IO uint32_t *)0xE000E100UL) 
#define NVIC_ISER1            (*(__IO uint32_t *)0xE000E104UL) 
#define USART2_IRQn           38U
typedef struct {
    __IO uint32_t CR1;        // 0x00: Control register 1 
    __IO uint32_t CR2;        // 0x04: Control register 2 
    __IO uint32_t SMCR;       // 0x08: Slave mode control register 
    __IO uint32_t DIER;       // 0x0C: DMA/Interrupt enable register 
    __IO uint32_t SR;         // 0x10: Status register 
    __IO uint32_t EGR;        // 0x14: Event generation register 
    __IO uint32_t CCMR1;      // 0x18: Capture/compare mode register 1 
    __IO uint32_t CCMR2;      // 0x1C: Capture/compare mode register 2 
    __IO uint32_t CCER;       // 0x20: Capture/compare enable register 
    __IO uint32_t CNT;        // 0x24: Counter 
    __IO uint32_t PSC;        // 0x28: Prescaler 
    __IO uint32_t ARR;        // 0x2C: Auto-reload register 
} TIM_RegDef_t;

typedef struct {
    __IO uint32_t KR;         // 0x00: Key register 
    __IO uint32_t PR;         // 0x04: Prescaler register 
    __IO uint32_t RLR;        // 0x08: Reload register 
    __IO uint32_t SR;         // 0x0C: Status register 
} IWDG_RegDef_t;

#define TIM2                  ((TIM_RegDef_t *)TIM2_BASE)
#define IWDG                  ((IWDG_RegDef_t *)IWDG_BASE)

// TIM2 Bits & IRQ 
#define TIM_CR1_CEN           (1UL << 0)   // Counter Enable 
#define TIM_DIER_UIE          (1UL << 0)   // Update Interrupt Enable 
#define TIM_SR_UIF            (1UL << 0)   // Update Interrupt Flag 
#define TIM_EGR_UG            (1UL << 0)   // Update Generation 
#define TIM2_IRQn             28U

// IWDG Keys & Status Bits 
#define IWDG_KEY_RELOAD       0xAAAAUL
#define IWDG_KEY_ENABLE       0xCCCCUL
#define IWDG_KEY_WRITE_ACCESS 0x5555UL
#define IWDG_SR_PVU           (1UL << 0)   // Prescaler Value Update 
#define IWDG_SR_RVU           (1UL << 1)   // Reload Value Update 

// RCC Control & Status Register (for Watchdog Reset detection) 
#define RCC_CSR               (*(__IO uint32_t *)(RCC_BASE + 0x74UL))
#define RCC_CSR_RMVF          (1UL << 24)  // Remove Reset Flags 
#define RCC_CSR_IWDGRSTF      (1UL << 29)  // Independent Watchdog Reset Flag 
typedef struct {
    __IO uint32_t MEMRMP;     // 0x00: Memory remap register 
    __IO uint32_t PMC;        // 0x04: Peripheral mode configuration register 
    __IO uint32_t EXTICR[4];  // 0x08-0x14: External interrupt config registers 1-4 
} SYSCFG_RegDef_t;

typedef struct {
    __IO uint32_t IMR;        // 0x00: Interrupt mask register 
    __IO uint32_t EMR;        // 0x04: Event mask register 
    __IO uint32_t RTSR;       // 0x08: Rising trigger selection register 
    __IO uint32_t FTSR;       // 0x0C: Falling trigger selection register 
    __IO uint32_t SWIER;      // 0x10: Software interrupt event register 
    __IO uint32_t PR;         // 0x14: Pending register 
} EXTI_RegDef_t;

#define SYSCFG                ((SYSCFG_RegDef_t *)SYSCFG_BASE)
#define EXTI                  ((EXTI_RegDef_t *)EXTI_BASE)

#define EXTI0_IRQn            6U
#define EXTI_LINE0            (1UL << 0)


#endif /* INC_STM32F401XX_H_ */