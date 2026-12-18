#include "btb.hpp"
#include "ras.hpp"
#include "local_predictor.hpp"
#include "fu.hpp"
#include "hierarchy.hpp"
#include "mshr.hpp"
#include "prefetch.hpp"
int main(){BTB b(2);b.train(0,16);if(b.lookup(0)!=16)return 1;b.train(8,32);if(b.lookup(0))return 2;RAS r(2);r.push(4);r.push(8);r.push(12);if(r.pop()!=12||r.pop()!=8||r.pop())return 3;Units u;if(!u.acquire({Op::MUL},1)||u.acquire({Op::MUL},2)||!u.acquire({Op::MUL},4))return 4;Hierarchy h;if(h.access(0,true)!=101||h.access(0,true)!=1||h.access(0,false)!=11)return 5;MSHR m(1);if(m.request(0,0,10)!=10||m.request(4,2,10)!=10||m.request(64,2,10))return 6;Prefetch p;p.observe(4,0);p.observe(4,64);if(p.observe(4,128)!=192)return 7;}
