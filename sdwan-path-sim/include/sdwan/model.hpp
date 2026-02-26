#pragma once
#include <string>
#include <unordered_map>
#include "sdwan/types.hpp"

namespace sdwan {

class Model {
 public:
  void set_link(std::string name, LinkState st);
  const LinkState& get_link(const std::string& name) const;

 private:
  std::unordered_map<std::string, LinkState> links_;
};

} // namespace sdwan
