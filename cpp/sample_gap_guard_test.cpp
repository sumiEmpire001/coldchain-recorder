#include "sample_gap_guard.hpp"
#include <cassert>
int main() {
  coldchain::SampleGapGuard g(100);
  assert(g.observe(10)); assert(g.observe(110)); assert(!g.observe(211));
  assert(g.faulted()); assert(!g.observe(212)); g.reset(); assert(g.observe(7));
  coldchain::SampleGapGuard wrap(20); assert(wrap.observe(0xfffffff8UL));
  assert(wrap.observe(5)); // 13 ms across millis() rollover
  coldchain::SampleGapGuard invalid(0); assert(!invalid.observe(1));
}
