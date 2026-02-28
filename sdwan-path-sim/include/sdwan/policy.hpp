#pragma once
#include <string>
#include <vector>
#include "sdwan/model.hpp"

namespace sdwan {

/*
 * PolicyConfig defines how path scoring and stability behave.
 *
 * - w_latency / w_loss / w_jitter :
 *     Weights used to compute link score.
 *
 * - min_improvement_frac :
 *     Hysteresis threshold.
 *     Only switch if new link improves score by this fraction.
 *
 * - holddown_ms :
 *     Minimum time after a switch before another switch is allowed.
 */
struct PolicyConfig {
  double w_latency{1.0};
  double w_loss{10.0};
  double w_jitter{1.0};

  double min_improvement_frac{0.15};
  ms_t holddown_ms{5000};
};

/*
 * Policy implements scoring logic.
 *
 * NOTE:
 * This class does NOT maintain switching state.
 * It only evaluates link quality.
 * Stability logic is implemented in Simulator.
 */
class Policy {
 public:
  explicit Policy(PolicyConfig cfg = {}) : cfg_(cfg) {}

  /*
   * Compute score of a link.
   * Lower score = better link.
   * If link is down → returns infinity.
   */
  double score_link(const LinkState& s) const;

  /*
   * Select best link purely by score.
   * No hysteresis applied here.
   */
  std::string select_best(const Model& model,
                          const std::vector<std::string>& candidates) const;

  const PolicyConfig& cfg() const { return cfg_; }

 private:
  PolicyConfig cfg_;
};

} // namespace sdwan
