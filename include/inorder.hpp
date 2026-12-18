#pragma once
#include "reference.hpp"
#include "hierarchy.hpp"
#include "stats.hpp"
#include "forwarding.hpp"
struct InOrder{struct Slot{Ins i;U pc;Result r{};unsigned wait=0;};std::optional<Slot> id,ex,mem,wb;std::array<U,32> regs{};Memory memory;Hierarchy hierarchy;Stats stats;U pc=0;unsigned fetch_wait=0;bool stop=false,halted=false;
void tick(const Program&p){stats.cycles++;if(wb){if(writes(wb->i))regs[wb->i.rd]=wb->r.value;stats.retired++;halted=wb->i.op==Op::HALT;wb.reset();if(halted)return;}
if(mem){if(mem->wait>1){mem->wait--;stats.stalls++;return;}if(load(mem->i))mem->r.value=memory.read(mem->r.address);if(store(mem->i))memory.write(mem->r.address,mem->r.data);wb=mem;mem.reset();}
if(ex){bool f=false;std::optional<Bypass>b;if(wb&&writes(wb->i))b=Bypass{wb->i.rd,wb->r.value,true};auto i=ex->i;U a=uses_a(i)?operand(i.a,regs[i.a],b,{},f):0;U v=uses_b(i)?operand(i.b,regs[i.b],b,{},f):0;stats.forwarded+=f;ex->r=execute(i,ex->pc,a,v);stats.issued++;if(branch(i)){stats.branches++;if(ex->r.next!=ex->pc+4){stats.flushes++;stats.mispredictions++;stats.squashed+=bool(id);id.reset();pc=ex->r.next;fetch_wait=0;stop=false;}}if(load(i)||store(i))ex->wait=hierarchy.access(ex->r.address,false);mem=ex;ex.reset();}
if(id){if(mem&&load_use(mem->i,id->i)){stats.stalls++;return;}ex=id;id.reset();}
if(!stop&&pc/4<p.size()){if(!fetch_wait)fetch_wait=hierarchy.access(pc,true);if(--fetch_wait==0){auto i=fetch(p,pc);id=Slot{i,pc};pc+=4;stop=i.op==Op::HALT;}}}
void run(const Program&p,unsigned limit=1000000){while(!halted&&limit--)tick(p);if(!halted)throw std::runtime_error("cycle limit");}};
