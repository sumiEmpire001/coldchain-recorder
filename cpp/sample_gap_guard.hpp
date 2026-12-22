#pragma once
#include <stdint.h>
namespace coldchain {
class SampleGapGuard {
 public:
  explicit SampleGapGuard(uint32_t max_gap_ms): max_gap_(max_gap_ms), seen_(false), fault_(false), last_(0) {}
  bool observe(uint32_t now_ms) {
    if (max_gap_ == 0 || max_gap_ >= 0x80000000UL) return trip();
    if (!seen_) { seen_=true; last_=now_ms; return true; }
    const uint32_t delta=now_ms-last_; // unsigned subtraction is rollover-safe
    if (delta == 0 || delta >= 0x80000000UL || delta > max_gap_) return trip();
    last_=now_ms; return !fault_;
  }
  bool faulted() const { return fault_; }
  void reset() { seen_=false; fault_=false; last_=0; }
 private:
  bool trip() { fault_=true; return false; }
  uint32_t max_gap_,last_; bool seen_,fault_;
};
}
