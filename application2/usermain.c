#include <trykernel.h>

#define STACK_SIZE 256

/* イベントフラグ生成情報 */
ID  flgid;
T_CFLG  cflg = {
    .flgatr     = TA_TFIFO | TA_WMUL,    // イベントフラグ属性
    .iflgptn    = 0,                    // イベントフラグ初期値
};

/* セマフォ生成情報 */
ID  semid;
T_CSEM  csem = {
    .sematr     = TA_TFIFO | TA_FIRST,  // セマフォ属性
    .isemcnt    = 1,                    // セマフォ資源数の初期値
    .maxsem     = 1,                    // セマフォ資源数の最大値
};

/* ボタン検出タスク生成情報 */
UW  tskstk_btn[STACK_SIZE/sizeof(UW)];    // ボタン検出タスクのスタック
ID  tskid_btn;                      // ボタン検出タスクのID番号
void task_btn(INT stacd, void *exinf);
T_CTSK  ctsk_btn = {
    .tskatr     = TA_HLNG | TA_RNG3 | TA_USERBUF,   // タスク属性
    .task       = &task_btn,
    .itskpri    = 10,
    .stksz      = STACK_SIZE,
    .bufptr     = tskstk_btn,
};

/* LED制御タスク1生成情報 */
UW  tskstk_led1[STACK_SIZE/sizeof(UW)];   // LED制御タスク1のスタック
ID  tskid_led1;                     // LED制御タスク1のID番号
void task_led1(INT stacd, void *exinf);
T_CTSK  ctsk_led1 = {
    .tskatr     = TA_HLNG | TA_RNG3 | TA_USERBUF,   // タスク属性
    .task       = &task_led1,
    .itskpri    = 10,
    .stksz      = STACK_SIZE,
    .bufptr     = tskstk_led1,
};

/* LED制御タスク2生成情報 */
UW  tskstk_led2[STACK_SIZE/sizeof(UW)];   // LED制御タスク2のスタック
ID  tskid_led2;                     // LED制御タスク2のID番号
void task_led2(INT stacd, void *exinf);
T_CTSK  ctsk_led2 = {
    .tskatr     = TA_HLNG | TA_RNG3 | TA_USERBUF,   // タスク属性
    .task       = &task_led2,
    .itskpri    = 10,
    .stksz      = STACK_SIZE,
    .bufptr     = tskstk_led2,
};

static void
putint_(unsigned x)
{
    unsigned char buf[] = "x";

    if (x >= 10U) {
        putint_(x / 10U);
        x %= 10U;
    }
    buf[0] = '0' + x;
    tm_putstring((char *)buf);
}

static void
putint(int x)
{
    if (x < 0) {
        tm_putstring("-");
        x = -x;
    }
    putint_(x);
}

void
println(void)
{
    tm_putstring("\n");
}

/* ボタン検出タスクの実行関数 */
void task_btn(INT stacd, void *exinf)
{
    UW      btn, btn0, diff, buf0 = 512;
    ID      dd;

    dd = tk_opn_dev((UB*)"adca", TD_READ);

    /* D0をスイッチ入力に設定 */
    funPinMode(PD0, GPIO_CFGLR_IN_PUPD);

    /* C7をスイッチ入力に設定 */
    funPinMode(PC7, GPIO_CFGLR_IN_PUPD);

    btn0 = ((funDigitalRead(PD0)<<1) | (funDigitalRead(PC7)));      // スイッチ読込み(初期値)
    while(1) {
        btn = ((funDigitalRead(PD0)<<1) | (funDigitalRead(PC7)));   // スイッチ読込み
        if((diff = btn ^ btn0) != 0) {
            if((diff & 1) && (btn & 1)) {
                tm_putstring("BTN-1 ON\n");
                tk_set_flg(flgid, (1<<1));    // イベントフラグのセット
            }
            if((diff & 2) && (btn & 2)) {
                tm_putstring("BTN-0 ON\n");
                tk_set_flg(flgid, (1<<0));    // イベントフラグのセット
            }
            btn0 = btn;
        }
        {
            UW buf;
            tk_srea_dev(dd, 0, &buf, 1, NULL);
            if (buf != buf0) {
                putint(buf);
                println();
                buf0 = buf;
            }
        }
        tk_dly_tsk(100);                // 0.1秒待ち
    }
}

/* LED制御タスク1の実行関数 */
void task_led1(INT stacd, void *exinf)
{
    UINT flgptn;

    while(1) {
        tk_wai_flg(flgid, (1<<0), TWF_ANDW | TWF_BITCLR, &flgptn, TMO_FEVR);    // フラグ待ち

        tk_wai_sem( semid, 1, TMO_FEVR);    // 資源の獲得
        for(INT i = 0; i <3; i++) {
            funDigitalWrite(PC0, FUN_HIGH); // LEDの点灯
            tk_dly_tsk(500);                // 0.5秒待ち
            funDigitalWrite(PC0, FUN_LOW);  // LEDの消灯
            tk_dly_tsk(500);                // 0.5秒待ち
        }
        tk_sig_sem(semid, 1);               // 資源の返却
    }
}

/* LED制御タスク2の実行関数 */
void task_led2(INT stacd, void *exinf)
{
    UINT flgptn;

    while(1) {
        tk_wai_flg(flgid, (1<<1), TWF_ANDW | TWF_BITCLR, &flgptn, TMO_FEVR);    // フラグ待ち

        tk_wai_sem( semid, 1, TMO_FEVR);    // 資源の獲得
        for(INT i = 0; i <5; i++) {
            funDigitalWrite(PC0, FUN_HIGH); // LEDの点灯
            tk_dly_tsk(100);                // 0.1秒待ち
            funDigitalWrite(PC0, FUN_LOW);  // LEDの消灯
            tk_dly_tsk(100);                // 0.1秒待ち
        }
        tk_sig_sem(semid, 1);               // 資源の返却 
    }
}

static void
timer_handler(UW intno)
{
    static int led = 0;

    TIM2->INTFR &= ~(1 << 0);

    funDigitalWrite(PC0, (led ^= 1));
}

int usermain(void)
{
    RCC->APB1PCENR |= RCC_APB1Periph_TIM2;
    RCC->APB2PCENR |= (RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOC);
#if 0
    if (FLASH->STATR & (1<<14)) {
        NVIC_SystemReset();
    }
    FLASH->KEYR = FLASH_KEY1;
    FLASH->KEYR = FLASH_KEY2;
    FLASH->BOOT_MODEKEYR = FLASH_KEY1;
    FLASH->BOOT_MODEKEYR = FLASH_KEY2;
    FLASH->STATR |= (1<<14);
    FLASH->CTLR = CR_LOCK_Set;
    funPinMode(PD4, GPIO_CFGLR_OUT_10Mhz_PP);
#endif
    /* C0を出力に設定 */
    funPinMode(PC0, GPIO_CFGLR_OUT_10Mhz_PP);

    /* イベントフラグの生成*/
    flgid = tk_cre_flg(&cflg);

    /* セマフォの生成 */
    semid = tk_cre_sem(&csem);

    /* ボタン検出タスクの生成、実行 */
    tskid_btn = tk_cre_tsk(&ctsk_btn);
    tk_sta_tsk(tskid_btn, 0);

    /* LED制御タスク1の生成、実行 */
    tskid_led1 = tk_cre_tsk(&ctsk_led1);
    tk_sta_tsk(tskid_led1, 0);

    /* LED制御タスク2の生成、実行 */
    tskid_led2 = tk_cre_tsk(&ctsk_led2);
    tk_sta_tsk(tskid_led2, 0);

    T_DINT const dint = {
        .intatr = TA_HLNG,
        .inthdr = &timer_handler,
    };

    tk_def_int(22, &dint);
    EnableInt(22);

    // TIM2の設定
    TIM2->SWEVGR |= TIM_UG;
    TIM2->CTLR1 |= TIM_ARPE;
    TIM2->DMAINTENR |= TIM_UIE;
    TIM2->PSC = 47999;
    TIM2->ATRLR = 1000;

    // TIM2有効
    TIM2->CTLR1 |= TIM_CEN;

    return 0;
}
