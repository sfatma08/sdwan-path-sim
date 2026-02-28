#pragma once
#include <fstream>
#include <string>
#include "sdwan/simulator.hpp"
#include <nlohmann/json.hpp>

namespace sdwan {

// Writes a simulation report to a JSON file.
inline void write_report_json(const std::string& path, const SimReport& r) {
  nlohmann::json j;

  j["failovers"] = r.failovers;

  nlohmann::json tl = nlohmann::json::array();
  for (const auto& s : r.timeline) {
    tl.push_back({{"t_ms", s.t_ms}, {"chosen", s.chosen}});
  }
  j["timeline"] = std::move(tl);

  nlohmann::json tmap;
  for (const auto& [k, v] : r.time_on_link_ms) {
    tmap[k] = v;
  }
  j["time_on_link_ms"] = std::move(tmap);

  j["switch_times_ms"] = r.switch_times_ms;

  std::ofstream out(path);
  if (!out) throw std::runtime_error("Failed to open output file: " + path);
  out << j.dump(2) << "\n";
}

} // namespace sdwan
