#include "sdwan/policy.hpp"
#include <limits>

namespace sdwan {

static double score(const LinkState& s) {
  if (!s.up) return std::numeric_limits<double>::infinity();
  // Simple score: lower is better
  return s.latency_ms + (10.0 * s.loss_pct) + s.jitter_ms;
}

std::string Policy::select_path(const Model& model, const std::vector<std::string>& candidates) const {
  std::string best;
  double best_score = std::numeric_limits<double>::infinity();

  for (const auto& c : candidates) {
    const auto& st = model.get_link(c);
    double sc = score(st);
    if (sc < best_score) {
      best_score = sc;
      best = c;
    }
  }
  return best;
}

} // namespace sdwan
