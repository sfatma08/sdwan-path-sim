#include <iostream>
#include <string>
#include <vector>

#include "sdwan/simulator.hpp"
#include "sdwan/scenario_json.hpp"
#include "sdwan/report_json.hpp"

static void usage(const char* argv0) {
  std::cerr << "Usage:\n"
            << "  " << argv0 << " --scenario configs/sample_scenario.json [--out report.json]\n";
}

int main(int argc, char** argv) {
  std::string scenario_path;
  std::string out_path;

  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    if (a == "--scenario" && i + 1 < argc) {
      scenario_path = argv[++i];
    } else if (a == "--out" && i + 1 < argc) {
      out_path = argv[++i];
    } else if (a == "-h" || a == "--help") {
      usage(argv[0]);
      return 0;
    } else {
      std::cerr << "Unknown arg: " << a << "\n";
      usage(argv[0]);
      return 2;
    }
  }

  if (scenario_path.empty()) {
    usage(argv[0]);
    return 2;
  }

  // Baseline link states; scenario events modify these over time.
  sdwan::Model model;
  model.set_link("mpls",      {20.0, 0.1, 1.0, true});
  model.set_link("broadband", {35.0, 0.0, 2.0, true});
  model.set_link("lte",       {60.0, 0.0, 5.0, true});

  sdwan::Policy policy;
  sdwan::Simulator sim(model, policy);

  sdwan::Scenario scenario = sdwan::load_scenario_json_file(scenario_path);
  std::vector<std::string> candidates = {"mpls", "broadband", "lte"};

  auto report = sim.run_event_driven(scenario, candidates);

  for (const auto& s : report.timeline) {
    std::cout << "t=" << s.t_ms << "ms chosen=" << s.chosen << "\n";
  }
  std::cout << "failovers=" << report.failovers << "\n";

  if (!out_path.empty()) {
    sdwan::write_report_json(out_path, report);
    std::cout << "Wrote report: " << out_path << "\n";
  }

  return 0;
}
