/* MIT. Free My TV theme (inspired by tools/launcher-host/free-my-tv-native.js). */
#ifndef ALVIDAA_THEMES_FMTV_HPP
#define ALVIDAA_THEMES_FMTV_HPP
#include "theme.hpp"

namespace alvidaa {
namespace themes {
namespace fmtv {

inline void drawBackground(Canvas& c, const View& v) {
  drawWallpaperBackdrop(c, v, 0x30080a10, 0xc8080a10);
  drawFavoriteGlow(c, v);
}

inline void drawHome(Canvas& c, const View& v) {
  const auto& inputs = *v.inputs;
  const auto& shortcuts = *v.shortcuts;

  // Centered calm editorial clock
  c.text(v.timeText, 160, 116 - v.pan, 1600, 156, 0xfff8fafc, 300, 1);
  c.text(v.dateText, 160, 314 - v.pan, 1600, 26, 0xffcbd5e1, 500, 1);
  if (!inputs.empty() && v.onDock) {
    const InputView& focus = inputs[static_cast<size_t>(v.dock)];
    std::string cue = clipUtf8(focus.label, 28) + "  ·  " +
                      (focus.connected && !v.snapshot ? "LIVE"
                       : focus.signalKnown            ? "STANDBY"
                                                      : "INPUT");
    c.rect(560, 390 - v.pan, 800, 52, 0xb0151822, 26);
    c.text(cue, 580, 402 - v.pan, 760, 22,
           focus.connected && !v.snapshot ? 0xfffbbf24 : 0xffe2e8f0, 600, 1);
  }

  // Curated bottom shelf (Inputs)
  c.text("INPUTS", 112, 732 - v.pan, 500, 20, 0xff94a3b8, 600);
  int start = (v.dock / 6) * 6;
  int end = std::min(static_cast<int>(inputs.size()), start + 6);
  int dockFx = -1, dockFy = 0;
  for (int i = start; i < end; i++) {
    const InputView& in = inputs[static_cast<size_t>(i)];
    int x = 112 + (i - start) * 284, y = 768 - v.pan;
    bool focus = v.onDock && i == v.dock;
    c.gradient(x, y, 264, 196, focus ? 0xff262936 : 0xd815171f,
               focus ? 0xff1a1c26 : 0xd80e1017, 24);
    if (focus) {
      dockFx = x;
      dockFy = y;
    }
    c.rect(x + 20, y + 20, 10, 10, in.connected && !v.snapshot ? 0xff10b981 : 0xff64748b, 5);
    if (i < 9) c.text(std::to_string(i + 1), x + 216, y + 16, 32, 18, 0xff94a3b8, 600, 1);
    if (in.iconKey.empty())
      c.image(in.artKey, x + 70, y + 44, 124, 84, 0);
    else
      c.image(in.iconKey, x + 104, y + 44, 56, 56, 0);
    c.text(clipUtf8(in.label, 20), x + 10, y + 138, 244, 24,
           focus ? 0xffffffff : 0xffcbd5e1, 600, 1);
    if (v.onDock) v.hit(x, y, 264, 196, i);
  }
  if (dockFx >= 0) v.drawFocusBar(c, dockFx + 28, dockFy + 192, 208, 4, 0xfff59e0b, 2, v.panning);

  // Second shelf (Shortcuts / Favorites)
  int sy = 1080 + 200 - v.pan;
  c.text("SHELF", 112, sy, 500, 22, 0xfff59e0b, 700);
  int count = static_cast<int>(shortcuts.size());
  int scStart = (v.shortcut / 6) * 6;
  int scEnd = std::min(count, scStart + 6);
  int scFx = -1, scFy = 0;
  for (int i = scStart; i < scEnd; i++) {
    const ShortcutView& sc = shortcuts[static_cast<size_t>(i)];
    int x = 112 + (i - scStart) * 284, ty = sy + 56;
    bool focused = v.onShortcuts && i == v.shortcut;
    c.gradient(x, ty, 264, 196, focused ? 0xff262936 : 0xd815171f,
               focused ? 0xff1a1c26 : 0xd80e1017, 24);
    if (focused) {
      scFx = x;
      scFy = ty;
    }
    if (sc.isPlaceholder) {
      c.rect(x + 100, ty + 40, 64, 64, 0x18ffffff, 16);
      if (v.onShortcuts) v.hit(x, ty, 264, 196, i);
      continue;
    }
    if (sc.isDoor)
      c.image(sc.iconKey, x + 70, ty + 36, 124, 84, 0);
    else if (!sc.iconKey.empty())
      c.image(sc.iconKey, x + 100, ty + 40, 64, 64, 0);
    else {
      c.rect(x + 100, ty + 40, 64, 64, sc.brandColor, 16);
      c.text(sc.initial, x + 100, ty + 51, 64, 38, 0xffffffff, 600, 1);
    }
    c.text(clipUtf8(sc.label, 20), x + 10, ty + 138, 244, 24,
           focused ? 0xffffffff : 0xffcbd5e1, 600, 1);
    if (v.onShortcuts) v.hit(x, ty, 264, 196, i);
  }
  if (scFx >= 0) v.drawFocusBar(c, scFx + 28, scFy + 192, 208, 4, 0xfff59e0b, 2, v.panning);
  if (v.onShortcuts && v.shortcut >= 0 && v.shortcut < count) {
    const ShortcutView& sc = shortcuts[static_cast<size_t>(v.shortcut)];
    c.text(sc.isApps ? "All Apps" : clipUtf8(sc.label, 28), 112, sy + 310, 1696, 52, 0xfff8fafc, 700);
    c.text(v.shortcutSub, 112, sy + 384, 1696, 24, 0xff94a3b8, 500);
  }
}

inline ThemeSpec spec() {
  return {"fmtv", "Free My TV", 0xfff59e0b, drawBackground, drawHome};
}

}  // namespace fmtv
}  // namespace themes
}  // namespace alvidaa
#endif
