# MandelbroBench for UIAPduino on PlatformIO

マンデルブロ集合の計算ベンチマークを `UIAPduino` シリーズで実行するプロジェクトです。
`PlatformIO` + `ch32v003fun` フレームワークを使用します。

参考: [ASCIIART(マンデルブロ集合)ベンチマーク](http://haserin09.la.coocan.jp/asciiart.html)

## 対応ボード

| env | ボード | フレームワーク |
|-----|--------|---------------|
| `uiapduino_ch32v003_o3` | UIAPduino Pro Micro CH32V003 v1.4 | ch32v003fun |
| `uiapduino_ch32v006_o3` | UIAPduino Pro Micro CH32V006 v1.1 | ch32v003fun |

デフォルトは `uiapduino_ch32v006_o3`。

## Requirements

- PlatformIO CLI または PlatformIO IDE
- WCH-Link デバッガ
- UIAPduino Pro Micro CH32V003 v1.4 または UIAPduino CH32V006

## Build

```bash
# デフォルト環境 (CH32V006)
pio run

# 環境を指定してビルド
pio run -e uiapduino_ch32v003_o3
pio run -e uiapduino_ch32v006_o3
```

## Upload

```bash
pio run -t upload
pio run -e uiapduino_ch32v003_o3 -t upload
```

## Serial output

115200 baud、UART TX = PD5

```bash
screen /dev/tty.usbmodem... 115200
# 終了: Ctrl+A → K → Y
```

出力例:
```
time = 745123 us, calc count = 34918
```

## 浮動小数点精度の切り替え

`src/main.cpp` の先頭で `USE_FLOAT` を定義すると `float`、コメントアウトで `double` を使用します。

```cpp
//#define USE_FLOAT   // コメントを外すとfloat、コメントアウトでdouble
```

CH32V006 は `zmmul` 拡張（ハードウェア乗算命令）を持つため、CH32V003 より約2倍高速です。
どちらもクロックは 48MHz (HSI 24MHz × PLL ×2)、ソフトウェア浮動小数点演算です。

## Files

- `platformio.ini`: PlatformIO 環境設定
- `src/main.cpp`: ベンチマーク本体
- `src/funconfig.h`: ch32v003fun フレームワーク設定
- `mandelbro.ino`: オリジナルソース（参照用）
