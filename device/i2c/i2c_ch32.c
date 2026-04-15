/* 
 *** Try Kernel v2  I2C デバイスドライバ
*/

#include <trykernel.h>
#include "dev_i2c.h"
#include "i2c_sysdep.h"

#define  I2C_EVENT_MASTER_MODE_SELECT ((uint32_t)0x00030001)  /* BUSY, MSL and SB flag */
#define  I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED ((uint32_t)0x00070082)  /* BUSY, MSL, ADDR, TXE and TRA flags */
#define  I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED ((uint32_t)0x00030002)  /* BUSY, MSL and ADDR flags */
#define  I2C_EVENT_MASTER_BYTE_TRANSMITTED ((uint32_t)0x00070084)  /* TRA, BUSY, MSL, TXE and BTF flags */
#define  I2C_EVENT_MASTER_BYTE_RECEIVED ((uint32_t)0x00030040)  /* BUSY, MSL and RXNE flags */

#define TIMEOUT_MAX 100000

/*----------------------------------------------------------------------
 * デバイス制御データ
*/
typedef struct {
    ID      semid;      /* セマフォID */
    UW      init;       /* 初期化フラグ */
    UINT    omode;      /* オープンモード */
    UW      sadr;       /* スレーブアドレス */
    UW      sdat_num;   /* 送信データ数 */
    UW      rdat_num;   /* 受信データ数 */
    UB const *sbuf;     /* 送信バッファ*/
    UB      *rbuf;      /* 受信バッファ */
} T_I2C_LLDCB;
static T_I2C_LLDCB	ll_devcb[DEV_I2C_UNITNM];

/* ドライバ状態 */
#define	I2C_STS_START       0x0000
#define	I2C_STS_RESTART     0x0001
#define	I2C_STS_STOP        0x0003
#define	I2C_STS_SEND        0x0004
#define	I2C_STS_RECV        0x0005
#define	I2C_STS_TOP	        0x8000

/*----------------------------------------------------------------------
 * デバイス初期化
 */
static void i2c_init(void)
{
    RCC->APB1PCENR |= RCC_APB1Periph_I2C1;
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO;

    AFIO->PCFR1 |= AFIO_PCFR1_I2C1_HIGH_BIT_REMAP; // SCL=PC5, SDA=PC6

    funPinMode(PC6, GPIO_CFGLR_OUT_10Mhz_AF_OD);  // SDA
    funPinMode(PC5, GPIO_CFGLR_OUT_10Mhz_AF_OD);  // SCL

    I2C1->CTLR1 = 0;     // I2Cモジュール無効
}

/*----------------------------------------------------------------------
 * デバイスオープン関数
 */
ER dev_i2c_open(UW unit, UINT omode)
{
    T_CSEM  csem = {
        .isemcnt    = 1,
        .maxsem     = 1,
    };
    ER  err;

    if(unit >=DEV_I2C_UNITNM) return E_PAR;
    if(ll_devcb[unit].init == FALSE) {
        err = tk_cre_sem(&csem);       // 排他制御用のセマフォ生成
        if(err < E_OK) return err;

        i2c_init();
        ll_devcb[unit].semid = (ID)err;
        ll_devcb[unit].omode = omode;
        ll_devcb[unit].init = TRUE;

        I2C1->CTLR1 = 0;         // I2Cモジュール無効

        uint16_t tempreg;

        // Reset I2C1 to init all regs
        RCC->APB1PRSTR |= RCC_APB1Periph_I2C1;
        RCC->APB1PRSTR &= ~RCC_APB1Periph_I2C1;

        // set freq
        tempreg = I2C1->CTLR2;
        tempreg &= ~I2C_CTLR2_FREQ;
        tempreg |= (48000000/2000000) & I2C_CTLR2_FREQ;
        I2C1->CTLR2 = tempreg;

        // Set clock config
        tempreg = 0;
        // 36% duty cycle
        tempreg = (48000000/(25*400000))&I2C_CKCFGR_CCR;
        tempreg |= I2C_CKCFGR_DUTY;
        tempreg |= I2C_CKCFGR_FS;
        I2C1->CKCFGR = tempreg;
    }
    return E_OK;
}

/*
 * check for 32-bit event codes
 */
static uint8_t i2c_chk_evt(uint32_t event_mask)
{
    /* read order matters here! STAR1 before STAR2!! */
    uint32_t status = I2C1->STAR1 | (I2C1->STAR2<<16);
    return (status & event_mask) == event_mask;
}

/*----------------------------------------------------------------------
 * I2C通信実行
 */
static ER i2c_trans(INT unit)
{
    T_I2C_LLDCB	*p_cb;
    UINT		state	= I2C_STS_START;
    ER		err	= E_OK;
    int timeout;

    p_cb			= &ll_devcb[unit];

    I2C1->CTLR1 |= I2C_CTLR1_PE;             // I2Cモジュール有効
    I2C1->CTLR1 |= I2C_CTLR1_ACK;

    if(p_cb->sdat_num) {
        state = I2C_STS_SEND;
    } else if(p_cb->rdat_num) {
        state = I2C_STS_RECV;
    } else {
        err = E_PAR;
        state = I2C_STS_STOP;
    }

    // wait for not busy
    timeout = TIMEOUT_MAX;
    while ((I2C1->STAR2 & I2C_STAR2_BUSY) && (timeout--))
        ;
    if (timeout == -1) {
        err = -99;
        goto quit;
    }
    // Set START condition
    I2C1->CTLR1 |= I2C_CTLR1_START;

    // wait for master mode select
    timeout = TIMEOUT_MAX;
    while ((!i2c_chk_evt(I2C_EVENT_MASTER_MODE_SELECT)) && (timeout--))
        ;
    if (timeout == -1) {
        err = -100;
        goto quit;
    }

    while(state != I2C_STS_STOP) {
        switch(state){
        case I2C_STS_SEND:
            // send 7-bit address + write flag
            I2C1->DATAR = (p_cb->sadr)<<1;

            timeout = TIMEOUT_MAX;
            while ((!i2c_chk_evt(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED)) && (timeout--))
                ;
            if (timeout == -1) {
                err = -101;
                goto quit;
            }

            while ((p_cb->sdat_num)--) {
                // wait for TX Empty
                timeout = TIMEOUT_MAX;
                while ((!(I2C1->STAR1 & I2C_STAR1_TXE)) && (timeout--))
                    ;
                if (timeout == -1) {
                    err = -98;
                    goto quit;
                }

                // send command
                I2C1->DATAR = *(p_cb->sbuf)++;
            }

            // wait for tx complete
            timeout = TIMEOUT_MAX;
            while ((!i2c_chk_evt(I2C_EVENT_MASTER_BYTE_TRANSMITTED)) && (timeout--))
                ;
            if (timeout == -1) {
                err = -102;
                goto quit;
            }

            if (p_cb->rdat_num) {
                // set RESTART condition
                I2C1->CTLR1 |= I2C_CTLR1_START;

                int timeout;

                // wait for master mode select
                timeout = TIMEOUT_MAX;
                while ((!i2c_chk_evt(I2C_EVENT_MASTER_MODE_SELECT)) && (timeout--))
                    ;
                if (timeout == -1) {
                    err = -103;
                    goto quit;
                }

                state = I2C_STS_RECV;
            } else {
                // set STOP condition
                I2C1->CTLR1 |= I2C_CTLR1_STOP;
                state = I2C_STS_STOP;
            }
            break;
        case I2C_STS_RECV:
            // send 7-bit address + read flag
            I2C1->DATAR = (((p_cb->sadr)<<1) | 1);

            while (!i2c_chk_evt(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED))
                ;

            while (p_cb->rdat_num) {
                if(--(p_cb->rdat_num)) {
                    ;
                } else {	// Last data
                    I2C1->CTLR1 &= ~I2C_CTLR1_ACK;
                    I2C1->CTLR1 |= I2C_CTLR1_STOP;
                    state = I2C_STS_STOP;
                }

                while (!i2c_chk_evt(I2C_EVENT_MASTER_BYTE_RECEIVED))
                    ;

                *(p_cb->rbuf)++ = I2C1->DATAR;
            }
            break;
        default:
            break;
        }
    }

    // wait for not busy
    while (I2C1->STAR2 & I2C_STAR2_BUSY)
        ;
quit:
    I2C1->CTLR1 = 0;                // I2Cモジュール無効

    return err;
}

/*----------------------------------------------------------------------
 * 通信パラメータ設定
 */
static void set_com_start(UW unit, UW sadr, UW sdat_num, UW rdat_num, UB const *sbuf, UB *rbuf)
{
    ll_devcb[unit].sadr     = sadr;         /* スレーブアドレス */
    ll_devcb[unit].sdat_num = sdat_num;     /* 送信データ数 */
    ll_devcb[unit].rdat_num = rdat_num;     /* 受信データ数 */
    ll_devcb[unit].sbuf     = sbuf;         /* 送信バッファ */
    ll_devcb[unit].rbuf     = rbuf;         /* 受信バッファ */
}

/*----------------------------------------------------------------------
 * デバイスリード関数
 */
ER dev_i2c_read(UW unit, UW sadr, void *buf_, SZ size, SZ *asize)
{
    UB *buf = buf_;
    ER	err;

    if(unit >=DEV_I2C_UNITNM) return E_PAR;

    err = tk_wai_sem( ll_devcb[unit].semid, 1, TMO_FEVR);
    if(err < E_OK) return err;

    set_com_start( unit, sadr, 0, size, NULL, buf);
    err = i2c_trans(unit);
    if(asize != NULL) *asize = (err == E_OK)?size:0;

    tk_sig_sem( ll_devcb[unit].semid, 1);
    return err;
}

/*----------------------------------------------------------------------
 * デバイスライト関数
 */
ER dev_i2c_write(UW unit, UW sadr, void const *buf_, SZ size, SZ *asize)
{
    UB const *buf = buf_;
    T_I2C_EXEC  *p_ex;
    ER          err;

    if(unit >=DEV_I2C_UNITNM) return E_PAR;

    err = tk_wai_sem( ll_devcb[unit].semid, 1, TMO_FEVR);
    if(err < E_OK) return err;

    if(sadr == TDN_I2C_EXEC) {
        p_ex = (T_I2C_EXEC*)buf;
        set_com_start( unit, p_ex->sadr, 1, 1, p_ex->sbuf, p_ex->rbuf);
    } else {
        set_com_start( unit, sadr, size, 0, buf, NULL);
    }

    err = i2c_trans(unit);
    if(asize != NULL) *asize = (err == E_OK)?size:0;

    tk_sig_sem( ll_devcb[unit].semid, 1);
    return err;
}
