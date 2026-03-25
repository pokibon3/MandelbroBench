#ifndef _FUNCONFIG_H
#define _FUNCONFIG_H

// ============================================================
// UART / printf出力先設定
// ============================================================
// CH32V003: ch32funのSetupUARTがPD5(USART1 TX)を設定する
//           _writeもch32funのものを使用
// CH32V006: ch32funのSetupUARTはPA9を使うため無効化し、
//           main.cppでPD5を自前初期化する

#if defined(CH32V003)
#define FUNCONF_USE_UARTPRINTF    1   // SetupUARTをSystemInit内で呼び出す
#define FUNCONF_USE_DEBUGPRINTF   0
#define FUNCONF_UART_PRINTF_BAUD  115200
#endif

#if defined(CH32V006)
#define FUNCONF_USE_UARTPRINTF    0   // main.cppでuart_pd5_init()を使用
#define FUNCONF_USE_DEBUGPRINTF   0
#endif

// ============================================================
// クロック設定: HSI(24MHz) + PLL x2 = 48MHz (デフォルト設定)
// ============================================================
// FUNCONF_USE_HSI, FUNCONF_USE_PLL, FUNCONF_PLL_MULTIPLIER,
// FUNCONF_SYSTEM_CORE_CLOCKはch32fun.hのデフォルト値をそのまま使用

#endif // _FUNCONFIG_H
