#pragma once
#include "inorder.hpp"
#include "ooo.hpp"
#include <ostream>
inline void snapshot(std::ostream&out,const InOrder&c){out<<c.stats.cycles;for(auto s:{c.id,c.ex,c.mem,c.wb}){out<<",";if(s)out<<s->pc;}out<<"\n";}
inline void snapshot(std::ostream&out,const OoO&c){for(auto&e:c.rob.entries)out<<c.stats.cycles<<","<<e.tag<<","<<e.pc<<","<<e.dst<<","<<e.issued<<","<<e.done<<"\n";}
