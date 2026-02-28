#pragma once
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <string>
#include "sdwan/scenario.hpp"
#include <nlohmann/json.hpp>

namespace sdwan {

inline Scenario load_scenario_json_file(const std::string& path) {
  std::ifstream f(path);
  if (!f) throw std::runtime_error("Failed to open scenario file: " + path);

  nlohmann::json j;
  f >> j;

  Scenario s;
  s.duration_ms = j.at("duration_ms").get<ms_t>();
  s.sample_interval_ms = j.value("sample_interval_ms", 1000ULL);

  if (j.contains("links")) {
    s.links = j.at("links").get<std::vector<std::string>>();
  }

  if (j.contains("events")) {
    for (const auto& e : j.at("events")) {
      LinkEvent ev;
      ev.at_ms = e.at("at_ms").get<ms_t>();
      ev.link  = e.at("link").get<std::string>();

      if (e.contains("latency_ms")) ev.latency_ms = e.at("latency_ms").get<double>();
      if (e.contains("loss_pct"))   ev.loss_pct   = e.at("loss_pct").get<double>();
      if (e.contains("jitter_ms"))  ev.jitter_ms  = e.at("jitter_ms").get<double>();
      if (e.contains("up"))         ev.up         = e.at("up").get<bool>();

      s.events.push_back(std::move(ev));
    }
  }

  std::sort(s.events.begin(), s.events.end(),
            [](const LinkEvent& a, const LinkEvent& b) { return a.at_ms < b.at_ms; });

  return s;
}

} // namespace sdwan
