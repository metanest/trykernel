/* 
 *** Try Kernel v2  A/DC デバイスドライバ
*/

#ifndef	DEV_ADC_RP2040_H
#define	DEV_ADC_RP2040_H

/* Number of A/DC chanels */
#define ADC_CH_NUM  (4)


/*----------------------------------------------------------------------
 * A/DC レジスタ
 */
#define ADC1_BASE                               (APB2PERIPH_BASE + 0x2400)
#define ADC1                                    ((ADC_TypeDef *)ADC1_BASE)
typedef struct
{
    __IO uint32_t STATR;    /* ADC Status Register                         */
    __IO uint32_t CTLR1;    /* ADC Control Register 1                      */
    __IO uint32_t CTLR2;    /* ADC Control Register 2                      */
    __IO uint32_t SAMPTR1;  /* ADC Sample Time Register 1                  */
    __IO uint32_t SAMPTR2;  /* ADC Sample Time Register 2                  */
    __IO uint32_t IOFR1;    /* ADC Injected Channel Data Offset Register 1 */
    __IO uint32_t IOFR2;    /* ADC Injected Channel Data Offset Register 2 */
    __IO uint32_t IOFR3;    /* ADC Injected Channel Data Offset Register 3 */
    __IO uint32_t IOFR4;    /* ADC Injected Channel Data Offset Register 4 */
    __IO uint32_t WDHTR;    /* ADC Watchdog High Threshold Register        */
    __IO uint32_t WDLTR;    /* ADC Watchdog Low Threshold Register         */
    __IO uint32_t RSQR1;    /* ADC Regular Sequence Register 1             */
    __IO uint32_t RSQR2;    /* ADC Regular Sequence Register 2             */
    __IO uint32_t RSQR3;    /* ADC Regular Sequence Register 3             */
    __IO uint32_t ISQR;     /* ADC Injected Sequence Register              */
    __IO uint32_t IDATAR1;  /* ADC Injected Data Register 1                */
    __IO uint32_t IDATAR2;  /* ADC Injected Data Register 2                */
    __IO uint32_t IDATAR3;  /* ADC Injected Data Register 3                */
    __IO uint32_t IDATAR4;  /* ADC Injected Data Register 4                */
    __IO uint32_t RDATAR;   /* ADC Regular Data Register                   */
    __IO uint32_t DLYR;     /* ADC Delayed Data Register                   */
} ADC_TypeDef;

#define ADC_SMP0_1                              ((uint32_t)0x00000002) /* Bit 1 */

#define ADC_ADON                                ((uint32_t)0x00000001) /* A/D Converter ON / OFF */

#define ADC_EXTSEL                              ((uint32_t)0x000E0000) /* EXTSEL[2:0] bits (External Event Select for regular group) */

#define ADC_SWSTART                             ((uint32_t)0x00400000) /* Start Conversion of regular channels */

#define ADC_EOCIE                               ((uint32_t)0x00000020) /* Interrupt enable for EOC */

#define CTLR2_RSTCAL_Set                 ((uint32_t)0x00000008)

#define CTLR2_CAL_Set                    ((uint32_t)0x00000004)

#define	INTNO_ADC           (29-16)		// A/DC 割込み番号

#endif	/* DEV_ADC_RP2040_H */
