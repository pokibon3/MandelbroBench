# MandelbroBench for UIAPduino on PlatformIO

This project is prepared to run the Mandelbrot benchmark on `UIAPduino Pro Micro CH32V003 v1.4` using `PlatformIO` with the Arduino framework.

## Requirements

- PlatformIO CLI or PlatformIO IDE
- A `UIAPduino Pro Micro CH32V003 v1.4`

## Build

```bash
pio run
```

## Upload

1. Put the board into write standby mode.
   Press and hold reset, connect USB, then release reset immediately.
2. Run:

```bash
pio run -t upload
```

This project uses `minichlink` with the UIAPduino VID/PID selector `0x1209b803`.

## Serial output

The sketch prints the benchmark result at `115200` baud.

On this board, `Serial` is UART-style output, so you typically need a USB-to-serial adapter or equivalent debug wiring to read the output.

## Files

- `platformio.ini`: PlatformIO environment for UIAPduino
- `src/main.cpp`: Arduino sketch adapted from the original `mandelbro.ino`
- `mandelbro.ino`: original source kept as reference
