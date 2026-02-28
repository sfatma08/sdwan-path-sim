#include <cassert>
#include <vector>
#include "sdwan/simulator.hpp"
#include "sdwan/scenario.hpp"

int main() {
  sdwan::Model model;
  model.set_link("mpls", {10.0, 0.0, 0.0, true});
  model.set_link("lte",  {50.0, 0.0, 0.0, true});

  sdwan::Policy policy;
  sdwan::Simulator sim(model, policy);

  sdwan::Scenario sc;
  sc.duration_ms = 5000;
  sc.sample_interval_ms = 1000;
  sc.events = {
    // At 2000ms, make mpls worse; should switch to lte.
    sdwan::LinkEvent{2000, "mpls", 200.0, 0.0, 0.0, true}
  };

  auto rep = sim.run_event_driven(sc, {"mpls", "lte"});

  // Timeline at t=0,1000,2000,3000,4000,5000
  assert(!rep.timeline.empty());
  // Before 2000ms, mpls should be chosen (lower latency)
  assert(rep.timeline[0].chosen == "mpls");
  assert(rep.timeline[1].chosen == "mpls");

  // At 2000ms and after, lte should be chosen
  bool switched = false;
  for (const auto& s : rep.timeline) {
    if (s.t_ms >= 2000 && s.chosen == "lte") switched = true;
  }
  assert(switched);
  return 0;
}
