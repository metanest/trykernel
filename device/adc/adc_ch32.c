/* 
 *** Try Kernel v2  A/DC デバイスドライバ
*/

#include <trykernel.h>
#include "dev_adc.h"
#include "adc_sysdep.h"

/*----------------------------------------------------------------------
 * デバイス制御データ
*/
typedef struct {
    ID      semid;      // 排他制御用のセマフォID
    ID      flgid;      // ハンドラからの通知用イベントフラグID
    UW      init;       // 初期化フラグ
    UINT    omode;      // オープンモード
    UW      data;       // リードデータ
} T_ADC_LLDCB;
static T_ADC_LLDCB	ll_devcb;

/*----------------------------------------------------------------------
 * 割り込みハンドラ
 */
void adc_inthdr( UINT intno);
T_DINT dint_adc = {
    .intatr = TA_HLNG,
    .inthdr = &adc_inthdr,
};

void adc_inthdr( UINT intno)
{
    ll_devcb.data = ADC1->RDATAR;
    tk_set_flg(ll_devcb.flgid, 1);
}

/*----------------------------------------------------------------------
 * デバイス初期化
 */
static void adc_init(void)
{
    RCC->APB2PCENR |= RCC_APB2Periph_ADC1;
    // Reset ADC.
    RCC->APB2PRSTR |= RCC_APB2Periph_ADC1;
    RCC->APB2PRSTR &= ~RCC_APB2Periph_ADC1;

/* アナログ入力端子初期化 */
    /* PA2 : ANALOG_0 */
    funPinMode(PA2, GPIO_CFGLR_IN_ANALOG);

    /* PA1 : ANALOG_1 */
    funPinMode(PA1, GPIO_CFGLR_IN_ANALOG);

    /* PC4 : ANALOG_2 */
    funPinMode(PC4, GPIO_CFGLR_IN_ANALOG);

    /* PD2 : ANALOG_3 */
    funPinMode(PD2, GPIO_CFGLR_IN_ANALOG);

    // set sampling time for all channels to 15 (A good middleground) ADC_SMP0_1.
    ADC1->SAMPTR2 = (ADC_SMP0_1<<(3*0)) | (ADC_SMP0_1<<(3*1)) | (ADC_SMP0_1<<(3*2)) | (ADC_SMP0_1<<(3*3)) | (ADC_SMP0_1<<(3*4)) | (ADC_SMP0_1<<(3*5)) | (ADC_SMP0_1<<(3*6)) | (ADC_SMP0_1<<(3*7)) | (ADC_SMP0_1<<(3*8)) | (ADC_SMP0_1<<(3*9));
    ADC1->SAMPTR1 = (ADC_SMP0_1<<(3*0)) | (ADC_SMP0_1<<(3*1)) | (ADC_SMP0_1<<(3*2)) | (ADC_SMP0_1<<(3*3)) | (ADC_SMP0_1<<(3*4)) | (ADC_SMP0_1<<(3*5));

    /* A/DC有効 */
    ADC1->CTLR2 |= ADC_ADON | ADC_EXTSEL;

    // Reset calibration
    ADC1->CTLR2 |= CTLR2_RSTCAL_Set;
    while(ADC1->CTLR2 & CTLR2_RSTCAL_Set);

    // Calibrate
    ADC1->CTLR2 |= CTLR2_CAL_Set;
    while(ADC1->CTLR2 & CTLR2_CAL_Set);

    // 割込み有効化
    ADC1->CTLR1 |= ADC_EOCIE;
}

/*----------------------------------------------------------------------
 * デバイスオープン関数
 */
ER dev_adc_open(UW unit, UINT omode)
{
    T_CSEM  csem = {
        .isemcnt    = 1,
        .maxsem     = 1,
    };
    T_CFLG  cflg = {
        .flgatr     = TA_TFIFO | TA_WMUL,
        .iflgptn    = 0,
    };
    ER  err;

    if(omode & TD_WRITE) return E_PAR;  // オープンモードが書込みは不可
    if(ll_devcb.init) return E_OK;      // 初期化済み

    err = tk_cre_sem(&csem);        // 排他制御用のセマフォ生成
    if(err < E_OK) return err;
    ll_devcb.semid = (ID)err;

    err = tk_cre_flg(&cflg);        // 割り込みハンドラからの通知用イベントフラグ生成
    if(err < E_OK) return err;
    ll_devcb.flgid = (ID)err;

    tk_def_int(INTNO_ADC, &dint_adc);   // 割り込みハンドラの登録

    ll_devcb.omode = omode;
    ll_devcb.init = TRUE;

    adc_init();                                         // A/DC初期化

    return E_OK;
}

/*----------------------------------------------------------------------
 * デバイスリード関数
 */
ER dev_adc_read(UW unit, UW ch, void *buf_, SZ size, SZ *asize)
{
    UW      *buf = buf_;
    UINT    flgptn;
    ER      err;

    if(ch<0 || ch>(ADC_CH_NUM-1)) return E_PAR;
    if(size != 1) return E_PAR;

    err = tk_wai_sem( ll_devcb.semid, 1, TMO_FEVR);             // 排他の開始
    if(err < E_OK) return err;

    //while((in_w(ADC_CS)&ADC_CS_READY)==0);                    // ADCのレディ待ち

    ClearInt(INTNO_ADC);
    EnableInt(INTNO_ADC);                                       // 割り込み有効
    ADC1->RSQR3 = ch;
    ADC1->CTLR2 |= ADC_SWSTART;                                 // AD変換の開始

    tk_wai_flg(ll_devcb.flgid, 1, TWF_ANDW | TWF_CLR, &flgptn, TMO_FEVR); // 変換完了待ち

    DisableInt(INTNO_ADC);                                      // 割り込み無効
    *buf = ll_devcb.data;                                       // 変換値の取得
    if(asize != NULL) *asize = size;

    tk_sig_sem( ll_devcb.semid, 1);                             // 排他の終了
    return E_OK;
}
