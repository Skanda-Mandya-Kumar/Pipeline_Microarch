#pragma once
#include "isa.hpp"
#include <deque>
struct Entry{Ins i;U pc,predicted;unsigned index,src_a,src_b,dst,old;std::uint64_t tag,finish=0;Result result{};bool issued=false,done=false,fault=false;};
struct ROB{std::deque<Entry> entries;unsigned capacity;explicit ROB(unsigned n=128):capacity(n){if(!n)throw std::invalid_argument("ROB");}bool full()const{return entries.size()>=capacity;}};
