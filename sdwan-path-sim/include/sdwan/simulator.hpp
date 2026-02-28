#pragma once
#include <string>
#include <vector>
#include <optional>
#include <unordered_map>

#include "sdwan/model.hpp"
#include "sdwan/policy.hpp"
#include "sdwan/scenario.hpp"

namespace sdwan {

struct SelectionSample {
  ms_t t_ms{0};
  std::string chosen;
};

struct SimReport {
  std::vector<SelectionSample> timeline;
  int failovers{0};

  // Total time spent on each link (computed from sampling intervals).
  std::unordered_map<std::string, ms_t> time_on_link_ms;

  // Times when selected path changed.
  std::vector<ms_t> switch_times_ms;
};

class Simulator {
 public:
  Simulator(Model model, Policy policy);

  SimReport run_event_driven(const Scenario& scenario,
                             const std::vector<std::string>& candidate_links);

 private:
  void apply_event(const LinkEvent& e);
  std::string choose_with_stability(ms_t now_ms,
                                    const std::vector<std::string>& candidate_links);

  Model model_;
  Policy policy_;

  std::optional<std::string> current_path_;
  ms_t last_switch_ms_{0};
  int failovers_{0};
};

} // namespace sdwan
