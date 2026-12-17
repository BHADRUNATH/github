#define INC_STM32F446XX_H_
#define INC_STM32F446XX_H_


#include <stdint.h>

// basic types / macros - don't touch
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

// memory map stuff from RM0368 (double check offsets if things break)
#define PERIPH_BASE           0x40000000UL
#define APB1PERIPH_BASE       (PERIPH_BASE + 0x00000000UL)
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x00010000UL)
#define AHB1PERIPH_BASE       (PERIPH_BASE + 0x00020000UL)

/* AHB1 Peripherals */
#define GPIOA_BASE            (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE            (AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE            (AHB1PERIPH_BASE + 0x0800UL)
#define RCC_BASE              (AHB1PERIPH_BASE + 0x3800UL)

/* APB1 Peripherals */
#define TIM2_BASE             (APB1PERIPH_BASE + 0x0000UL)
#define IWDG_BASE             (APB1PERIPH_BASE + 0x3000UL)
#define USART2_BASE           (APB1PERIPH_BASE + 0x4400UL)
#define I2C1_BASE             (APB1PERIPH_BASE + 0x5400UL)

/* APB2 Peripherals */
#define SYSCFG_BASE           (APB2PERIPH_BASE + 0x3800UL)
#define EXTI_BASE             (APB2PERIPH_BASE + 0x3C00UL)

// Bit masks for clocks (TODO: add rest of them later when needed)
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

#endif // STM32F401_REGS_H