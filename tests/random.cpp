#include "inorder.hpp"
#include "ooo.hpp"
#include <random>
int main(){std::mt19937 rng(42);for(unsigned trial=0;trial<50;trial++){Program p;for(unsigned i=0;i<100;i++){unsigned a=rng()%16,b=rng()%16,d=rng()%15+1;switch(rng()%5){case 0:p.push_back({Op::ADDI,d,a,0,U(rng()%128)});break;case 1:p.push_back({Op::ADD,d,a,b});break;case 2:p.push_back({Op::MUL,d,a,b});break;case 3:p.push_back({Op::SW,0,0,b,U((rng()%16)*4)});break;case 4:p.push_back({Op::LW,d,0,0,U((rng()%16)*4)});break;}}p.push_back({Op::HALT});Reference r;r.run(p);InOrder i;i.run(p);OoO o;o.run(p);if(r.regs!=i.regs||r.regs!=o.rename.architectural()||r.memory.words!=i.memory.words||r.memory.words!=o.memory.words)return 1;}}
