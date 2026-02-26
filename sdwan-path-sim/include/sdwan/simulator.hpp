#pragma once
#include <string>
#include <vector>
#include "sdwan/model.hpp"
#include "sdwan/policy.hpp"

namespace sdwan {

class Simulator {
 public:
  Simulator(Model model, Policy policy);
  std::string run_once(const std::vector<std::string>& links);

 private:
  Model model_;
  Policy policy_;
};

} // namespace sdwan
