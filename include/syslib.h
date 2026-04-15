#ifndef SYSLIB_H
#define SYSLIB_H
/* 
 *** Try Kernel
 *      共通ライブラリ関数定義
 */

/* 32bitレジスタからの入力 */
static inline UW
in_w(UW adr)
{
    return *(_UW *)adr;
}

/* 32bitレジスタへの出力 */
static inline void
out_w(UW adr, UW data)
{
    *(_UW *)adr = data;
}

/* 8bitレジスタへの出力 */
static inline void
out_b(UW adr, UB data)
{
    *(_UB *)adr = data;
}

/* 32bitレジスタへの出力(ビットクリア) */
static inline void
clr_w(UW adr, UW data)
{
    *(_UW *)adr &= ~data;
}

/* 32bitレジスタへの出力(ビットセット) */
static inline void
set_w(UW adr, UW data)
{
    *(_UW *)adr |= data;
}

/* 32bitレジスタへの出力(ビット排他的論理和) */
static inline void
xset_w(UW adr, UW data)
{
    *(_UW*)adr ^= data;
}

#define MSTATUS_MIE (0x8U)

/* 割込み許可ビット制御インライン関数 */
static inline void
set_mie(UINT status)
{
    __asm__ volatile ("csrs	mstatus, %0":: "r"(status));
}

static inline UINT
read_and_clear_mie(void)
{
    UINT status;
    __asm__ volatile ("csrrci	%0, mstatus, %1": "=r"(status) : "i"(MSTATUS_MIE));
    return status & MSTATUS_MIE;
}

/* 割込み禁止マクロ */
#define		DI(intsts)	((intsts) = (read_and_clear_mie() ^ MSTATUS_MIE))

/* 割込み許可マクロ */
#define		EI(intsts)	(set_mie((intsts) ^ MSTATUS_MIE))

/* 割込みコントローラ制御 */
extern void EnableInt( UINT intno );
extern void DisableInt( UINT intno );
extern void ClearInt( UINT intno );

/* デバッグ用シリアル通信 */
void tm_com_init(void);
UINT tm_putstring(char* str);

#endif  /* SYSLIB_H */
