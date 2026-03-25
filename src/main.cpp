// 20211216_MandelbroBench_NoAA（マンデルブロベンチ）、アスキーアート出力無し（ATmega328PなどRAMの小さなCPU用）
// 参考サイト：ASCIIART(マンデルブロ集合)ベンチマーク http://haserin09.la.coocan.jp/asciiart.html
// 計算だけ実行してAsciiArtのマップ出力無し。計算時間と回数は出力
// 2021/12/16 ラジオペンチ http://radiopench.blog96.fc2.com/

#if defined(ARDUINO)
#include <Arduino.h>

void setup() {
  int   i, x, y;
  float a, b, ca, cb, t;
  int   calcCount = 0;
  unsigned long t0, t1;
  Serial.begin(115200);
  while(!Serial){                     // シリアルがレディになるまで待つ
  }
  Serial.println("Start"); Serial.println();
  t0 = micros();                      // 開始時間を記録
  for (y = -12; y <= 12; y++) {       // y方向は-12から+12
    for (x = -39; x <= 39; x++) {     // X方向に一つづつ
      ca = x * 0.0458f;
      cb = y * 0.08333f;
      a  = ca;
      b  = cb;
      for (i = 0; i <= 15; i++) {     // 1座標毎に16回下記の計算を行い、
        calcCount++;
        t = a * a - b * b + ca;
        b = 2.0f * a * b + cb;
        a = t;
        if ((a * a + b * b) > 4.0f) {  // 値が4以上だったら発散したとみなして
          break;                      // ループを抜ける
        }
      }
    }                                 // next x
  }                                   // next y

  t1 = micros();                      // 終了時刻を記録
  Serial.print("time = ");
  Serial.print(t1 - t0);              // 実行時間を出力
  Serial.print(" us, calc count = ");
  Serial.println(calcCount);          // 総計算回数を出力
}

void loop() {
}

#else // ch32v003fun

#include "ch32fun.h"
#include <stdio.h>

// ch32funのSetupUARTはCH32V006でPA9をTXに設定するため、
// PD5をTXにするUARTを自前で初期化する
static void uart_pd5_init(void) {
  // GPIOD, USART1 クロック有効化（CH32V006のUSART1デフォルトTXはPD5）
  RCC->APB2PCENR |= RCC_APB2Periph_GPIOD | RCC_APB2Periph_USART1;
  // PD5: AF push-pull出力（リマップなし）
  GPIOD->CFGLR &= ~(0xf << (4*5));
  GPIOD->CFGLR |= (GPIO_Speed_10MHz | GPIO_CNF_OUT_PP_AF) << (4*5);
  // USART1: 115200 8N1 TX
  USART1->CTLR1 = USART_WordLength_8b | USART_Parity_No | USART_Mode_Tx;
  USART1->CTLR2 = USART_StopBits_1;
  USART1->CTLR3 = USART_HardwareFlowControl_None;
  USART1->BRR   = UART_BRR;
  USART1->CTLR1 |= CTLR1_UE_Set;
}

int _write(int fd, const char *buf, int size) {
  for (int i = 0; i < size; i++) {
    while (!(USART1->STATR & USART_FLAG_TC));
    USART1->DATAR = buf[i];
  }
  return size;
}

int main() {
  SystemInit();
  uart_pd5_init();

  int   i, x, y;
  float a, b, ca, cb, t;
  int   calcCount = 0;
  uint32_t t0, t1;

  while(1) {
    calcCount = 0;
    printf("Start\r\n");
    t0 = funSysTick32();                // 開始時間を記録
    for (y = -12; y <= 12; y++) {       // y方向は-12から+12
      for (x = -39; x <= 39; x++) {     // X方向に一つづつ
        ca = x * 0.0458f;
        cb = y * 0.08333f;
        a  = ca;
        b  = cb;
        for (i = 0; i <= 15; i++) {     // 1座標毎に16回下記の計算を行い、
          calcCount++;
          t = a * a - b * b + ca;
          b = 2.0f * a * b + cb;
          a = t;
          if ((a * a + b * b) > 4.0f) {  // 値が4以上だったら発散したとみなして
            break;                      // ループを抜ける
          }
        }
      }                                 // next x
    }                                   // next y

    t1 = funSysTick32();                // 終了時刻を記録
    uint32_t elapsed_us = (t1 - t0) / DELAY_US_TIME;
    printf("time = %lu us, calc count = %d\r\n", elapsed_us, calcCount);
    Delay_Ms(1000);
  }
  return 0;
}

#endif
