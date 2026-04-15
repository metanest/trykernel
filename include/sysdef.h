#ifndef SYSDEF_H
#define SYSDEF_H
/*
 *** Try Kernel
 *          システム（ハードウェア）関連共通定義
 */

#define     __I     volatile const            /*!< defines 'read only' permissions     */
#define     __O     volatile                  /*!< defines 'write only' permissions     */
#define     __IO    volatile                  /*!< defines 'read / write' permissions   */

#define FUNCONF_HSITRIM         ((UW)0x10)

/* メモリ関連 */
#define SRAM_START              (0x20000000)
#define SRAM_SIZE               (2*1024)

#define	INITIAL_SP              (SRAM_START + SRAM_SIZE)

typedef enum IRQn
{
    NonMaskableInt_IRQn = 2,
    EXC_IRQn = 3,
    SysTick_IRQn = 12,
    Software_IRQn = 14,
} IRQn_Type;

#define PERIPH_BASE    ((uint32_t)0x40000000)    /* Peripheral base address in the alias region */
#define CORE_PERIPH_BASE  ((uint32_t)0xE0000000)

#define APB1PERIPH_BASE  (PERIPH_BASE)
#define APB2PERIPH_BASE  (PERIPH_BASE + 0x10000)
#define AHBPERIPH_BASE   (PERIPH_BASE + 0x20000)

/* Reset and Clock Control */
#define RCC_BASE        (AHBPERIPH_BASE + 0x1000)
#define RCC             ((RCC_TypeDef *)RCC_BASE)
#define RCC_HSION       ((uint32_t)0x00000001) /* Internal High Speed clock enable */
#define RCC_PLLON       ((uint32_t)0x01000000) /* PLL enable */
#define RCC_PLLRDY      ((uint32_t)0x02000000) /* PLL clock ready flag */
#define RCC_SW_PLL      ((uint32_t)0x00000002) /* PLL selected as system clock */
#define RCC_SWS         ((uint32_t)0x0000000C) /* SWS[1:0] bits (System Clock Switch Status) */

#define RCC_APB1Periph_TIM2              ((uint32_t)0x00000001)
#define RCC_APB2Periph_AFIO              ((uint32_t)0x00000001)
#define RCC_APB2Periph_GPIOC             ((uint32_t)0x00000010)
#define RCC_APB2Periph_GPIOD             ((uint32_t)0x00000020)
#define RCC_APB2Periph_ADC1              ((uint32_t)0x00000200)
#define RCC_APB2Periph_USART1            ((uint32_t)0x00004000)

typedef struct
{
    __IO uint32_t CTLR;         /* Clock Control Register                */
    __IO uint32_t CFGR0;        /* Clock Configuration Register 0        */
    __IO uint32_t INTR;         /* Clock Interrupt Register              */
    __IO uint32_t APB2PRSTR;    /* APB2 Peripheral Reset Register        */
    __IO uint32_t APB1PRSTR;    /* APB1 Peripheral Reset Register        */
    __IO uint32_t AHBPCENR;     /* AHB Peripheral Clock Enable Register  */
    __IO uint32_t APB2PCENR;    /* APB2 Peripheral Clock Enable Register */
    __IO uint32_t APB1PCENR;    /* APB1 Peripheral Clock Enable Register */
    __IO uint32_t RESERVED0;
    __IO uint32_t RSTSCKR;      /* Control/Status Register               */
} RCC_TypeDef;

/* クロック周波数 */
#define TMCLK_MHz               (48U/8U)
#define TMCLK_KHz               (TMCLK_MHz*1000U)
#define TIMER_PERIOD            (10)

/* SysTick */
#define SysTick_BASE    (CORE_PERIPH_BASE + 0xF000)
#define SysTick         ((SysTick_Type *)SysTick_BASE)

typedef struct
{
    __IO uint32_t CTLR;     /* System Count Control Register          */
    __IO uint32_t SR;       /* System Count Status Register           */
    __IO uint32_t CNT;      /* System Counter Register                */
    uint32_t RESERVED0;
    __IO uint32_t CMP;      /* System Count Comparison Value Register */
    uint32_t RESERVED1;
} SysTick_Type;

/* General Purpose I/O */
#define GPIOA_BASE                              (APB2PERIPH_BASE + 0x0800)
#define GPIOD_BASE                              (APB2PERIPH_BASE + 0x1400)

typedef struct
{
    __IO uint32_t CFGLR;    /* Port Configuration Register Low  */
    __IO uint32_t CFGHR;    /* Port Configuration Register High */
    __I  uint32_t INDR;     /* Port Input Data Register         */
    __IO uint32_t OUTDR;    /* Port Output Data Register        */
    __IO uint32_t BSHR;     /* Port Set/Reset Register          */
    __IO uint32_t BCR;      /* Port Reset Register              */
    __IO uint32_t LCKR;     /* Port Configuration Lock Register */
} GPIO_TypeDef;

/* Alternate Function I/O */
typedef struct
{
    uint32_t RESERVED0;
    __IO uint32_t PCFR1;    /* Remap Register 1 */
    __IO uint32_t EXTICR;   /* External Interrupt Configuration Register 1*/
} AFIO_TypeDef;

#define AFIO_BASE                               (APB2PERIPH_BASE + 0x0000)
#define AFIO                                    ((AFIO_TypeDef *)AFIO_BASE)

/* Remapping */
#define AFIO_PCFR1_USART1_REMAP                 ((uint32_t)0x00000004) /* USART1 remapping */
#define AFIO_PCFR1_USART1_REMAP_1               ((uint32_t)0x00200000) /* USART1 remapping higher bit */

/* Output Maximum frequency selection */
typedef enum
{
        GPIO_Speed_In = 0,
        GPIO_Speed_10MHz,
        GPIO_Speed_2MHz,
        GPIO_Speed_50MHz = 3,
        GPIO_Speed_30MHz = 3, // Alias 30MHz to 50MHz.
} GPIOSpeed_TypeDef;

#define GPIO_CNF_IN_ANALOG   0
#define GPIO_CNF_IN_FLOATING 4
#define GPIO_CNF_IN_PUPD     8
#define GPIO_CNF_OUT_PP      0
#define GPIO_CNF_OUT_OD      4
#define GPIO_CNF_OUT_PP_AF   8
#define GPIO_CNF_OUT_OD_AF   12

typedef enum
{
    GPIO_CFGLR_IN_ANALOG = 0,
    GPIO_CFGLR_IN_FLOAT = 4,
    GPIO_CFGLR_IN_PUPD = 8,
    GPIO_CFGLR_OUT_10Mhz_PP = 1,
    GPIO_CFGLR_OUT_2Mhz_PP = 2,
    GPIO_CFGLR_OUT_50Mhz_PP = 3,
    GPIO_CFGLR_OUT_30Mhz_PP = 3,
    GPIO_CFGLR_OUT_10Mhz_OD = 5,
    GPIO_CFGLR_OUT_2Mhz_OD = 6,
    GPIO_CFGLR_OUT_50Mhz_OD = 7,
    GPIO_CFGLR_OUT_30Mhz_OD = 7,
    GPIO_CFGLR_OUT_10Mhz_AF_PP = 9,
    GPIO_CFGLR_OUT_2Mhz_AF_PP = 10,
    GPIO_CFGLR_OUT_50Mhz_AF_PP = 11,
    GPIO_CFGLR_OUT_30Mhz_AF_PP = 11,
    GPIO_CFGLR_OUT_10Mhz_AF_OD = 13,
    GPIO_CFGLR_OUT_2Mhz_AF_OD = 14,
    GPIO_CFGLR_OUT_50Mhz_AF_OD = 15,
    GPIO_CFGLR_OUT_30Mhz_AF_OD = 15,
} GPIO_CFGLR_PIN_MODE_Typedef;

#define GPIOD                                   ((GPIO_TypeDef *)GPIOD_BASE)

/* Universal Synchronous Asynchronous Receiver Transmitter */
#define USART1_BASE                             (APB2PERIPH_BASE + 0x3800)
#define USART1                                  ((USART_TypeDef *)USART1_BASE)

typedef struct
{
    __IO uint32_t STATR;        /* USART Status Register                        */
    __IO uint32_t DATAR;        /* USART Data Register                          */
    __IO uint32_t BRR;          /* USART Baud Rate Register                     */
    __IO uint32_t CTLR1;        /* USART Control Register 1                     */
    __IO uint32_t CTLR2;        /* USART Control Register 2                     */
    __IO uint32_t CTLR3;        /* USART Control Register 3                     */
    __IO uint32_t GPR;          /* USART Protection Time and Prescaler Register */
} USART_TypeDef;

#define USART_WordLength_8b                  ((uint16_t)0x0000)
#define USART_StopBits_1                     ((uint16_t)0x0000)
#define USART_Parity_No                      ((uint16_t)0x0000)
#define USART_Mode_Tx                        ((uint16_t)0x0008)
#define USART_HardwareFlowControl_None       ((uint16_t)0x0000)

#define USART_FLAG_TC                        ((uint16_t)0x0040)

#define CTLR1_UE_Set              ((uint16_t)0x2000) /* USART Enable Mask */

/* flash interface */

#define FLASH_R_BASE   (AHBPERIPH_BASE + 0x2000) /* Flash registers base address */
#define FLASH                                   ((FLASH_TypeDef *)FLASH_R_BASE)
#define FLASH_KEY1     ((uint32_t)0x45670123)
#define FLASH_KEY2     ((uint32_t)0xCDEF89AB)
#define CR_LOCK_Set                ((uint32_t)0x00000080)

typedef struct
{
    __IO uint32_t ACTLR;            /* Control Register          */
    __IO uint32_t KEYR;             /* FPEC Key Register         */
    __IO uint32_t OBKEYR;           /* OBKEY Register            */
    __IO uint32_t STATR;            /* Status Register           */
    __IO uint32_t CTLR;             /* Configuration Register    */
    __IO uint32_t ADDR;             /* Address Register          */
    __IO uint32_t RESERVED;
    __IO uint32_t OBR;              /* Select Word Register      */
    __IO uint32_t WPR;              /* Write Protection Register */
    __IO uint32_t MODEKEYR;         /* Extended Key Register     */
    __IO uint32_t BOOT_MODEKEYR;    /* Unlock BOOT Key Register  */
} FLASH_TypeDef;

// SysTick
static inline UW
funSysTick32(void)
{
    return in_w((UW)&SysTick->CNT);
}

#define SYSTICK_SR_CNTIF (1<<0)
#define SYSTICK_CTLR_STE (1<<0)
#define SYSTICK_CTLR_STIE (1<<1)
#define SYSTICK_CTLR_STCLK (1<<2)
#define SYSTICK_CTLR_STRE (1<<3)

// Arduino-like GPIO Functionality

#define FUN_HIGH (1)
#define FUN_LOW (0)

#define PA1 (1)
#define PA2 (2)
#define PC0 (32)
#define PC4 (36)
#define PC5 (37)
#define PC6 (38)
#define PC7 (39)
#define PD0 (48)
#define PD2 (50)
#define PD4 (52)

#define GpioOf(pin) ((GPIO_TypeDef *)(GPIOA_BASE + 0x400 * ((pin)>>4)))
static inline void
funPinMode(UW pin, UW mode) {
    out_w((UW)&GpioOf(pin)->CFGLR, (GpioOf(pin)->CFGLR & (~(0xf<<(4*((pin)&0xf))))) | ((mode)<<(4*((pin)&0xf))));
}
static inline void
funDigitalWrite(UW pin, UW value)
{
    out_w((UW)&GpioOf(pin)->BSHR, 1<<((!(value))*16 + ((pin) & 0xf)));
}
static inline UW
funDigitalRead(UW pin)
{
    return (UW)((in_w((UW)&GpioOf(pin)->INDR) >> ((pin) & 0xf)) & 1);
}

// PFIC
#define PFIC_BASE       (CORE_PERIPH_BASE + 0xE000)
#define PFIC            ((PFIC_Type *)PFIC_BASE)

typedef struct{
    __I  uint32_t ISR[8];       /* Interrupt Enable Status Register x                  */
    __I  uint32_t IPR[8];       /* Interrupt Pending Status Register x                 */
    __IO uint32_t ITHRESDR;     /* Interrupt Priority Threshold Configuration Register */
    __IO uint32_t RESERVED;
    __IO uint32_t CFGR;         /* Interrupt Configuration Register                    */
    __I  uint32_t GISR;         /* Interrupt Global Status Register                    */
    __IO uint8_t VTFIDR[4];     /* VTF ID Configuration Regsite                        */
    uint8_t RESERVED0[12];
    __IO uint32_t VTFADDR[4];   /* VTF x Offset register                               */
    uint8_t RESERVED1[0x90];
    __O  uint32_t IENR[8];      /* Interrupt Enable Setting Register x                 */
    uint8_t RESERVED2[0x60];
    __O  uint32_t IRER[8];      /* Interrupt Enable Clear Register x                   */
    uint8_t RESERVED3[0x60];
    __O  uint32_t IPSR[8];      /* Interrupt Pending Status Register x                 */
    uint8_t RESERVED4[0x60];
    __O  uint32_t IPRR[8];      /* Interrupt Pending Clear Register x                  */
    uint8_t RESERVED5[0x60];
    __IO uint32_t IACTR[8];     /* Interrupt Activation Status Register x              */
    uint8_t RESERVED6[0xE0];
    __IO uint8_t IPRIOR[256];   /* Interrupt Priority Configuration Register           */
    uint8_t RESERVED7[0x810];
    __IO uint32_t SCTLR;        /* System Control Register                             */
} PFIC_Type;

// NVIC
#define NVIC            PFIC
#define NVIC_KEY3       ((uint32_t)0xBEEF0000)

__attribute__((noreturn)) static inline void
NVIC_SystemReset(void) {
    out_w((UW)&NVIC->CFGR, NVIC_KEY3|(1<<7));
    __builtin_unreachable();
}

static inline void
NVIC_EnableIRQ(IRQn_Type const IRQn)
{
    out_w((UW)&NVIC->IENR[((uint32_t)(IRQn) >> 5)], 1 << ((uint32_t)(IRQn) & 0x1F));
}

static inline void
NVIC_SetPendingIRQ(IRQn_Type const IRQn)
{
    out_w((UW)&NVIC->IPSR[((uint32_t)(IRQn) >> 5)], 1 << ((uint32_t)(IRQn) & 0x1F));
}

static inline void
NVIC_ClearPendingIRQ(IRQn_Type const IRQn)
{
    out_w((UW)&NVIC->IPRR[((uint32_t)(IRQn) >> 5)], 1 << ((uint32_t)(IRQn) & 0x1F));
}

static inline void
NVIC_SetPriority(IRQn_Type IRQn, uint8_t priority)
{
    out_b((UW)&NVIC->IPRIOR[(uint32_t)(IRQn)], priority);
}

// INTSYSCR

// For reading INTSYSCR, for interrupt nesting + hardware stack enable.
static inline uint32_t
__get_INTSYSCR(void)
{
    uint32_t result;
    __asm__ volatile ("csrr %0, 0x804": "=r"(result));
    return result;
}

// For setting INTSYSCR, for interrupt nesting + hardware stack enable.
static inline void
__set_INTSYSCR(uint32_t value)
{
    __asm__ volatile ("csrw 0x804, %0":: "r"(value));
}

// TIM

#define TIM2_BASE                               (APB1PERIPH_BASE + 0x0000)
#define TIM2                                    ((TIM_TypeDef *)TIM2_BASE)

/* TIM */
typedef struct
{
    __IO uint16_t CTLR1;        /* Control Register 1                       */
    uint16_t      RESERVED0;
    __IO uint16_t CTLR2;        /* Control Register 2                       */
    uint16_t      RESERVED1;
    __IO uint16_t SMCFGR;       /* Slave Mode Control Register              */
    uint16_t      RESERVED2;
    __IO uint16_t DMAINTENR;    /* DMA/Interrupt Enable Register            */
    uint16_t      RESERVED3;
    __IO uint16_t INTFR;        /* Interrupt Status Register                */
    uint16_t      RESERVED4;
    __IO uint16_t SWEVGR;       /* Event Generation Register                */
    uint16_t      RESERVED5;
    __IO uint16_t CHCTLR1;      /* Compare/Capture Control Register 1       */
    uint16_t      RESERVED6;
    __IO uint16_t CHCTLR2;      /* Compare/Capture Control Register 2       */
    uint16_t      RESERVED7;
    __IO uint16_t CCER;         /* Compare/Capture Enable Register          */
    uint16_t      RESERVED8;
    __IO uint16_t CNT;          /* Counters                                 */
    uint16_t      RESERVED9;
    __IO uint16_t PSC;          /* Counting Clock Prescaler                 */
    uint16_t      RESERVED10;
    __IO uint16_t ATRLR;        /* Auto-reload value register               */
    uint16_t      RESERVED11;
    __IO uint16_t RPTCR;        /* Recurring Count Value Register           */
    uint16_t      RESERVED12;
    __IO uint32_t CH1CVR;       /* Compare/Capture Register 1               */
    __IO uint32_t CH2CVR;       /* Compare/Capture Register 2               */
    __IO uint32_t CH3CVR;       /* Compare/Capture Register 3               */
    __IO uint32_t CH4CVR;       /* Compare/Capture Register 4               */
    __IO uint16_t BDTR;         /* Brake and Deadband Registers             */
    uint16_t      RESERVED13;
    __IO uint16_t DMACFGR;      /* DMA Control Register                     */
    uint16_t      RESERVED14;
    __IO uint16_t DMAADR;       /* DMA Address Register For Continuous Mode */
    uint16_t      RESERVED15;
} TIM_TypeDef;

#define TIM_UG                                  ((uint16_t)0x0001) /* Update Generation */
#define TIM_ARPE                                ((uint16_t)0x0080) /* Auto-reload preload enable */
#define TIM_UIE                                 ((uint16_t)0x0001) /* Update interrupt enable */
#define TIM_CEN                                 ((uint16_t)0x0001) /* Counter enable */

#define N_SYSVEC 15
#define N_INTVEC 23

#define DMDATA0 ((volatile uint32_t*)0xe00000f4)
#define DMDATA1 ((volatile uint32_t*)0xe00000f8)

#endif  /* SYSDEF_H */
