/* 
 *** Try Kernel
 *      リセットハンドラ
*/

#include <typedef.h>
#include <syslib.h>
#include <sysdef.h>
#include <knldef.h>

/* メモリセクションのアドレス変数 */
extern const void *__data_org;
extern const void *__data_start;
extern const void *__data_end;
extern const void *__bss_start;
extern const void *__bss_end;

/*** 例外・割込みの初期化 ***/
static void
init_int(void)
{
    UW      *src, *dst;
    UINT    i;

    /* ベクタ・テーブルの移動 */
    src = (UW *)vector_tbl - 1;
    dst = (UW *)knl_vec_tbl;

    for (i = 0U; i < ((1 + N_SYSVEC + N_INTVEC)); ++i) {
        *dst++ = *src++;
    }

    // ベクタ・テーブルの設定
    __asm__ volatile ("csrw	mtvec, %0":: "r"((UW)((UW *)knl_vec_tbl) | 3U));
}

/* PLLの初期化 */
static void
init_pll(void)
{
    out_w((UW)&RCC->CFGR0, 0U);

    out_w((UW)&RCC->CTLR, (FUNCONF_HSITRIM << 3) | RCC_HSION | RCC_PLLON);

    while ((in_w((UW)&RCC->CTLR) & RCC_PLLRDY) == 0U) {  // Wait till PLL is ready
    }

    UW const tmp32 = in_w((UW)&RCC->CFGR0) & ~3U;        // clr the SW
    out_w((UW)&RCC->CFGR0, tmp32 | RCC_SW_PLL);          // Select PLL as system clock source

    while ((in_w((UW)&RCC->CFGR0) & RCC_SWS) != 8U) {    // Wait till PLL is used as system clock source
    }
}

/* クロックの初期化 */
static void
init_clock(void)
{
    init_pll();
}

/*** ペリフェラルの有効化 ***/

static void
init_peri(void)
{
    /* GPIOの有効化*/
    //set_w((UW)&RCC->APB2PCENR, RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD);  // GPIO C, D を有効化

    /* UART0の有効化 */
    //clr_w(RESETS_RESET, (1<<22));
    //while((in_w(RESETS_RESET_DONE) & (1<<22))==0);
}

/*** メモリ・セクションの初期化 ***/

static void
init_section(void)
{
    _UW     *src, *top, *end;
    INT     i;

    /* dataセクションの初期化 (rodataからdataへコピー) */
    src = (_UW *)&__data_org;
    top = (_UW *)&__data_start;
    end = (_UW *)&__data_end;
    while (top != end) {
        *top++ = *src++;
    }

    /* bssセクションの初期化 （0クリア） */
    top = (_UW *)&__bss_start;
    for (i = ((int)&__bss_end - (int)&__bss_start)/sizeof(int); i > 0 ; i--) {
        *top++ = 0;
    }
}

/*** システムタイマの初期化 ***/

static void
init_systim(void)
{
    out_w((UW)&SysTick->CTLR, 0U);                          /* SysTick動作停止 */

    out_w((UW)&SysTick->CNT, 0U);                           /* リセット */
    out_w((UW)&SysTick->CMP, (TIMER_PERIOD*TMCLK_KHz)-1U);  /* コンペア値設定 */

    NVIC_EnableIRQ(SysTick_IRQn);
                                                            /* SysTick動作開始 */
    out_w((UW)&SysTick->CTLR, SYSTICK_CTLR_STRE | SYSTICK_CTLR_STIE | SYSTICK_CTLR_STE);
}

/*** リセットハンドラ ***/
static void Reset_Handler_(void) __attribute__((noreturn));
void __attribute__((naked))
Reset_Handler(void)
{
    __asm__ volatile (
        "\n"
".option push\n"
".option norelax\n"
"	la	gp, __global_pointer$\n"
".option pop\n"
"	la	sp, %0\n"
"	j	%1":: "i"(INITIAL_SP), "i"(Reset_Handler_));
}
static void
Reset_Handler_(void)
{
    init_int();     /* 割込み・例外の初期化 */
    init_clock();   /* クロックの初期化 */
    init_peri();    /* ペリフェラルの有効化 */
    init_section(); /* メモリの初期化 */
    init_systim();  /* システムタイマの初期化 */

    __set_INTSYSCR(__get_INTSYSCR() | 2);  // 割込みネストあり
    NVIC_SetPriority(Software_IRQn, 1<<7);  // ソフトウェア割込みを割込みネスト可に設定

    /* ソフトウェア割込みの許可 */
    NVIC_EnableIRQ(Software_IRQn);

    __asm__ volatile (
        "csrw mstatus, %0\n"
"	csrw mepc, %1\n"     /* 割込みを有効化してmain関数を実行 */
"	mret":: "r"(0x1880), "r"(main));
    __builtin_unreachable();
}
