/* MIT. Central registry of Lane 4 Home themes.
 *
 * Adding a new theme:
 *   1. Add backends/directfb-launcher/alvidaa/themes/<id>.hpp returning a ThemeSpec.
 *   2. Include it below and append <ns>::spec() to registry().
 * Preferences validation, cycling in Home settings, and Shell::status() pick it up automatically.
 */
#ifndef ALVIDAA_THEMES_REGISTRY_HPP
#define ALVIDAA_THEMES_REGISTRY_HPP
#include "alvidaa.hpp"
#include "deskbox.hpp"
#include "fmtv.hpp"
#include "minimal.hpp"
#include "tvos.hpp"
#include <cstddef>
#include <string>
#include <vector>

namespace alvidaa {
namespace themes {

inline const std::vector<ThemeSpec>& registry() {
  static const std::vector<ThemeSpec> kThemes = {
      classic::spec(),
      tvos::spec(),
      deskbox::spec(),
      fmtv::spec(),
      minimal::spec(),
  };
  return kThemes;
}

inline bool isValidId(const std::string& id) {
  if (id.empty()) return true;
  for (const ThemeSpec& t : registry())
    if (id == t.id) return true;
  return false;
}

inline const ThemeSpec& find(const std::string& id) {
  const auto& list = registry();
  for (const ThemeSpec& t : list)
    if (id == t.id) return t;
  return list[0];
}

inline std::string nextId(const std::string& current, int direction) {
  const auto& list = registry();
  size_t at = 0;
  for (size_t i = 0; i < list.size(); ++i) {
    if (current == list[i].id) {
      at = i;
      break;
    }
  }
  const size_t n = list.size();
  const size_t next = (at + (direction < 0 ? n - 1 : 1)) % n;
  return list[next].id;
}

}  // namespace themes
}  // namespace alvidaa
#endif
