#pragma once
#include "rob.hpp"
#include <optional>
struct LoadDependency{bool blocked=false;std::optional<U> forwarded;};
inline LoadDependency load_dependency(const ROB&rob,const Entry&load_entry,U address){LoadDependency d;for(const auto&e:rob.entries){if(e.tag==load_entry.tag)break;if(store(e.i)){if(!e.done){d.blocked=true;return d;}if(e.result.address==address)d.forwarded=e.result.data;}}return d;}
