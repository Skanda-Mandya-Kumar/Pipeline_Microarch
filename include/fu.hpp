#pragma once
#include "isa.hpp"
#include <array>
#include <vector>
#include <algorithm>
struct Units{enum Kind{ALU,MUL,BRANCH,MEM};std::array<std::vector<std::uint64_t>,4> available;Units(unsigned alu=4,unsigned mul=1,unsigned br=1,unsigned mem=2):available{std::vector<std::uint64_t>(alu),std::vector<std::uint64_t>(mul),std::vector<std::uint64_t>(br),std::vector<std::uint64_t>(mem)}{if(!alu||!mul||!br||!mem)throw std::invalid_argument("units");}static Kind kind(Ins i){return i.op==Op::MUL?MUL:branch(i)?BRANCH:load(i)||store(i)?MEM:ALU;}bool acquire(Ins i,std::uint64_t cycle){auto&v=available[kind(i)];auto it=std::min_element(v.begin(),v.end());if(*it>cycle)return false;*it=cycle+(kind(i)==MUL?3:1);return true;}};
