#include <cassert>
#include "sdwan/policy.hpp"

int main() {
  sdwan::Model m;
  m.set_link("a", {10.0, 0.0, 0.0, true});
  m.set_link("b", {50.0, 0.0, 0.0, true});

  sdwan::Policy p;
  auto best = p.select_path(m, {"a","b"});
  assert(best == "a");
  return 0;
}
