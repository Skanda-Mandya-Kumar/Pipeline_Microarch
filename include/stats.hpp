#pragma once
#include <cstdint>
struct Stats{std::uint64_t cycles=0,retired=0,stalls=0,forwarded=0,flushes=0,squashed=0,branches=0,mispredictions=0,issued=0,rob_full=0,rename_full=0;double ipc()const{return cycles?double(retired)/cycles:0;}};
