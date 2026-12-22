/* MIT. Deskbox Console theme (inspired by tools/launcher-host/deskbox-home.js by @lhenr1que). */
#ifndef ALVIDAA_THEMES_DESKBOX_HPP
#define ALVIDAA_THEMES_DESKBOX_HPP
#include "theme.hpp"

namespace alvidaa {
namespace themes {
namespace deskbox {

inline void drawBackground(Canvas& c, const View& v) {
  drawWallpaperBackdrop(c, v);
  drawFavoriteGlow(c, v);
}

inline void drawHome(Canvas& c, const View& v) {
  const auto& inputs = *v.inputs;
  const auto& shortcuts = *v.shortcuts;
  int liveCount = 0;
  for (const InputView& in : inputs)
    if (in.connected && !v.snapshot) ++liveCount;

  // Console top status bar
  c.gradient(64, 36, 1792, 76, 0xe8131c2b, 0xe80d1420, 18);
  c.rect(88, 64, 10, 10, 0xff38bdf8, 5);
  c.text("DESKBOX  ·  ALVIDAA", 110, 58, 420, 20, 0xffcbd5e1, 700);
  c.text(v.timeText + "   ·   " + v.dateText, 600, 56, 720, 24, 0xfff8fafc, 600, 1);
  c.rect(1640, 52, 192, 44, liveCount > 0 ? 0x2810b981 : 0x18ffffff, 14);
  c.text(liveCount > 0 ? (std::to_string(liveCount) + " LIVE INPUT" + (liveCount == 1 ? "" : "S")) : "STANDBY",
         1640, 62, 192, 18, liveCount > 0 ? 0xff34d399 : 0xff94a3b8, 600, 1);

  int scCount = static_cast<int>(shortcuts.size());
  c.gradient(64, 140, 1060, 330, 0xe6111826, 0xe60a0f1a, 24);
  c.gradient(1152, 140, 704, 330, 0xe6111826, 0xe60a0f1a, 24);
  std::string heroTitle, heroSub, heroBadge;
  uint32_t accent = 0xff38bdf8;
  if (v.onShortcuts && v.shortcut >= 0 && v.shortcut < scCount) {
    const ShortcutView& sc = shortcuts[static_cast<size_t>(v.shortcut)];
    heroTitle = sc.isApps ? "All Apps" : clipUtf8(sc.label, 24);
    heroBadge = sc.isApps         ? "APP LIBRARY"
                : sc.isPlaceholder ? "FAVORITE"
                : sc.isFavorite    ? "FAVORITE"
                : sc.isTvSettings  ? (v.nativeSettings ? "NATIVE SETTINGS" : "STOCK SETTINGS")
                                   : "LAUNCHER";
    if (sc.isFavorite) accent = sc.brandColor;
    heroSub = v.shortcutSub;
    c.gradient(1152, 140, 704, 330, withAlpha(accent, 0.22), 0x00000000, 24);
    if (sc.isDoor)
      c.image(sc.iconKey, 1412, 240, 184, 124, 0);
    else if (!sc.isPlaceholder && !sc.iconKey.empty())
      c.image(sc.iconKey, 1440, 240, 128, 128, 0);
    else if (!sc.isPlaceholder) {
      c.rect(1440, 240, 128, 128, accent, 28);
      c.text(sc.initial, 1440, 264, 128, 68, 0xffffffff, 700, 1);
    }
  } else if (!inputs.empty()) {
    const InputView& focus = inputs[static_cast<size_t>(v.dock)];
    heroTitle = clipUtf8(focus.label, 24);
    heroBadge = focus.connected && !v.snapshot ? "LIVE SIGNAL"
                : focus.isBoot                 ? "BOOT DEFAULT"
                                               : "INPUT SOURCE";
    accent = focus.connected && !v.snapshot ? 0xff10b981 : 0xff38bdf8;
    heroSub = (focus.portName.empty() ? focus.id : focus.portName) + "  ·  OK to switch";
    if (focus.iconKey.empty())
      c.image(focus.artKey, 1360, 210, 288, 194, 0);
    else
      c.image(focus.iconKey, 1440, 240, 128, 128, 0);
  } else {
    heroTitle = "Deskbox";
    heroBadge = "READY";
    heroSub = "No inputs reported";
  }
  c.rect(88, 176, 6, 258, accent, 3);
  c.rect(118, 176, 220, 34, withAlpha(accent, 0.22), 12);
  c.text(heroBadge, 118, 183, 220, 16, accent, 700, 1);
  c.text(heroTitle, 118, 236, 970, 64, 0xfff8fafc, 700);
  c.text(heroSub, 118, 340, 970, 24, 0xff94a3b8, 500);

  // Row 1: Shortcuts & Favorites
  c.text("FAVORITES & LAUNCHER", 64, 500, 500, 18, v.onShortcuts ? 0xff38bdf8 : 0xff64748b, 700);
  int scStart = (v.shortcut / 6) * 6;
  int scEnd = std::min(scCount, scStart + 6);
  int fx = -1, fy = 0, fw = 0;
  for (int i = scStart; i < scEnd; i++) {
    const ShortcutView& sc = shortcuts[static_cast<size_t>(i)];
    int x = 64 + (i - scStart) * 302, ty = 532;
    bool focused = v.onShortcuts && i == v.shortcut;
    c.gradient(x, ty, 282, 164, focused ? 0xff1e2d42 : 0xff111825,
               focused ? 0xff131e2e : 0xff0b1019, 18);
    if (focused) {
      c.rect(x + 18, ty, 246, 3, 0xff38bdf8);
      fx = x + 18;
      fy = ty + 161;
      fw = 246;
    }
    if (sc.isPlaceholder) {
      c.rect(x + 109, ty + 28, 64, 64, 0x18ffffff, 16);
      if (v.onShortcuts) v.hit(x, ty, 282, 164, i);
      continue;
    }
    if (sc.isDoor)
      c.image(sc.iconKey, x + 79, ty + 22, 124, 84, 0);
    else if (!sc.iconKey.empty())
      c.image(sc.iconKey, x + 109, ty + 26, 64, 64, 0);
    else {
      c.rect(x + 109, ty + 26, 64, 64, sc.brandColor, 14);
      c.text(sc.initial, x + 109, ty + 37, 64, 38, 0xffffffff, 600, 1);
    }
    c.text(clipUtf8(sc.label, 20), x + 10, ty + 114, 262, 22,
           focused ? 0xffffffff : 0xffcbd5e1, 600, 1);
    if (v.onShortcuts) v.hit(x, ty, 282, 164, i);
  }

  // Row 2: Inputs Dock
  c.text("INPUTS DOCK", 64, 734, 500, 18, v.onDock ? 0xff38bdf8 : 0xff64748b, 700);
  int start = (v.dock / 6) * 6;
  int end = std::min(static_cast<int>(inputs.size()), start + 6);
  for (int i = start; i < end; i++) {
    const InputView& in = inputs[static_cast<size_t>(i)];
    int x = 64 + (i - start) * 302, ty = 766;
    bool focused = v.onDock && i == v.dock;
    c.gradient(x, ty, 282, 192, focused ? 0xff1e2d42 : 0xff111825,
               focused ? 0xff131e2e : 0xff0b1019, 18);
    if (focused) {
      c.rect(x + 18, ty, 246, 3, 0xff38bdf8);
      fx = x + 18;
      fy = ty + 189;
      fw = 246;
    }
    if (in.connected && !v.snapshot) {
      c.rect(x + 16, ty + 16, 84, 28, 0x2810b981, 12);
      c.text("LIVE", x + 16, ty + 20, 84, 16, 0xff34d399, 700, 1);
    } else {
      c.rect(x + 16, ty + 16, 104, 28, 0x10ffffff, 12);
      c.text(in.isBoot ? "BOOT" : "STANDBY", x + 16, ty + 20, 104, 16,
             in.isBoot ? 0xff7dd3fc : 0xff64748b, 600, 1);
    }
    if (i < 9) {
      c.rect(x + 234, ty + 14, 32, 32, focused ? 0x3838bdf8 : 0x10ffffff, 8);
      c.text(std::to_string(i + 1), x + 234, ty + 18, 32, 18,
             focused ? 0xff7dd3fc : 0xff94a3b8, 600, 1);
    }
    if (in.iconKey.empty())
      c.image(in.artKey, x + 79, ty + 46, 124, 84, 0);
    else
      c.image(in.iconKey, x + 113, ty + 48, 56, 56, 0);
    c.text(clipUtf8(in.label, 20), x + 10, ty + 138, 262, 24,
           focused ? 0xffffffff : 0xff94a3b8, 600, 1);
    if (v.onDock) v.hit(x, ty, 282, 192, i);
  }
  if (fx >= 0) v.drawFocusBar(c, fx, fy, fw, 3, 0xff38bdf8, 1);
}

inline ThemeSpec spec() {
  return {"deskbox", "Deskbox Console", 0xff38bdf8, drawBackground, drawHome};
}

}  // namespace deskbox
}  // namespace themes
}  // namespace alvidaa
#endif
