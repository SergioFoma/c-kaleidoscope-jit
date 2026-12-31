module;

#include <unordered_map>
#include <vector>
#include <string>
#include <string_view>
#include <functional>
#include <cstddef>
#include <cstdint>
#include <cassert>

#include "types.hpp"

export module symtab;

import exceptions;

namespace symtab {

struct VarData {
  std::string_view name;
  types::VarType type;

  bool operator==(const VarData& other) const = default;
};

struct Hash {
  using is_transparent = void;

  size_t operator()(std::string_view str) const {
    std::hash<std::string_view> hash;

    return hash(str);
  }
};

class Scope {
 public:
  Scope() = default;
   
  VarData* Find(std::string_view var_name) {
    auto map_it = map_.find(var_name);
    if (map_it == map_.end()) {
      return nullptr;
    }

    return &map_it->second;
  }

  void Set(const VarData& var_data) {
    std::string var_name{var_data.name};

    map_.try_emplace(var_name, var_name, var_data.type);
  }

 private:
   std::unordered_map<std::string, VarData, Hash, std::equal_to<>> map_;
};

class Environment {
 public:
  Environment(): frames_(1) {} // create a global scope

  VarData* FullFind(std::string_view var_name) {
    assert(!frames_.empty() && "Unattainable scope");


    for (int8_t ind = frames_.size() - 1; ind >= 0; --ind) {
      VarData* var_data_ptr = frames_[ind].Find(var_name);
      if (var_data_ptr) {
        return var_data_ptr;
      }
    }

    return nullptr;
  }

  VarData* LocalFind(std::string_view var_name) {
    assert(!frames_.empty() && "Unattainable scope");

    return frames_.back().Find(var_name);
  }

  void Set(const VarData& var_data) {
    assert(!frames_.empty() && "Unattainable scope");
    
    frames_.back().Set(var_data);
  }

  void CreateScope() {
    frames_.emplace_back();
  }

  void LeaveScope() {
    assert(frames_.size() > 1 && "Can not leave from global scope");
    
    frames_.pop_back();
  }
  
 private:
  std::vector<Scope> frames_; 
};
} // namespace symtab
