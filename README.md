# coldchain-recorder

Temperature-excursion tracking with configurable acceptable range, duration-based alarms and recovery resets. In-memory prototype only: not certified for medical or food cold-chain monitoring.

## Requirements and tests

Python 3.10+; standard library only.

```bash
python -m unittest discover -s tests -v
```

The Python implementation is preserved. Its timestamp model remains strict and does not infer missing readings; the C++ device core adds an explicit sample-gap watchdog.

## Arduino / ESP32 C++ implementation

The C++11 recorder at `arduino/ColdChainRecorder/src/ColdChainRecorder.h` tracks excursions and now detects missing samples. The default maximum gap is 120 seconds. A gap returns an invalid, alarm-worthy report and breaks excursion continuity; the timestamp is resynchronised so a fresh subsequent reading can restore monitoring. Invalid temperatures and duplicate/out-of-order timestamps remain alarm-worthy. Configure the gap based on the actual sampling cadence and risk assessment.

The `IndicatorDemo` potentiometer simulates temperature and an LED indicates an advisory alarm; it does not use a calibrated probe. Uno pins A0/D8; classic ESP32 GPIO34/GPIO18. Add a calibrated sensor, persistent event log, reliable clock, independent alarm path and power-failure monitoring for real deployments. **Not approved for medication, vaccines, food safety or regulated cold-chain use.**

```sh
cmake -S . -B build && cmake --build build
ctest --test-dir build --output-on-failure
```

Host tests cover excursion timing, recovery, invalid readings and missing-sample detection. Physical sensors, calibration, storage, power interruption and real cold-chain operation remain unverified.
