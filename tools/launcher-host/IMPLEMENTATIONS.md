# Lane 3 implementations (Compatibility Fallback)

Lane 3 is the Vue/DOM native lane: a component that replaces `route[0].component`
for `/Launcher` inside the writable vendor bundle, so the TV runs a native home
screen instead of a browser page. No bounce, no watcher, no server on the TV.

> **Status:** Under the [Two-Lane Direction](../../docs/launcher/LANES.md),
> **Lane 4** ([DirectFB C++/GLES3](../../docs/launcher/DIRECTFB-NATIVE-LAUNCHER.md))
> is the flagship rooted launcher on verified SoCs (`MTK9602`, `MTK9655`). Lane 3
> stays maintained here as the compatibility fallback for unverified SoCs
> (`MTK9618`, Novatek `NT72690`, HiSilicon) and for owners who prefer a Vue/DOM
> variant inside the stock shell.

This directory holds every lane-3 implementation. It is one directory on
purpose: the route swap, the SDK adapters and the rollback discipline are
shared, and only the design and the per-build constants differ. To pick one and
put it on a TV, see [VARIANTS.md](VARIANTS.md).

## What is here

| Implementation | Author | Target build | Entry point | State |
| --- | --- | --- | --- | --- |
| **Free My TV** (generic) | [@JacksonDCollins](https://github.com/JacksonDCollins) | 55A7KAU / `09.09O.P1015`, 50A51HUV / `09.01O.P0813` | `free-my-tv-native.js`, `native-platform.js`, `build-native.cjs` | merged, owner-verified on both units |
| **Free My TV** (75U8QTUK port) | [@Kingpandacc](https://github.com/Kingpandacc) | 75U8QTUK / `09.60I.Q0813`, 50U7DSE / `09.62N.Q0923` | `free-my-tv-native-75u8qtuk.js`, `native-platform-75u8qtuk.js`, `build-native-75u8qtuk.cjs` | merged, owner-verified on both units |
| **Free My TV** (U09.09 operation-ui) | [@aleskxyz](https://github.com/aleskxyz) | 75U7KQ / `09.09O.P0930` (CHB), 65A67GEVS / `09.09O.P0930` | `build-native-09o.cjs`: `native-platform.js` + `free-my-tv-native-75u8qtuk.js` | owner-verified; `getCurrentShowApps` like generic, vidaahub icons like 75U8 port |
| **Free My TV** (web parity) | [@roelven](https://github.com/roelven) | 50U7DSE / `V0000.09.62N.Q0923` | `native-web-*.js`, `native-platform-75u8qtuk.js`, `build-native-web-50u7dse.cjs` | owner-verified on 50U7DSE (`free-my-tv-web-50u7dse`) |
| **Deskbox native Home** | [@lhenr1que](https://github.com/lhenr1que) | 43Q60QUV / `V0000.09.60L.Q0623` | `deskbox-home.js`, `native-platform-75u8qtuk.js`, `build-native-deskbox-home.cjs` | owner-verified on 43Q60QUV (`deskbox-home`): console-style Home, wallpapers, 11-app favorites row, remappable keys, EN/pt-BR |
| **alvidaa design** | this repo | 50A51HUV / `09.01O.P0813`, 55M650ME / `V0000.09.09C.P0930` | `native-alvidaa.js`, `native-platform.js`, `build-native-alvidaa.cjs` | installed and rendering on both units. See [NATIVE-ALVIDAA.md](NATIVE-ALVIDAA.md) |
| **alvidaa design** (55A60QUV) | this repo | 55A6NV / `V0000.09.60L.Q0623` (CHB, MTK9603) | `build-native-alvidaa-55a60quv.cjs`: `native-platform-75u8qtuk.js` + `native-alvidaa.js` | owner-verified for app launch, tested inputs/sources, system Settings and Back during current boot; rollback and reinstall passed. See the model's [finding 07](../../docs/models/55A60QUV/V0000.09.60L.Q0623/findings/07-lane3-native-home-preflight.md) |
| **tvOS design** | [@SGNight](https://github.com/SGNight) | 55M650ME / `V0000.09.09C.P0930`, `V0000.09.62Q.Q1012` | `native-tvos.js`, `native-platform.js`, `build-native-tvos.cjs` | verified on 55M650ME (`tvos`): bottom app band with wide plates, All Apps & Settings doors, quiet input chip line, network indicator |

The Free My TV variants are the same product: an offline clock-and-shelf home
that lists apps and inputs through the vendor SDK and opens the real stock
Settings. The 75U8QTUK entry is a per-build port of the generic one, which is
the pattern to copy rather than a second product.

### Who got there first

Worth knowing, because the two contributions are easy to conflate:

- **First code:** JacksonDCollins, PR #24 (2026-11-07 01:24). That is where
  `native-entry.js` and `native-home.cjs` came from, on the 55A7KAU.
- **The write-up the approach is learned from:** Kingpandacc, PR #28
  (2026-11-07 16:20). `docs/models/75U8QTUK/…/findings/09-native-home.md` is
  still the canonical description of the preflight, the route swap, the SDK
  contract table and the rollback.

If you are implementing lane 3, read the 75U8QTUK findings and reuse Jackson's
scaffold. They are complementary, not competing.

## The shared pieces

Every implementation in this directory uses these:

| File | What it does |
| --- | --- |
| `native-entry.js` | the route swap: wraps the stock launcher factory and replaces one route component. It takes the variant from `AlvidaaNativeComponent` and falls back to `AlvidaaFreeMyTV`, so one entry serves every implementation |
| `native-platform.js` | the SDK adapter. Contracts differ per build, so this is the file that gets a sibling when a new build arrives |
| `native-home.cjs`, `native-launcher.js` | the component scaffolding and the shared view logic |
| `native-trial.cjs`, `stock-ui-restart.cjs` | the reversible trial: install, verify, restore |
| `*.test.cjs` | `node --test tools/launcher-host/native*.test.cjs` |

## Adding an implementation

1. **Do not fork the directory.** Add a per-build adapter (`native-platform-<model>.js`) and a build script, and reuse `native-entry.js` and the trial machinery. A new component sets `root.AlvidaaNativeComponent` so the shared entry picks it up; one component per build.
2. **Read `docs/models/<model>/<firmware>/findings/09-native-home.md`** for the build you are targeting. The 75U8QTUK one is the canonical write-up of the approach: what to pin before touching anything, which route to replace, and what the SDK contracts look like there.
3. **Pin the stock file before editing.** Size, owner, mode, md5 and sha256, copied somewhere private. The 75U8QTUK findings show the shape.
4. **Write the rollback first.** These implementations replace a vendor file. If the rollback is not written down before the first write, it is not reversible.
5. **Label it unverified** until it has run on hardware. Nothing in this directory is verified by tests alone.
6. **Register it in `variants.json`** with an empty `verified` list, then add the builds it has actually run on. The installer refuses an unverified pairing. See [VARIANTS.md](VARIANTS.md).

## What lane 3 is not

- Not a place for the canvas launcher. That is lanes 1 and 2, and it lives in `launcher/`.
- Not a place for binaries. Vendor bundles are read at runtime, never vendored.
- Not a place to modify vendor files in the repo. The swap is a runtime wrapper appended after the stock bundle.
