/* 
 *** Try Kernel
 *      コンテキスト管理
*/

#include <typedef.h>
#include <syslib.h>
#include <sysdef.h>
#include <knldef.h>

/* スタック上の実行コンテキスト情報 */
typedef struct {
    UW  t[3];       /* t0-t2 レジスタの値 */
    UW  s[2];       /* s0-s1 レジスタの値 */
    UW  a[6];       /* a0-a5 レジスタの値 */
    UW  ra;         /* ra レジスタの値 */
    UW  mepc;       /* mepc レジスタの値 */
    UW  mstatus;    /* mstatus レジスタの値 */
} StackFrame;

/* 初期実行コンテキストの作成 */
void *
make_context(UW *sp, UINT ssize, FP_TSKENT fp)
{
    StackFrame	*sfp;

    /* スタック上の実行コンテキスト情報へのポインタをsfpに設定 */
    sfp = (StackFrame *)((UW)sp + ssize);
    --sfp;

    /* 実行コンテキスト情報の初期化 */
    sfp->mstatus    = 0x1880;
    sfp->mepc       = (UW)fp;

    return (void *)sfp;
}
