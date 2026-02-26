#include "sdwan/simulator.hpp"

namespace sdwan {

Simulator::Simulator(Model model, Policy policy)
  : model_(std::move(model)), policy_(std::move(policy)) {}

std::string Simulator::run_once(const std::vector<std::string>& links) {
  return policy_.select_path(model_, links);
}

} // namespace sdwan
