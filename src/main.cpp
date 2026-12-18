#include "inorder.hpp"
#include "ooo.hpp"
#include "workloads.hpp"
#include <iostream>
int main(){auto p=demo();Reference r;r.run(p);InOrder i;i.run(p);OoO o;o.run(p);if(r.regs!=i.regs||r.regs!=o.rename.architectural()||r.memory.words!=i.memory.words||r.memory.words!=o.memory.words)return 1;std::cout<<"mode,cycles,retired,ipc,stalls,flushes\n";for(auto pair:{std::pair<const char*,Stats>{"inorder",i.stats},{"ooo",o.stats}}){auto s=pair.second;std::cout<<pair.first<<","<<s.cycles<<","<<s.retired<<","<<s.ipc()<<","<<s.stalls<<","<<s.flushes<<"\n";}}
