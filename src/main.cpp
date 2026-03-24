// 20211216_MandelbroBench_NoAA（マンデルブロベンチ）、アスキーアート出力無し（ATmega328PなどRAMの小さなCPU用）
// 参考サイト：ASCIIART(マンデルブロ集合)ベンチマーク http://haserin09.la.coocan.jp/asciiart.html
// 計算だけ実行してAsciiArtのマップ出力無し。計算時間と回数は出力
// 2021/12/16 ラジオペンチ http://radiopench.blog96.fc2.com/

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
