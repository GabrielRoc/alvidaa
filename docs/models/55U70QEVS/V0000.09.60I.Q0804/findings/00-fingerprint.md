# 00 — Fingerprint

**Date:** 2026-12-13
**Method:** `launcher/fingerprint-full.html` (read-only, no writes) opened on
the TV browser from the owner's external Lane 1 server; report captured on
screen and transcribed. Companion LAN-side probe: SSDP M-SEARCH + `dd.xml`
fetch, TCP probes of 36669/3366/22/2222/8008.

## Constants

| Field | Value |
| --- | --- |
| Model (`Hisense_GetModelName`) | 55U70QEVS |
| Serial type | 55U7QE |
| Firmware | V0000.09.60I.Q0804 |
| Chipset | MTK9655 |
| VIDAA OS | U09.60 |
| API version | 3.0.1 |
| Region / country | EU_A / PRT |
| Panel | 3840*2160 |
| Network | wireless, owner LAN |
| Device ID | `012003039003001256000126…` (device-identifying tail redacted) |
| Feature code | 012003039003001256000126 |
| Capability code | 2026010402 |

## Browser / bridge surface

- UA: `Mozilla/5.0 (X11; Linux aarch64) AppleWebKit/537.36 (KHTML, like Gecko)
  Chrome/111.0.0.0 WebExplorer/3.0.5 fari/537.36` — aarch64 platform string,
  consistent with the native-aarch64 userland documented on 65U70QEVS.
- `WebSDK_*`: absent (websdk fn list empty) — same as sibling Q0804.
- `Hisense_*`: getter bridge present (model/firmware/chipset/region readable).
- phoenix probes: `http://localhost:9009` answers 200 with
  `{"ret":false,"msg":"service register failed","session":-1,"code":503,
  "sdkVersion":"1.5.0"}` (appconfig gate on the register call — blocks the
  self-install lane, not the FaaS lane); `wss://localhost:9888` **open**.
- Loopback UPnP probes silent (vendor binds LAN IP; expected).

## LAN-side

- SSDP responder on :3366 serves a stub `dd.xml`: manufacturer Hisense,
  modelName `55U7QE`, no `transport_protocol` — the 2024+ stub pattern
  (same as 75U8QTUK / 100U7SAU rows).
- TCP: 36669 open (MQTT RemoteNow), 3366 open; 22/2222/8008 closed (nothing
  rooted yet, as expected pre-chain).