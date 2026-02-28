#pragma once
#include <string>
#include <unordered_map>
#include "sdwan/types.hpp"

namespace sdwan {

/*
 * Model stores the current health state of all WAN links.
 *
 * Think of this as the "data plane telemetry snapshot".
 * The simulator modifies this over time via events.
 */
class Model {
 public:
  /*
   * Set or update the state of a link.
   */
  void set_link(std::string name, LinkState st);

  /*
   * Retrieve current state of a link.
   * Throws if link does not exist.
   */
  const LinkState& get_link(const std::string& name) const;

 private:
  // Map: link_name → current state
  std::unordered_map<std::string, LinkState> links_;
};

} // namespace sdwan
