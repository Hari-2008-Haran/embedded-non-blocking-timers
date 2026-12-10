# Non-Blocking Timers in Arduino

A simple Arduino demonstration of running multiple periodic tasks without blocking the main loop.

## Project owner

- **Maintained by:** [Hariharan](https://github.com/Hari-2008-Haran)
- **Repository:** [embedded-non-blocking-timers](https://github.com/Hari-2008-Haran/embedded-non-blocking-timers)

## Aim

Run two periodic tasks at different rates without blocking the main loop.

## Hardware

- Arduino Uno or compatible board
- USB cable
- Built-in LED (`LED_BUILTIN`, usually pin 13)

## Tasks

| Task | Interval | Action |
|---|---:|---|
| LED | 500 ms | Toggle the built-in LED |
| Serial status | 2000 ms | Print a status message |

## Timing approach

The sketch uses `millis()`, the Arduino core's elapsed-time counter maintained using a hardware timer. Each task has its own previous-run timestamp. The loop checks `now - previousTime >= interval` and runs a task only when it is due. Unsigned subtraction keeps the check safe across `millis()` rollover.

## How to run

1. Open `src/non_blocking_timers.ino` in Arduino IDE.
2. Select your board (for example, Arduino Uno) and the correct port.
3. Upload the sketch.
4. Open Serial Monitor at 9600 baud.
5. Watch the built-in LED toggle every 500 ms and status messages appear every 2000 ms.

## Requirements checklist

- [x] No `delay()` in the main loop
- [x] Timer-based scheduling using `millis()` (hardware-timer timebase)
- [x] Two tasks running at different rates

## Why this is non-blocking

A call to `delay()` pauses normal sketch execution. Here, `loop()` keeps running and checks whether each task's interval has elapsed. This keeps the program responsive and makes it easy to add more periodic tasks.

## Original project credit

This repository is based on the public project by [thanveeharshan](https://github.com/thanveeharshan/embedded-non-blocking-timers). The original project and its author are credited here; this repository is maintained under my GitHub account.
