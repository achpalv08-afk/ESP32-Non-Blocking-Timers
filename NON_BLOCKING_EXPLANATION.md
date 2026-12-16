# Why this project uses non-blocking code

The project uses `millis()` instead of `delay()` to schedule two independent tasks.

- Every 500 ms, the ESP32 reads the photoresistor and updates the LED.
- Every 2000 ms, it prints the latest sensor reading and LED status.

Each task has its own previous-execution timestamp. The main loop continuously checks whether each interval has elapsed, so it does not stop and wait.

This approach improves responsiveness and makes it easier to add more timed operations later. The program contains no `delay()` call in `loop()`.
