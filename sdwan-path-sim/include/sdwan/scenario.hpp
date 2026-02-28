#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <vector>
#include "sdwan/types.hpp"

namespace sdwan {

/*
 * LinkEvent describes a change applied at a specific time.
 *
 * Example:
 *   At 4000ms → MPLS loss becomes 3%
 *   At 8000ms → MPLS goes down
 *
 * Only specified fields are modified.
 */
struct LinkEvent {
  ms_t at_ms{0};
  std::string link;

  std::optional<double> latency_ms;
  std::optional<double> loss_pct;
  std::optional<double> jitter_ms;
  std::optional<bool> up;
};

/*
 * Scenario describes the full simulation plan.
 *
 * - duration_ms        : total simulation time
 * - sample_interval_ms : how often we record path selection
 * - events             : time-ordered link changes
 */
struct Scenario {
  ms_t duration_ms{0};
  ms_t sample_interval_ms{1000};
  std::vector<std::string> links;
  std::vector<LinkEvent> events;
};

} // namespace sdwan
