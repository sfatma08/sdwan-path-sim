#include <cassert>
#include "sdwan/simulator.hpp"

int main() {
  sdwan::Model m;
  m.set_link("mpls", {20.0, 0.0, 0.0, true});
  m.set_link("lte", {10.0, 0.0, 0.0, true});

  sdwan::Policy p;
  sdwan::Simulator s(m, p);
  auto best = s.run_once({"mpls","lte"});
  assert(best == "lte");
  return 0;
}
