#pragma once
#include "cache.hpp"
struct Hierarchy{Cache l1i{64,4,1,1},l1d{64,4,1,1},l2{512,8,10,100};unsigned access(U a,bool instruction){auto&l1=instruction?l1i:l1d;auto misses=l1.misses;l1.access(a);return l1.misses==misses?1:1+l2.access(a);}};
