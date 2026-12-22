/* MIT. Alvidaa Classic theme (default Lane 4 layout). */
#ifndef ALVIDAA_THEMES_ALVIDAA_HPP
#define ALVIDAA_THEMES_ALVIDAA_HPP
#include "theme.hpp"

namespace alvidaa {
namespace themes {
namespace classic {

inline void tile(Canvas& c, int x, int y, int w, int h, bool focus) {
  c.gradient(x, y, w, h, focus ? 0xff232a36 : 0xff161b24, focus ? 0xff141822 : 0xff0d1017, 28);
  if (focus) {
    c.rect(x + 28, y, w - 56, 2, 0x70ffffff);
    c.rect(x + 28, y + h - 2, w - 56, 2, 0x40ffffff);
  }
}

inline void drawBackground(Canvas& c, const View& v) {
  drawWallpaperBackdrop(c, v);
  if (v.onDock && !v.currentArt.empty()) {
    if (!v.artBefore.empty() && v.artBlend < 1.0)
      c.image(v.artBefore, 960, 210, 660, 440, withAlpha(0x2294a3b8, 1.0 - v.artBlend));
    c.image(v.currentArt, 960, 210, 660, 440, withAlpha(0x2294a3b8, v.artBlend));
  } else {
    drawFavoriteGlow(c, v);
  }
}

inline void drawHome(Canvas& c, const View& v) {
  const auto& inputs = *v.inputs;
  const auto& shortcuts = *v.shortcuts;
  c.text(v.timeText, 112, 56 - v.pan, 700, 116, 0xfff8fafc, 300);
  c.text(v.dateText, 114, 196 - v.pan, 1000, 22, 0xff8e9ab0, 600);
  if (!inputs.empty() && v.onDock) {
    const InputView& focus = inputs[static_cast<size_t>(v.dock)];
    c.text(clipUtf8(focus.label, 30), 112, 660 - v.pan, 1696, 84,
           focus.connected ? 0xfff8fafc : 0xff64748b, 700);
    const std::string statusLabel = v.snapshot      ? "saved input status"
                                    : focus.connected ? "connected"
                                    : focus.signalKnown ? "no signal"
                                                        : "signal unknown";
    std::string cue = statusLabel;
    if (!focus.portTag.empty()) cue += "  ·  " + focus.portTag;
    cue += "  ·  " + v.heroVerb;
    int cueX = 114;
    if (focus.isBoot) {
      c.rect(114, 754 - v.pan, 72, 30, 0x2838bdf8, 15);
      c.text("BOOT", 114, 759 - v.pan, 72, 16, 0xff7dd3fc, 600, 1);
      cueX = 200;
    }
    c.rect(cueX, 764 - v.pan, 10, 10, focus.connected && !v.snapshot ? 0xff10b981 : 0xff64748b, 5);
    c.text(cue, cueX + 20, 752 - v.pan, 1808 - (cueX + 20), 26,
           focus.connected && !v.snapshot ? 0xff34d399 : 0xff94a3b8);
  }
  c.text("INPUTS & SOURCES", 112, 812 - v.pan, 1500, 22, 0xff64748b, 600);
  int start = (v.dock / 6) * 6;
  int end = std::min(static_cast<int>(inputs.size()), start + 6);
  if (!v.payload) {
    for (int i = 0; i < 6; i++) {
      int x = 112 + i * 284;
      tile(c, x, 848 - v.pan, 264, 180, false);
      c.image("hw_hdmi", x + 70, 888 - v.pan, 124, 84, 0);
    }
  } else if (inputs.empty()) {
    c.text("no inputs reported", 112, 888 - v.pan, 1500, 28, 0xff475569);
  }
  int dockFocusX = -1, dockFocusY = 0;
  for (int i = start; i < end; i++) {
    const InputView& in = inputs[static_cast<size_t>(i)];
    int x = 112 + (i - start) * 284, y = 848 - v.pan;
    bool focus = v.onDock && i == v.dock;
    tile(c, x, y, 264, 180, focus);
    if (focus) {
      dockFocusX = x;
      dockFocusY = y;
    }
    if (in.connected && !v.snapshot) {
      c.rect(x + 16, y + 16, 96, 34, 0x2910b981, 17);
      c.rect(x + 30, y + 30, 6, 6, 0xff10b981, 3);
      c.text("LIVE", x + 44, y + 22, 64, 18, 0xff34d399, 600);
      if (in.isBoot) {
        c.rect(x + 118, y + 18, 68, 30, 0x2838bdf8, 15);
        c.text("BOOT", x + 118, y + 23, 68, 16, 0xff7dd3fc, 600, 1);
      }
    } else if (in.isBoot) {
      c.rect(x + 16, y + 16, 104, 34, 0x2838bdf8, 17);
      c.rect(x + 30, y + 30, 6, 6, 0xff38bdf8, 3);
      c.text("BOOT", x + 44, y + 22, 72, 18, 0xff7dd3fc, 600);
    } else {
      c.rect(x + 16, y + 16, 124, 34, 0x0affffff, 17);
      c.rect(x + 30, y + 30, 6, 6, 0xff64748b, 3);
      c.text(v.snapshot ? "SAVED" : in.signalKnown ? "STANDBY" : "UNKNOWN",
             x + 44, y + 22, 100, 18, 0xff64748b, 600);
    }
    if (i < 9) {
      c.rect(x + 216, y + 16, 32, 32, focus ? 0x29ffffff : 0x0dffffff, 8);
      c.text(std::to_string(i + 1), x + 216, y + 20, 32, 18, 0xff94a3b8, 600, 1);
    }
    if (in.iconKey.empty())
      c.image(in.artKey, x + 70, y + 40, 124, 84, 0);
    else
      c.image(in.iconKey, x + 104, y + 40, 56, 56, 0);
    c.text(clipUtf8(in.label, 20), x + 8, y + 126, 248, 26, focus ? 0xffffffff : 0xff94a3b8, 500, 1);
    if (v.onDock) v.hit(x, y, 264, 180, i);
  }
  if (dockFocusX >= 0) v.drawFocusBar(c, dockFocusX + 28, dockFocusY + 177, 208, 3, 0xfff8fafc, 1, v.panning);
  if (start) c.text("‹", 80, 905 - v.pan, 24, 32, 0xff94a3b8, 500, 1);
  if (end < static_cast<int>(inputs.size())) c.text("›", 1820, 905 - v.pan, 24, 32, 0xff94a3b8, 500, 1);

  int y = 1080 + 168 - v.pan;
  c.text("APPS", 112, y, 600, 22, 0xff64748b, 600);
  int count = static_cast<int>(shortcuts.size());
  int scStart = (v.shortcut / 6) * 6;
  int scEnd = std::min(count, scStart + 6);
  std::string scMeta = count > 6
      ? (std::to_string(scStart + 1) + "–" + std::to_string(scEnd) + " of " +
         std::to_string(count) + "  ·  OK to open  ·  Back to return")
      : "OK to open  ·  Back to return";
  c.text(scMeta, 908, y, 900, 18, 0xff64748b, 500, 2);
  int scFocusX = -1, scFocusY = 0;
  for (int i = scStart; i < scEnd; i++) {
    const ShortcutView& sc = shortcuts[static_cast<size_t>(i)];
    int x = 112 + (i - scStart) * 284, ty = y + 64;
    bool focused = v.onShortcuts && i == v.shortcut;
    tile(c, x, ty, 264, 180, focused);
    if (focused) {
      scFocusX = x;
      scFocusY = ty;
    }
    if (sc.isPlaceholder) {
      c.rect(x + (264 - 64) / 2, ty + 34, 64, 64, 0x18ffffff, 16);
      if (v.onShortcuts) v.hit(x, ty, 264, 180, i);
      continue;
    }
    if (sc.isDoor)
      c.image(sc.iconKey, x + (264 - 124) / 2, ty + 32, 124, 84, 0);
    else if (!sc.iconKey.empty())
      c.image(sc.iconKey, x + (264 - 64) / 2, ty + 34, 64, 64, 0);
    else {
      c.rect(x + (264 - 64) / 2, ty + 34, 64, 64, sc.brandColor, 16);
      c.text(sc.initial, x + (264 - 64) / 2, ty + 45, 64, 38, 0xffffffff, 600, 1);
    }
    c.text(clipUtf8(sc.label, 20), x + 8, ty + 126, 248, 24, 0xfff8fafc, 500, 1);
    if (v.onShortcuts) v.hit(x, ty, 264, 180, i);
  }
  if (scFocusX >= 0) v.drawFocusBar(c, scFocusX + 28, scFocusY + 177, 208, 3, 0xfff8fafc, 1, v.panning);
  if (scStart) c.text("‹", 80, y + 121, 24, 32, 0xff94a3b8, 500, 1);
  if (scEnd < count) c.text("›", 1820, y + 121, 24, 32, 0xff94a3b8, 500, 1);
  if (v.onShortcuts && v.shortcut >= 0 && v.shortcut < count) {
    const ShortcutView& sc = shortcuts[static_cast<size_t>(v.shortcut)];
    std::string scTitle = sc.isApps ? "All Apps" : clipUtf8(sc.label, 30);
    uint32_t scDot = sc.isPlaceholder ? 0xff64748b
                     : sc.isFavorite  ? 0xfffbbf24
                     : sc.isHomeSettings ? 0xff38bdf8
                                         : 0xff94a3b8;
    c.text(scTitle, 112, y + 284, 1696, 56, 0xfff8fafc, 700);
    c.rect(114, y + 382, 10, 10, scDot, 5);
    c.text(v.shortcutSub, 134, y + 372, 1560, 24, 0xff94a3b8, 500);
  }
}

inline ThemeSpec spec() {
  return {"alvidaa", "Alvidaa Classic", 0xff38bdf8, drawBackground, drawHome};
}

}  // namespace classic
}  // namespace themes
}  // namespace alvidaa
#endif
