#pragma once
#include "reference.hpp"
#include "cache.hpp"
#include "stats.hpp"
#include "branch.hpp"
#include "scheduler.hpp"
#include "lsq.hpp"
#include "fu.hpp"
#include "btb.hpp"
#include "hierarchy.hpp"
struct OoO{Rename rename;ROB rob;Predictor predictor;Memory memory;Hierarchy hierarchy;Units units;BTB btb;Stats stats;U pc=0;unsigned width;std::uint64_t serial=0;bool stop=false,halted=false;explicit OoO(unsigned w=4,unsigned n=128,unsigned p=128):rename(p),rob(n),width(w){if(!w)throw std::invalid_argument("width");}
void recover(std::uint64_t tag,U target){while(!rob.entries.empty()&&rob.entries.back().tag>tag){auto e=rob.entries.back();if(writes(e.i))rename.undo(e.i.rd,e.old,e.dst);rob.entries.pop_back();stats.squashed++;}pc=target;stop=false;stats.flushes++;}
void tick(const Program&p){stats.cycles++;for(unsigned n=0;n<width&&!rob.entries.empty()&&rob.entries.front().done;n++){auto e=rob.entries.front();if(e.fault)throw std::runtime_error("precise memory fault");if(branch(e.i)){btb.train(e.pc,e.result.next);stats.branches++;if(e.i.op!=Op::JAL&&e.i.op!=Op::JALR)predictor.train(e.index,e.result.next!=e.pc+4);}if(store(e.i))memory.write(e.result.address,e.result.data);if(writes(e.i))rename.commit(e.i.rd,e.dst);rob.entries.pop_front();stats.retired++;if(e.i.op==Op::HALT){halted=true;return;}}
for(auto&e:rob.entries){if(!e.issued||e.done||e.finish>stats.cycles)continue;e.done=true;if(writes(e.i)&&!e.fault)rename.complete(e.dst,e.result.value);if(branch(e.i)&&e.result.next!=e.predicted){auto tag=e.tag;auto target=e.result.next;stats.mispredictions++;recover(tag,target);break;}}
unsigned issued=0;for(auto&e:rob.entries){if(issued==width)break;if(e.issued||!operands_ready(e,rename))continue;auto r=execute(e.i,e.pc,rename.values[e.src_a],rename.values[e.src_b]);if(load(e.i)&&load_dependency(rob,e,r.address).blocked)continue;if(!units.acquire(e.i,stats.cycles))continue;unsigned latency=execution_latency(e.i);if(load(e.i)){auto d=load_dependency(rob,e,r.address);if(d.blocked)continue;if(r.address&3)e.fault=true;else if(d.forwarded){r.value=*d.forwarded;stats.forwarded++;}else{r.value=memory.read(r.address);latency=hierarchy.access(r.address,false);}}if(store(e.i)){if(r.address&3)e.fault=true;else latency=hierarchy.access(r.address,false);}e.result=r;e.issued=true;e.finish=stats.cycles+latency;issued++;stats.issued++;}
for(unsigned n=0;n<width&&!stop;n++){if(rob.full()){stats.rob_full++;break;}if(pc/4>=p.size())break;auto i=fetch(p,pc);if(writes(i)&&rename.free.empty()){stats.rename_full++;break;}auto a=rename.rat[i.a],b=rename.rat[i.b],old=rename.rat[i.rd];unsigned dst=writes(i)?rename.allocate(i.rd):0;auto idx=predictor.index(pc);U next=predictor.predict(i,pc,idx);if(i.op==Op::JALR)next=btb.lookup(pc).value_or(pc+4);rob.entries.push_back({i,pc,next,idx,a,b,dst,old,serial++});pc=next;stop=i.op==Op::HALT;}
}
void run(const Program&p,unsigned limit=1000000){while(!halted&&limit--)tick(p);if(!halted)throw std::runtime_error("cycle limit");}
};
