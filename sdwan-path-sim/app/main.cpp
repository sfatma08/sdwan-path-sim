#include <iostream>
#include "sdwan/simulator.hpp"

int main() {
  sdwan::Model model;
  model.set_link("mpls", {20.0, 0.1, 1.0, true});
  model.set_link("broadband", {35.0, 0.0, 2.0, true});
  model.set_link("lte", {60.0, 0.0, 5.0, true});

  sdwan::Policy policy;
  sdwan::Simulator sim(model, policy);

  std::string chosen = sim.run_once({"mpls", "broadband", "lte"});
  std::cout << "Chosen path: " << chosen << "\n";
  return 0;
}
