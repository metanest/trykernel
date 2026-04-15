/* 
 *** Try Kernel v2  割込み管理
*/

#include <trykernel.h>
#include <knldef.h>

/* 例外ベクタ・テーブル */
FP_VOID knl_vec_tbl[1 + N_SYSVEC + N_INTVEC] __attribute__((section(".vector_ram")));

/* 割込みハンドラ・テーブル(TA_HLNG属性のみ) */
static FP_UW inthdr_tbl[N_INTVEC];

/* タスク独立部の実行変数 */
_UW knl_taskindp;

/* IPSRレジスタのリード */
static inline UW get_mcause(void)
{
    UW	mcause;
    __asm__ volatile("csrr	%0, mcause": "=r"(mcause));
    return mcause;
}

/* 低水準割り込みハンドラ*/
void __attribute__((interrupt))
hll_inthdr(void)
{
    FP_UW inthdr;
    UW  intno;

    intno   = (get_mcause() & 0x7fffffff) - (1 + N_SYSVEC);  // 割込み番号の取得
    inthdr  = inthdr_tbl[intno];        // 割込みハンドラの取得

    knl_taskindp++;
    (*inthdr)(intno);                   // 割込みハンドラの呼び出し
    knl_taskindp--;
}

/* 割込みハンドラの登録API */
ER tk_def_int( UINT intno, const T_DINT *pk_dint )
{
    FP_UW inthdr_uw;
    FP_VOID inthdr_void;

    if( intno >= N_INTVEC) return E_ID;

    inthdr_uw = pk_dint->inthdr;
    if(inthdr_uw != NULL) {
        if ( (pk_dint->intatr & TA_HLNG) != 0 ) {   // TA_HLNG属性のハンドラ処理
            inthdr_tbl[intno] = inthdr_uw;             // TA_HLNG属性の割り込みハンドラの登録
            inthdr_void = &hll_inthdr;
        } else {
            inthdr_void = (FP_VOID)inthdr_uw;
        }
    } else 	{
        inthdr_void = &Default_Handler;                  // 割込みハンドラの登録解除
    }

    knl_vec_tbl[1 + N_SYSVEC + intno] = inthdr_void;     // 割込みハンドラの登録

    return E_OK;
}

/* 割込みコントローラ制御 API */
/* 割込みの有効化 */
void EnableInt( UINT intno )
{
    UINT	imask;
    UINT	irqn = 1 + N_SYSVEC + intno;
    
    DI(imask);
    out_w((UW)&NVIC->IENR[irqn >> 5], 0x01U << (irqn &  0x1f));            // 割り込みの有効化
    EI(imask);
}

/* 割込みの無効化 */
void DisableInt( UINT intno )
{
	UINT	irqn = 1 + N_SYSVEC + intno;

	out_w((UW)&NVIC->IRER[irqn >> 5], 0x01U << (irqn & 0x1f));
}

/* 割込みのクリア */
void ClearInt( UINT intno )
{
	UINT	irqn = 1 + N_SYSVEC + intno;

	out_w((UW)&NVIC->IPRR[irqn >> 5], 0x01U << (irqn & 0x1f));
}
