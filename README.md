# coldchain-recorder

Temperature-excursion tracking with configurable acceptable range, duration-based alarms and recovery resets. In-memory prototype only: not certified for medical or food cold-chain monitoring.

## Requirements and tests

Python 3.10+; standard library only.

```bash
python -m unittest discover -s tests -v
```

## C++ Arduino / ESP32 implementation

The Python recorder is retained. The C++11 recorder at `arduino/ColdChainRecorder/src/ColdChainRecorder.h` tracks temperature excursions and delayed alarms. It uses unsigned modular timestamp deltas to accept normal uint32 seconds rollover while rejecting duplicate, backwards/ambiguous intervals and configurations at or beyond half-range. Its `AlarmLatch` companion keeps an alarm asserted after an excursion or invalid reading. Acknowledgement requires both healthy sensor status and an in-range temperature.

The IndicatorDemo simulates temperature using a potentiometer and an LED; it is not a calibrated probe. Uno: A0/D8; classic ESP32: GPIO34/GPIO18. Add a calibrated sensor, reliable clock, retained storage and independent alarm hardware for any real monitoring.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The host tests cover invalid readings, alarm latching, rejected acknowledgement, safe acknowledgement and uint32 timestamp rollover. No hardware, power-loss, calibration or long-duration test has been performed. **Not approved for medication, vaccines, food safety or other regulated cold-chain use.**
