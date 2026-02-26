#include "sdwan/model.hpp"
#include <stdexcept>

namespace sdwan {

void Model::set_link(std::string name, LinkState st) {
  links_[std::move(name)] = st;
}

const LinkState& Model::get_link(const std::string& name) const {
  auto it = links_.find(name);
  if (it == links_.end()) throw std::runtime_error("unknown link: " + name);
  return it->second;
}

} // namespace sdwan
