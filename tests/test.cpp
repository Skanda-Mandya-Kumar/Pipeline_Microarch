#include "inorder.hpp"
#include "ooo.hpp"
#include "decode.hpp"
#include "workloads.hpp"
#include <iostream>
int main(){auto d=decode(0xfff00093);if(d.op!=Op::ADDI||d.rd!=1||d.imm!=U(-1))return 1;for(auto p:{demo(),independent(),Program{{Op::ADDI,1,0,0,1},{Op::BEQ,0,0,0,8},{Op::SW,0,0,1,64},{Op::HALT}}}){Reference r;r.run(p);InOrder i;i.run(p);for(unsigned w:{1,2,4,8}){OoO o(w);o.run(p);if(o.rename.architectural()!=r.regs||o.memory.words!=r.memory.words||o.stats.retired!=r.retired)return 2;}if(i.regs!=r.regs||i.memory.words!=r.memory.words||i.stats.retired!=r.retired)return 3;}return 0;}
