#define INC_STM32F446XX_H_
#define INC_STM32F446XX_H_

#include <stdint.h>

/* ============================================================================
 * 1. Common Types & Bit Manipulation Macros
 * ========================================================================== */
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

/* ============================================================================
 * 2. Memory Map Base Addresses (RM0368)
 * ========================================================================== */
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

/* ============================================================================
 * 3. Peripheral Register Structures
 * ========================================================================== */
typedef struct {
    __IO uint32_t CR;         /* 0x00: Clock control register */
    __IO uint32_t PLLCFGR;    /* 0x04: PLL configuration register */
    __IO uint32_t CFGR;       /* 0x08: Clock configuration register */
    __IO uint32_t CIR;        /* 0x0C: Clock interrupt register */
    __IO uint32_t AHB1RSTR;   /* 0x10: AHB1 peripheral reset register */
    __IO uint32_t AHB2RSTR;   /* 0x14: AHB2 peripheral reset register */
    uint32_t      RESERVED0[2];
    __IO uint32_t APB1RSTR;   /* 0x20: APB1 peripheral reset register */
    __IO uint32_t APB2RSTR;   /* 0x24: APB2 peripheral reset register */
    uint32_t      RESERVED1[2];
    __IO uint32_t AHB1ENR;    /* 0x30: AHB1 peripheral clock enable register */
    __IO uint32_t AHB2ENR;    /* 0x34: AHB2 peripheral clock enable register */
    uint32_t      RESERVED2[2];
    __IO uint32_t APB1ENR;    /* 0x40: APB1 peripheral clock enable register */
    __IO uint32_t APB2ENR;    /* 0x44: APB2 peripheral clock enable register */
} RCC_RegDef_t;

typedef struct {
    __IO uint32_t MODER;      /* 0x00: Mode register */
    __IO uint32_t OTYPER;     /* 0x04: Output type register */
    __IO uint32_t OSPEEDR;    /* 0x08: Output speed register */
    __IO uint32_t PUPDR;      /* 0x0C: Pull-up/pull-down register */
    __IO uint32_t IDR;        /* 0x10: Input data register */
    __IO uint32_t ODR;        /* 0x14: Output data register */
    __IO uint32_t BSRR;       /* 0x18: Bit set/reset register */
    __IO uint32_t LCKR;       /* 0x1C: Configuration lock register */
    __IO uint32_t AFR[2];     /* 0x20: AFR[0] = AFRL, 0x24: AFR[1] = AFRH */
} GPIO_RegDef_t;

/* ============================================================================
 * 4. Peripheral Instances
 * ========================================================================== */
#define RCC                   ((RCC_RegDef_t *)RCC_BASE)
#define GPIOA                 ((GPIO_RegDef_t *)GPIOA_BASE)
#define GPIOB                 ((GPIO_RegDef_t *)GPIOB_BASE)
#define GPIOC                 ((GPIO_RegDef_t *)GPIOC_BASE)

/* ============================================================================
 * 5. RCC Clock Enable Bit Positions
 * ========================================================================== */
/* AHB1ENR */
#define RCC_AHB1ENR_GPIOAEN   (1UL << 0)
#define RCC_AHB1ENR_GPIOBEN   (1UL << 1)
#define RCC_AHB1ENR_GPIOCEN   (1UL << 2)

/* APB1ENR */
#define RCC_APB1ENR_TIM2EN    (1UL << 0)
#define RCC_APB1ENR_USART2EN  (1UL << 17)
#define RCC_APB1ENR_I2C1EN    (1UL << 21)

/* APB2ENR */
#define RCC_APB2ENR_SYSCFGEN  (1UL << 14)

#endif /* STM32F401_REGS_H */