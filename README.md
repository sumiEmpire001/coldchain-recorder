# coldchain-recorder

Temperature-excursion tracking with configurable acceptable range, duration-based alarms and recovery resets. In-memory prototype only: not certified for medical or food cold-chain monitoring.

## Tests

```bash
python -m unittest discover -s tests -v
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```

## Arduino / ESP32 C++ implementation

The Python recorder and existing C++ temperature-excursion recorder are retained. A new `SampleWatchdog.h` detects missing temperature samples independently of excursion duration. It starts unhealthy, latches invalid or stale samples, and recovers only after a valid sample. Timeout configuration is bounded below half the uint32 clock range.

The watchdog uses unsigned elapsed-time arithmetic for `millis()` rollover and a half-range ordering check to reject backward/out-of-order clock observations. As with any 32-bit wrap-safe clock, callers must check it often enough that no single unobserved interval reaches 2^31 milliseconds.

Host tests cover startup, timeout boundary, invalid sample, recovery, rollover and backward-clock rejection. The existing potentiometer/LED example uses Uno A0/D8 or classic ESP32 GPIO34/18. Add a calibrated probe, retained logging and an independent alarm system for real monitoring. This project is not approved for medication, vaccines, food safety or regulated cold-chain use; hardware and calibration remain unverified.
