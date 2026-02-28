#include <cassert>
#include <vector>
#include "sdwan/simulator.hpp"

int main() {
  sdwan::Model m;
  m.set_link("mpls", {20.0, 0.0, 0.0, true});
  m.set_link("lte",  {10.0, 0.0, 0.0, true});

  sdwan::Policy p;
  sdwan::Simulator s(m, p);

  // Event-driven scenario: sample only at t=0.
  sdwan::Scenario sc;
  sc.duration_ms = 0; // duration must be > 0, so we do 0..0? not allowed in our code.
  // We'll set duration to 0? No, set to 1.
  sc.duration_ms = 1;
  sc.sample_interval_ms = 1000; // so only t=0 is sampled

  auto rep = s.run_event_driven(sc, {"mpls","lte"});
  assert(!rep.timeline.empty());
  assert(rep.timeline[0].t_ms == 0);
  assert(rep.timeline[0].chosen == "lte");
  return 0;
}
