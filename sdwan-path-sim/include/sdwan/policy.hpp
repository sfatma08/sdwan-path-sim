#pragma once
#include <string>
#include <vector>
#include "sdwan/model.hpp"

namespace sdwan {

class Policy {
 public:
  // Choose best link among candidates based on a simple score.
  std::string select_path(const Model& model, const std::vector<std::string>& candidates) const;
};

} // namespace sdwan
