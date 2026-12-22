/* MIT. Modular Lane 4 Home theme contract for alvidaa/shell.cpp. */
#ifndef ALVIDAA_THEMES_THEME_HPP
#define ALVIDAA_THEMES_THEME_HPP
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace alvidaa {
namespace themes {

inline uint32_t withAlpha(uint32_t c, double a) {
  return (c & 0xffffffu) |
         (uint32_t(std::max(0.0, std::min(255.0, double(c >> 24) * a))) << 24);
}

inline std::string clipUtf8(const std::string& s, size_t maxChars) {
  size_t i = 0, n = 0;
  while (i < s.size() && n < maxChars) {
    unsigned c = static_cast<unsigned char>(s[i]);
    i += c < 128 ? 1 : c < 224 ? 2 : c < 240 ? 3 : 4;
    ++n;
  }
  return i < s.size() ? s.substr(0, i) + "…" : s;
}

struct Canvas {
  std::vector<unsigned char> bytes;
  unsigned count = 0;
  Canvas() {
    bytes.resize(16);
    std::memcpy(bytes.data(), "FMTV2", 5);
  }
  void word(uint32_t v) {
    for (int i = 0; i < 4; i++) bytes.push_back(static_cast<unsigned char>((v >> (8 * i)) & 255));
  }
  void add(unsigned op, int x, int y, int w, int h, uint32_t color, unsigned size,
           const std::string& text = "", uint32_t bottom = 0) {
    if (w <= 0 || h <= 0 || x >= 1920 || y >= 1080 || x + w <= 0 || y + h <= 0) return;
    if (op == 1 || op == 8) {
      w = std::min(1920, x + w) - std::max(0, x);
      h = std::min(1080, y + h) - std::max(0, y);
      x = std::max(0, x);
      y = std::max(0, y);
    } else if (x < 0 || y < 0 || x + w > 1920 || y + h > 1080) {
      return;
    }
    word(op);
    word(static_cast<uint32_t>(x));
    word(static_cast<uint32_t>(y));
    word(static_cast<uint32_t>(w));
    word(static_cast<uint32_t>(h));
    word(color);
    word(size);
    word(op == 8 ? 4u : static_cast<uint32_t>(text.size()));
    if (op == 8)
      word(bottom);
    else
      bytes.insert(bytes.end(), text.begin(), text.end());
    ++count;
  }
  void rect(int x, int y, int w, int h, uint32_t c, int r = 0) {
    add(1, x, y, w, h, c, static_cast<unsigned>(r));
  }
  void gradient(int x, int y, int w, int h, uint32_t a, uint32_t b, int r = 0) {
    add(8, x, y, w, h, a, static_cast<unsigned>(r), "", b);
  }
  void text(const std::string& s, int x, int y, int w, int size,
            uint32_t c = 0xfff8fafc, unsigned weight = 500, unsigned align = 0) {
    std::string line = s;
    std::replace(line.begin(), line.end(), '\n', ' ');
    add(align == 1 ? 6u : align == 2 ? 7u : 2u, x, y, w, (size * 135 + 99) / 100, c,
        static_cast<unsigned>(size) | (weight << 16), line);
  }
  void image(const std::string& key, int x, int y, int w, int h, uint32_t tint = 0) {
    if (!key.empty()) add(3, x, y, w, h, tint, 0, key);
  }
  void finish(unsigned revision) {
    for (int i = 0; i < 4; i++) {
      bytes[8 + i] = static_cast<unsigned char>((count >> (8 * i)) & 255);
      bytes[12 + i] = static_cast<unsigned char>((revision >> (8 * i)) & 255);
    }
  }
};

struct InputView {
  std::string id;
  std::string label;
  std::string portName;
  std::string portTag;
  std::string artKey;
  std::string iconKey;
  bool connected = false;
  bool signalKnown = false;
  bool isBoot = false;
};

struct ShortcutView {
  std::string label;
  std::string iconKey;
  std::string initial;
  uint32_t brandColor = 0xff94a3b8;
  bool isDoor = false;
  bool isPlaceholder = false;
  bool isFavorite = false;
  bool isApps = false;
  bool isTvSettings = false;
  bool isHomeSettings = false;
};

struct View {
  bool onDock = true;
  bool onShortcuts = false;
  bool payload = false;
  bool snapshot = false;
  bool nativeSettings = true;
  int pan = 0;
  bool panning = false;
  int dock = 0;
  int shortcut = 0;
  int appsCount = 0;
  std::string wallpaper;
  std::string timeText;
  std::string dateText;
  std::string heroVerb;
  std::string shortcutSub;
  std::string currentArt;
  std::string artBefore;
  double artBlend = 1.0;
  const std::vector<InputView>* inputs = nullptr;
  const std::vector<ShortcutView>* shortcuts = nullptr;
  void (*addHit)(void* ctx, int x, int y, int w, int h, int index) = nullptr;
  void (*focusBar)(void* ctx, int x, int y, int w, bool snapY, int& fx, int& fy, int& fw) = nullptr;
  void* ctx = nullptr;

  void hit(int x, int y, int w, int h, int index) const {
    if (addHit) addHit(ctx, x, y, w, h, index);
  }
  void drawFocusBar(Canvas& c, int x, int y, int w, int h, uint32_t color, int radius,
                    bool snapY = false) const {
    int fx = x, fy = y, fw = w;
    if (focusBar) focusBar(ctx, x, y, w, snapY, fx, fy, fw);
    c.rect(fx, fy, fw, h, color, radius);
  }
};

struct ThemeSpec {
  const char* id;
  const char* label;
  uint32_t accent;
  void (*drawBackground)(Canvas& c, const View& v);
  void (*drawHome)(Canvas& c, const View& v);
};

inline void drawWallpaperBackdrop(Canvas& c, const View& v,
                                  uint32_t scrimTop = 0x1a05070c,
                                  uint32_t scrimBottom = 0xb805070c) {
  c.gradient(0, 0, 1920, 1080, 0xff101827, 0xff07080c);
  if (v.wallpaper != "minimal") {
    c.image(v.wallpaper == "waves" ? "wallpaper_waves" : "wallpaper_fjord", 0, 0, 1920, 1080);
    c.gradient(0, 0, 1920, 1080, scrimTop, scrimBottom);
  }
}

inline void drawFavoriteGlow(Canvas& c, const View& v) {
  if (!v.onShortcuts || !v.payload || !v.shortcuts) return;
  if (v.shortcut >= 0 && static_cast<size_t>(v.shortcut) < v.shortcuts->size()) {
    const ShortcutView& sc = (*v.shortcuts)[static_cast<size_t>(v.shortcut)];
    if (sc.isFavorite) c.gradient(0, 0, 1920, 1080, withAlpha(sc.brandColor, 0.15), 0x00000000);
  }
}

}  // namespace themes
}  // namespace alvidaa
#endif
