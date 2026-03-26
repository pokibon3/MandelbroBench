// 20211216_MandelbroBench_NoAA（マンデルブロベンチ）、アスキーアート出力無し（ATmega328PなどRAMの小さなCPU用）
// 参考サイト：ASCIIART(マンデルブロ集合)ベンチマーク http://haserin09.la.coocan.jp/asciiart.html
// 計算だけ実行してAsciiArtのマップ出力無し。計算時間と回数は出力
// 2021/12/16 ラジオペンチ http://radiopench.blog96.fc2.com/

#include "ch32fun.h"
#include <stdio.h>

// リテラル精度の切り替え: コメントを外すとfloat、コメントアウトでdouble
//#define USE_FLOAT

#ifdef USE_FLOAT
    typedef float  real_t;
    #define F(x)   x##f
#else
    typedef double real_t;
    #define F(x)   x
#endif

#if defined(CH32V006)
// CH32V006: SetupUARTはPA9を使うため、PD5を自前で初期化する
static void uart_pd5_init(void) {
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOD | RCC_APB2Periph_USART1;
    GPIOD->CFGLR &= ~(0xf << (4*5));
    GPIOD->CFGLR |= (GPIO_Speed_10MHz | GPIO_CNF_OUT_PP_AF) << (4*5);
    USART1->CTLR1 = USART_WordLength_8b | USART_Parity_No | USART_Mode_Tx;
    USART1->CTLR2 = USART_StopBits_1;
    USART1->CTLR3 = USART_HardwareFlowControl_None;
    USART1->BRR   = UART_BRR;
    USART1->CTLR1 |= CTLR1_UE_Set;
}

extern "C" int _write(int fd, const char *buf, int size) {
    for (int i = 0; i < size; i++) {
        while (!(USART1->STATR & USART_FLAG_TC));
        USART1->DATAR = buf[i];
    }
    return size;
}
#endif // CH32V006

int main(void)
{
    SystemInit();  // CH32V003: SetupUARTがPD5を設定; CH32V006: UART未設定

#if defined(CH32V006)
    uart_pd5_init();
#endif

    printf("System Clock: %lu Hz\r\n", (unsigned long)FUNCONF_SYSTEM_CORE_CLOCK);
    printf("RCC->CTLR:  0x%08lx\r\n", (unsigned long)RCC->CTLR);
    printf("RCC->CFGR0: 0x%08lx\r\n", (unsigned long)RCC->CFGR0);
    printf("FLASH->ACTLR: 0x%08lx\r\n", (unsigned long)FLASH->ACTLR);

    while (1)
    {
        int i, x, y;
        real_t a, b, ca, cb, t;
        int calcCount = 0;
        uint32_t t0, t1;

        t0 = funSysTick32();                    // 開始時間を記録
        for (y = -12; y <= 12; y++) {           // y方向は-12から+12
            for (x = -39; x <= 39; x++) {       // X方向に一つづつ
                ca = x * F(0.0458);
                cb = y * F(0.08333);
                a = ca;
                b = cb;
                for (i = 0; i <= 15; i++) {     // 1座標毎に16回下記の計算を行い、
                    calcCount++;
                    t = a * a - b * b + ca;
                    b = F(2.0) * a * b + cb;
                    a = t;
                    if ((a * a + b * b) > F(4.0)) { // 値が4以上だったら発散したとみなして
                        break;                  // ループを抜ける
                    }
                }
            }                                   // next x
        }                                       // next y
        t1 = funSysTick32();                    // 終了時刻を記録
        uint32_t elapsed_us = (t1 - t0) / DELAY_US_TIME;
        printf("time = %lu us, calc count = %d\r\n", elapsed_us, calcCount);
        Delay_Ms(1000);
    }
}
