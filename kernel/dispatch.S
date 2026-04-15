/* 
 *** Try Kernel
 *      ディスパッチャ
*/
    .align 2
interrupt_enabler:
    li      a3, 0x80
    csrs    mstatus, a3
    csrw    mepc, ra
    mret

    .align 2
    .globl dispatch_entry

dispatch_entry:
    csrci	mstatus, 8	// 割込み禁止

    /* ① 実行中の関数の実行コンテキスト情報をスタックに退避 */
    addi    sp, sp, -4*14
    sw      t0, 0(sp)
    sw      t1, 4(sp)
    sw      t2, 8(sp)
    sw      s0, 12(sp)
    sw      s1, 16(sp)
    sw      a0, 20(sp)
    sw      a1, 24(sp)
    sw      a2, 28(sp)
    sw      a3, 32(sp)
    sw      a4, 36(sp)
    sw      a5, 40(sp)
    sw      ra, 44(sp)

    csrr    a0, mepc
    sw      a0, 48(sp)
    csrr    a0, mstatus
    sw      a0, 52(sp)

    li		a0, 1
    la		a1, disp_running
    sw		a0, 0(a1)

    /* ② 現在実行中のタスクの確認 */
    la      a0, cur_task
    lw      a1, 0(a0)
    beqz    a1, disp_010  // 実行中のタスク無し(cur_task == NULL) ならば disp_010へ

    /* ③ 実行コンテキスト情報へのポインタを実行中のタスクのTCBに格納 */
    sw      sp, 0(a1)

disp_010:
    /* ④ 次に実行するタスクの確認 */
    la      a1, sche_task
    lw      a2, 0(a1)
    bnez    a2, disp_030

    /* ⑤ 次に実行するタスクが無かった場合の処理 */
    sw      a2, 0(a0)
disp_020:
    //jal		interrupt_enabler
    csrsi	mstatus, 8	// 割込み許可
    nop				// 割込みを受付けるために、ここに
    nop				// 2個以上の nop が必要らしい
    csrci	mstatus, 8	// 割込み禁止

    lw      a2, 0(a1)
    beqz    a2, disp_020

    /* ⑥ 実行するタスクの切り替え */
disp_030:
    sw      a2, 0(a0)
    lw      sp, 0(a2)

    la      a0, disp_running
    sw      zero, 0(a0)

    /* ⑦ スタック上のコンテキスト情報の復元 */
    lw      t0, 48(sp)
    csrw    mepc, t0
    lw      t0, 52(sp)
    csrw    mstatus, t0

    lw      t0, 0(sp)
    lw      t1, 4(sp)
    lw      t2, 8(sp)
    lw      s0, 12(sp)
    lw      s1, 16(sp)
    lw      a0, 20(sp)
    lw      a1, 24(sp)
    lw      a2, 28(sp)
    lw      a3, 32(sp)
    lw      a4, 36(sp)
    lw      a5, 40(sp)
    lw      ra, 44(sp)
    addi    sp, sp, 4*14

    mret
