#include "sdwan/policy.hpp"
#include <limits>

namespace sdwan {

double Policy::score_link(const LinkState& s) const {
  if (!s.up) return std::numeric_limits<double>::infinity();
  return (cfg_.w_latency * s.latency_ms) +
         (cfg_.w_loss    * s.loss_pct) +
         (cfg_.w_jitter  * s.jitter_ms);
}

std::string Policy::select_best(const Model& model, const std::vector<std::string>& candidates) const {
  std::string best;
  double best_score = std::numeric_limits<double>::infinity();

  for (const auto& c : candidates) {
    const auto& st = model.get_link(c);
    double sc = score_link(st);
    if (sc < best_score) {
      best_score = sc;
      best = c;
    }
  }
  return best;
}

} // namespace sdwan
