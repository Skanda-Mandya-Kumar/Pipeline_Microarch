#pragma once
#include "memory.hpp"
#include <array>
struct Reference{std::array<U,32> regs{};Memory memory;U pc=0;unsigned retired=0;bool halted=false;
void step(const Program&p){if(halted)return;auto i=fetch(p,pc);auto r=execute(i,pc,regs[i.a],regs[i.b]);if(load(i))r.value=memory.read(r.address);if(store(i))memory.write(r.address,r.data);if(writes(i))regs[i.rd]=r.value;pc=r.next;retired++;halted=i.op==Op::HALT;}
void run(const Program&p,unsigned limit=100000){while(!halted&&limit--)step(p);if(!halted)throw std::runtime_error("instruction limit");}};
