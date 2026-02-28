#include "sdwan/simulator.hpp"
#include <algorithm>
#include <stdexcept>

namespace sdwan {

Simulator::Simulator(Model model, Policy policy)
  : model_(std::move(model)), policy_(std::move(policy)) {}

void Simulator::apply_event(const LinkEvent& e) {
  LinkState st = model_.get_link(e.link);

  if (e.latency_ms) st.latency_ms = *e.latency_ms;
  if (e.loss_pct)   st.loss_pct   = *e.loss_pct;
  if (e.jitter_ms)  st.jitter_ms  = *e.jitter_ms;
  if (e.up)         st.up         = *e.up;

  model_.set_link(e.link, st);
}

std::string Simulator::choose_with_stability(ms_t now_ms,
                                             const std::vector<std::string>& candidate_links) {
  if (!current_path_) {
    current_path_ = policy_.select_best(model_, candidate_links);
    last_switch_ms_ = now_ms;
    return *current_path_;
  }

  const std::string best = policy_.select_best(model_, candidate_links);
  if (best == *current_path_) return *current_path_;

  const ms_t since_switch = now_ms - last_switch_ms_;
  if (since_switch < policy_.cfg().holddown_ms) {
    return *current_path_;
  }

  const LinkState& cur_st  = model_.get_link(*current_path_);
  const LinkState& best_st = model_.get_link(best);

  const double cur_score  = policy_.score_link(cur_st);
  const double best_score = policy_.score_link(best_st);

  if (!cur_st.up) {
    current_path_ = best;
    last_switch_ms_ = now_ms;
    failovers_++;
    return *current_path_;
  }

  const double min_frac = policy_.cfg().min_improvement_frac;
  if (cur_score > 0.0 && best_score <= cur_score * (1.0 - min_frac)) {
    current_path_ = best;
    last_switch_ms_ = now_ms;
    failovers_++;
  }

  return *current_path_;
}

SimReport Simulator::run_event_driven(const Scenario& scenario,
                                      const std::vector<std::string>& candidate_links) {
  if (scenario.duration_ms == 0) throw std::runtime_error("scenario.duration_ms must be > 0");
  if (scenario.sample_interval_ms == 0) throw std::runtime_error("scenario.sample_interval_ms must be > 0");

  SimReport report;

  ms_t next_sample = 0;
  std::size_t idx = 0;

  std::optional<std::string> prev_choice;
  ms_t prev_sample_t = 0;

  while (true) {
    ms_t next_event_time = (idx < scenario.events.size())
        ? scenario.events[idx].at_ms
        : scenario.duration_ms + 1;

    ms_t next_time = std::min(next_sample, next_event_time);
    if (next_time > scenario.duration_ms) break;

    while (idx < scenario.events.size() && scenario.events[idx].at_ms == next_time) {
      apply_event(scenario.events[idx]);
      idx++;
    }

    if (next_time == next_sample) {
      std::string chosen = choose_with_stability(next_sample, candidate_links);

      // Add time from previous sample to this sample to the previous choice.
      if (prev_choice) {
        report.time_on_link_ms[*prev_choice] += (next_sample - prev_sample_t);
      }

      // Record switch time when the chosen path changes.
      if (prev_choice && *prev_choice != chosen) {
        report.switch_times_ms.push_back(next_sample);
      }

      report.timeline.push_back(SelectionSample{next_sample, chosen});
      prev_choice = chosen;
      prev_sample_t = next_sample;

      next_sample += scenario.sample_interval_ms;
    }
  }

  // Account for remaining time after the last sample until duration end.
  if (prev_choice && scenario.duration_ms > prev_sample_t) {
    report.time_on_link_ms[*prev_choice] += (scenario.duration_ms - prev_sample_t);
  }

  report.failovers = failovers_;
  return report;
}

} // namespace sdwan
