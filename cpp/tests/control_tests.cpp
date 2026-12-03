#include <cassert>
#include <limits>
#include "ColdChainRecorder.h"
int main(){
 using namespace coldchain;
 Recorder r(Settings(2,8,30,10));
 Report first=r.record(0,10);
 assert(first.valid&&first.out_of_range&&!first.alarm);
 Report alarm=r.record(30,10);
 assert(!alarm.valid&&alarm.alarm); // gap exceeds configured 10 seconds
 Report recovered=r.record(31,10);
 assert(recovered.valid&&recovered.out_of_range&&!recovered.alarm);
 assert(r.record(61,10).alarm);
 Report in_range=r.record(62,5);
 assert(in_range.valid&&!in_range.alarm&&!in_range.out_of_range);
 Report invalid=r.record(62,5);
 assert(!invalid.valid&&invalid.alarm);
 assert(!r.record(63,std::numeric_limits<double>::quiet_NaN()).valid);
 assert(r.record(64,10).valid);
 Recorder immediate(Settings(2,8,0,120));
 assert(immediate.record(1,9).alarm);
 Recorder bad(Settings(10,2));
 assert(!bad.record(1,5).valid);
 Recorder gap(Settings(2,8,30,5));
 assert(gap.record(100,9).valid);
 Report missed=gap.record(106,5);
 assert(!missed.valid&&missed.alarm&&missed.out_of_range);
 assert(gap.record(107,5).valid);
}
