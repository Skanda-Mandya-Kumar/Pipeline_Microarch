#pragma once
#include "isa.hpp"
#include <vector>
#include <list>
struct Cache{std::vector<std::list<U>> sets;unsigned ways,hit_latency,miss_latency;unsigned hits=0,misses=0;
Cache(unsigned s=64,unsigned w=4,unsigned h=1,unsigned m=40):sets(s),ways(w),hit_latency(h),miss_latency(m){if(!s||!w||!h||!m)throw std::invalid_argument("cache geometry");}
unsigned access(U address){U line=address/64;auto&s=sets[line%sets.size()];for(auto i=s.begin();i!=s.end();++i)if(*i==line){s.erase(i);s.push_back(line);hits++;return hit_latency;}misses++;if(s.size()==ways)s.pop_front();s.push_back(line);return miss_latency;}
};
