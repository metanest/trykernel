/* 
 *** Try Kernel
 *      システムライブラリ 
*/
#include <trykernel.h>
#include <knldef.h>

/* USART1の初期化 */
void
tm_com_init(void)
{
#if 0
    int const bitrate = 115200;

    // Enable GPIOD and USART and Alternate Function.
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOD | RCC_APB2Periph_USART1 | RCC_APB2Periph_AFIO;

    //AFIO->PCFR1 |= AFIO_PCFR1_USART1_REMAP_1;

    // Push-Pull, 10MHz Output, GPIO D5, with Alternate Function
    GPIOD->CFGLR &= ~(0xf<<(4*5));
    GPIOD->CFGLR |= (GPIO_Speed_10MHz | GPIO_CNF_OUT_PP_AF)<<(4*5);

    // 115200, 8n1.  Note if you don't specify a mode, USART remains off even when UE_Set.
    USART1->CTLR1 = USART_WordLength_8b | USART_Parity_No | USART_Mode_Tx;
    USART1->CTLR2 = USART_StopBits_1;
    USART1->CTLR3 = USART_HardwareFlowControl_None;

    USART1->BRR = (48000000 + bitrate/2) / bitrate;

    USART1->CTLR1 |= CTLR1_UE_Set;
#else
    // Clear out the sending flag.
    *DMDATA1 = 0x00;
    *DMDATA0 = 0x80;
#endif
}

static void handle_debug_input( int numbytes, uint8_t * data ) { (void)numbytes; (void)data; }

static void internal_handle_input( volatile uint32_t * dmdata0 )
{
        uint32_t dmd0 = *dmdata0;
        int bytes = (dmd0 & 0x3f) - 4;
        if( bytes > 0 && bytes < 16 )
        {
                handle_debug_input( bytes, ((uint8_t*)dmdata0) + 1 );
        }
}

static int
strlen(char const *s)
{
    int cnt = 0;
    while (*s++) {
        cnt += 1;
    }
    return cnt;
}
#if 0
static int
putchar(int const c)
{
        if( ( *DMDATA0 & 0xc0 ) == 0xc0 ) return 0;

        int timeout = 0x100000;
        uint32_t lastdmd = 0;

        while( ( lastdmd = (*DMDATA0) ) & 0x80 )
        {
                if( timeout-- == 0 )
                {
                        *DMDATA0 |= 0xc0;
                        return 0;
                }
        }

        // Simply seeking input.
        if( lastdmd ) internal_handle_input( (uint32_t*)DMDATA0 );

        // Write out character.
        *DMDATA0 = 0x85 | ((const char)c<<8);
        return 1;
}
#endif
/* デバッグ用UART出力 */
UINT
tm_putstring(char *str)
{
#if 0
    UINT	cnt = 0;

    while (*str) {
        while (!(USART1->STATR & USART_FLAG_TC)) {
            /* 送信FIFOの空き待ち */
        }
        USART1->DATAR = *str++;                                 /* データ送信 */
        cnt++;
    }
    return cnt;
#else
        int size = strlen(str);

        if( ( *DMDATA0 & 0xc0 ) == 0xc0 ) return 0;

        char buffer[4] = { 0 };
        int place = 0;
        uint32_t lastdmd;
        uint32_t timeout = 0x100000; // Give up after ~120ms

        if( size == 0 )
        {
                lastdmd = (*DMDATA0);
                if( lastdmd && !(lastdmd&0x80) ) internal_handle_input( (uint32_t*)DMDATA0 );
        }
        while( place < size )
        {
                int tosend = size - place;
                if( tosend > 7 ) tosend = 7;

                while( ( lastdmd = (*DMDATA0) ) & 0x80 )
                {
                        if( timeout-- == 0 )
                        {
                                *DMDATA0 |= 0xc0;
                                return 0;
                        }
                }

                if( lastdmd ) internal_handle_input( (uint32_t*)DMDATA0 );

                timeout = 0x100000;

                int t = 3;
                while( t < tosend )
                {
                        buffer[t-3] = str[t+place];
                        t++;
                }
                *DMDATA1 = *(uint32_t*)&(buffer[0]);
                t = 0;
                while( t < tosend && t < 3 )
                {
                        buffer[t+1] = str[t+place];
                        t++;
                }
                buffer[0] = 0x80 | (tosend + 4);
                *DMDATA0 = *(uint32_t*)&(buffer[0]);

                //buf += tosend;
                place += tosend;
        }

        return size;
#endif
}
