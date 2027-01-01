#pragma once

namespace types {
enum class VarType {
  kInt,
  kFloat
};
} // namespace types

namespace symtab {
struct VarData {
  std::string_view name;
  types::VarType type;

  bool operator==(const VarData& other) const = default;
};
} // namespace symtab