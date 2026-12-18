#pragma once
#include "isa.hpp"
#include <map>
#include <optional>
struct MSHR{unsigned capacity;std::map<U,std::uint64_t> pending;explicit MSHR(unsigned n=16):capacity(n){if(!n)throw std::invalid_argument("MSHR");}void advance(std::uint64_t now){for(auto i=pending.begin();i!=pending.end();)if(i->second<=now)i=pending.erase(i);else ++i;}std::optional<std::uint64_t> request(U address,std::uint64_t now,unsigned latency){advance(now);U line=address/64;auto i=pending.find(line);if(i!=pending.end())return i->second;if(pending.size()==capacity)return {};return pending[line]=now+latency;}};
