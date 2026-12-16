# ESP32 Non-Blocking Timers

**UpStartInterns - Task 02: Timers and Non-Blocking Code**

## Project overview

This project demonstrates non-blocking timing on an ESP32 using `millis()`. It reads a photoresistor sensor and controls an LED at one rate, while reporting status to the Serial Monitor at another rate.

## Features

- No `delay()` in the main loop.
- Sensor sampling and LED control every **500 ms**.
- Serial reporting every **2000 ms**.
- Two independent timing checks using `millis()`.
- ESP32 analog input and digital output.

## Components

- ESP32 DevKit V1
- Photoresistor sensor module (analog output)
- LED
- 220 ohm resistor

## Wiring

| Component pin | ESP32 / connection |
|---|---|
| Photoresistor VCC | 3V3 |
| Photoresistor GND | GND |
| Photoresistor AO | GPIO 34 |
| LED anode (+) | GPIO 25 through 220 ohm resistor |
| LED cathode (-) | GND |

The included `diagram.json` is the Wokwi wiring layout. If Wokwi reports a component or pin-name issue, create the same connections using the visual editor.

## How the program works

`millis()` returns the number of milliseconds elapsed since the ESP32 started. The program stores the last execution time for each task:

1. When at least 500 ms has elapsed, it reads the sensor and updates the LED.
2. When at least 2000 ms has elapsed, it prints the latest reading and LED state.
3. The loop keeps running between these checks. It does not wait for either interval to finish.

The expression `currentTime - previousTime >= interval` is preferred over comparing against a future timestamp. Unsigned time subtraction also works safely across the `millis()` counter rollover, provided each interval is much shorter than the rollover period.

## LED threshold

The example uses `sensorValue < 2000` to turn the LED on. Sensor modules and wiring can produce different readings. Run the simulation, observe the values in Serial Monitor, and adjust the threshold or reverse the comparison if the LED responds in the opposite direction from your intended light/dark behavior.

## How to run in Wokwi

1. Open https://wokwi.com/ and create a new ESP32 project.
2. Replace the starter sketch with `sketch.ino`.
3. Open the diagram editor and use the connections listed above, or import the supplied `diagram.json` if supported by your project editor.
4. Start the simulation.
5. Open Serial Monitor and set the baud rate to 115200.
6. Change the photoresistor light level and observe the LED and serial output.

## Expected behavior

- Sensor and LED control are checked at 500 ms intervals.
- Serial status is printed at 2000 ms intervals.
- The LED changes according to the configured threshold.

Example output (illustrative values):

```text
ESP32 Non-Blocking Timer Project
Sensor interval: 500 ms
Serial interval: 2000 ms
LDR value: 1250 | LED: ON
LDR value: 2800 | LED: OFF
```

## Why non-blocking code?

A `delay()` call pauses normal execution of the loop. During that pause, the program cannot promptly check other tasks. `millis()` allows the loop to keep running and execute each task when its own interval has elapsed. This makes the program more responsive and easier to extend with additional timed tasks.

## Project files

- `sketch.ino` — ESP32 source code.
- `diagram.json` — Wokwi circuit layout.
- `README.md` — project documentation.
- `NON_BLOCKING_EXPLANATION.md` — short explanation for the task submission.

## Verification checklist

- [ ] No `delay()` in `loop()`.
- [ ] Sensor task runs every 500 ms.
- [ ] Serial reporting task runs every 2000 ms.
- [ ] LED responds to sensor readings.
- [ ] Wokwi simulation tested.
- [ ] Public GitHub repository created and link checked while signed out.
