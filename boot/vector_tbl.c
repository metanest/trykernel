/* 
 *** Try Kernel
 *      例外ベクターテーブル
*/

#include <typedef.h>
#include <syslib.h>
#include <sysdef.h>
#include <knldef.h>

/* デフォルトハンドラ */
void __attribute__((interrupt, noreturn))
Default_Handler(void)
{
    for (;;) {
    }
    __builtin_unreachable();
}

/* エントリ */
void __attribute__((naked, noreturn, section(".start")))
start(void)
{
    __asm__ volatile (
        "\n"
".option	push;\n"
".option	norvc;\n"
"	j	%0\n"
".option	pop;":: "i"(Reset_Handler));
}
/* ベクターテーブル */
void (* const vector_tbl[N_SYSVEC + N_INTVEC])(void) __attribute__((section(".vector"))) = {
    // 0: j Reset_Handler
    0,                  // 1: 未使用
    &Default_Handler,   // 2: NMI
    &Default_Handler,   // 3: Hard Fault
    0,                  // 4: 未使用
    0,                  // 5: 未使用
    0,                  // 6: 未使用
    0,                  // 7: 未使用
    0,                  // 8: 未使用
    0,                  // 9: 未使用
    0,                  // 10: 未使用
    0,                  // 11: 未使用
    &systimer_handler,  // 12: SysTick Handler
    0,                  // 13: 未使用
    &dispatch_entry,    // 14: SW Handler
    0,                  // 15: 未使用
    &Default_Handler,   /* 16: Window Watchdog */
    &Default_Handler,   /* 17: PVD through EXTI Line detect */
    &Default_Handler,   /* 18: Flash */
    &Default_Handler,   /* 19: RCC */
    &Default_Handler,   /* 20: EXTI Line 7..0 */
    &Default_Handler,   /* 21: AWU */
    &Default_Handler,   /* 22: DMA1 Channel 1 */
    &Default_Handler,   /* 23: DMA1 Channel 2 */
    &Default_Handler,   /* 24: DMA1 Channel 3 */
    &Default_Handler,   /* 25: DMA1 Channel 4 */
    &Default_Handler,   /* 26: DMA1 Channel 5 */
    &Default_Handler,   /* 27: DMA1 Channel 6 */
    &Default_Handler,   /* 28: DMA1 Channel 7 */
    &Default_Handler,   /* 29: ADC1 */
    &Default_Handler,   /* 30: I2C1 Event */
    &Default_Handler,   /* 31: I2C1 Error */
    &Default_Handler,   /* 32: USART1 */
    &Default_Handler,   /* 33: SPI1 */
    &Default_Handler,   /* 34: TIM1 Break */
    &Default_Handler,   /* 35: TIM1 Update */
    &Default_Handler,   /* 36: TIM1 Trigger and Commutation */
    &Default_Handler,   /* 37: TIM1 Capture Compare */
    &Default_Handler,   /* 38: TIM2 */
};
