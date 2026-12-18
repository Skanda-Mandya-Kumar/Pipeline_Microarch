#include "trace.hpp"
#include "workloads.hpp"
#include <iostream>
int main(int argc,char**argv){auto p=demo();if(argc>1&&std::string(argv[1])=="ooo"){OoO c;std::cout<<"cycle,tag,pc,destination,issued,done\n";for(unsigned n=0;n<100000&&!c.halted;n++){c.tick(p);snapshot(std::cout,c);}return !c.halted;}InOrder c;std::cout<<"cycle,id,ex,mem,wb\n";for(unsigned n=0;n<100000&&!c.halted;n++){c.tick(p);snapshot(std::cout,c);}return !c.halted;}
