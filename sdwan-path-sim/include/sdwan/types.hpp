#pragma once
#include <cstdint>

namespace sdwan {

/*
 * Basic time unit used throughout the simulator.
 * All time values are expressed in milliseconds.
 */
using ms_t = std::uint64_t;

/*
 * Represents instantaneous health state of a WAN link.
 *
 * These metrics are typically derived from active probes
 * (like BFD, synthetic traffic, etc.) in real SD-WAN systems.
 *
 * - latency_ms : round-trip delay
 * - loss_pct   : packet loss percentage
 * - jitter_ms  : latency variation
 * - up         : physical/logical link state
 */
struct LinkState {
  double latency_ms{0.0};
  double loss_pct{0.0};
  double jitter_ms{0.0};
  bool up{true};
};

} // namespace sdwan
