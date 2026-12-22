# Lane 4 Home Themes (`alvidaa/themes/`)

Modular Home-screen layouts for the standalone C++/GLES3 DirectFB launcher (`alvidaa-ui`). Each theme lives in its own header and draws onto the shared `Canvas` using a read-only `View` snapshot — no supervisor, APM, Model-RPC, or preference changes required.

## Included themes

| ID | Label | Inspiration | File |
| --- | --- | --- | --- |
| `alvidaa` | Alvidaa Classic | Default Lane 4 dock + pan | [`alvidaa.hpp`](alvidaa.hpp) |
| `tvos` | tvOS Home | Lane 3 `native-tvos.js` (`@SGNight`) | [`tvos.hpp`](tvos.hpp) |
| `deskbox` | Deskbox Console | Lane 3 `deskbox-home.js` (`@lhenr1que`) | [`deskbox.hpp`](deskbox.hpp) |
| `fmtv` | Free My TV | Lane 3 `free-my-tv-native.js` (`@JacksonDCollins` et al.) | [`fmtv.hpp`](fmtv.hpp) |
| `minimal` | Minimal Flat | Lane 1 `launcher/next/minimal.html` (`@SayanthD`) | [`minimal.hpp`](minimal.hpp) |

Users switch themes live in **Home settings → Launcher theme** (`alvidaa_theme` in `alvidaa-prefs.json`).

## Adding or editing a theme

1. Create `backends/directfb-launcher/alvidaa/themes/<id>.hpp` returning a `ThemeSpec` (`id`, `label`, `accent`, `drawBackground`, `drawHome`) using the helpers in [`theme.hpp`](theme.hpp).
2. Register it in [`registry.hpp`](registry.hpp) (`alvidaa_theme` validation, Home settings cycling, and `Shell::status()` pick it up automatically).
3. Test locally without a TV:
   - `python3 -m unittest backends/directfb-launcher/test_native_parity.py`
   - `node backends/directfb-launcher/emulator/cli.cjs` (live interactive preview on Linux)

For radically different navigation/UX models that don't fit the shared `Dock` + `Shortcuts` state machine, `alvidaa-supervisor` also supports swapping the `--ui` binary directly without forking the supervisor or vendor IPC layer.
