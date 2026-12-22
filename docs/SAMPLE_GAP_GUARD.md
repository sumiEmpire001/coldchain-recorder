# Sample gap guard

A fixed-state C++11 watchdog for detecting missing, duplicate, out-of-order,
or excessively delayed cold-chain samples. It uses unsigned subtraction for
32-bit Arduino `millis()` rollover and latches a fault until explicit reset.

The maximum gap must be nonzero and less than 2^31 milliseconds. The caller
must invoke `observe()` for each accepted sample and route a false result to
an independent alarm path. This helper does not persist state across reset,
validate sensor calibration, provide a trusted clock, or replace a certified
temperature logger. Do not use it as the sole control for medicines, vaccines,
food safety, or regulated cold-chain monitoring.

Host test: `g++ -std=c++11 -Wall -Wextra -Werror -pedantic cpp/sample_gap_guard_test.cpp -o test && ./test`.
