#pragma once
#include "isa.hpp"
#include <array>
#include <optional>
struct Prefetch{struct Entry{U pc=0,line=0;std::int64_t delta=0;bool valid=false;};std::array<Entry,64> table{};std::optional<U> observe(U pc,U address){U line=address/64;auto&e=table[(pc>>2)&63];auto d=std::int64_t(line)-e.line;bool match=e.valid&&e.pc==pc&&d&&d==e.delta;e={pc,line,d,true};auto next=std::int64_t(line)+d;if(match&&next>=0&&next<=0x3ffffff&&U(next)/64==line/64)return U(next)*64;return {};}};
