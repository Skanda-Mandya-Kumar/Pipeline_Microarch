#pragma once
#include "isa.hpp"
#include <deque>
#include <optional>
struct RAS{std::deque<U> stack;unsigned capacity;explicit RAS(unsigned n=16):capacity(n){if(!n)throw std::invalid_argument("RAS size");}void push(U pc){if(stack.size()==capacity)stack.pop_front();stack.push_back(pc);}std::optional<U> pop(){if(stack.empty())return {};U v=stack.back();stack.pop_back();return v;}};
