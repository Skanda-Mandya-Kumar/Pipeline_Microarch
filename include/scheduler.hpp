#pragma once
#include "rob.hpp"
#include "rename.hpp"
inline bool operands_ready(const Entry&e,const Rename&r){return (!uses_a(e.i)||r.ready[e.src_a])&&(!uses_b(e.i)||r.ready[e.src_b]);}
inline unsigned execution_latency(Ins i){return i.op==Op::MUL?3:1;}
