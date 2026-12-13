# 55U70QEVS V0000.09.60I.Q0804 — evidence ledger

All measurements 2026-12-13 on the owner's unit, read-only or benign-preflight
only. Nothing armed; see [README](README.md) teardown.

| Claim | Evidence | Source |
| --- | --- | --- |
| Model 55U70QEVS, serial type 55U7QE, firmware V0000.09.60I.Q0804, chipset MTK9655, VIDAA U09.60, API 3.0.1, region EU_A, country PRT, panel 3840x2160 | verified | [findings/00-fingerprint.md](findings/00-fingerprint.md) |
| Browser: Chromium 111.0.0.0 "WebExplorer/3.0.5", platform Linux aarch64 | verified | [findings/00-fingerprint.md](findings/00-fingerprint.md) |
| `WebSDK_*` absent; `Hisense_*` getter bridge present; SSDP :3366 dd.xml stub (modelName 55U7QE, no transport_protocol) | verified | [findings/00-fingerprint.md](findings/00-fingerprint.md) |
| phoenix :9009 HTTP answers 200 with 503 "service register failed" (appconfig gate on register); wss :9888 open | verified | [findings/00-fingerprint.md](findings/00-fingerprint.md) |
| `vowOS.service.syncExecute` present; `hiutils` fileRead works inside `/APPS` (FaaS tree layout matches sibling) | verified | [findings/01-preflight.md](findings/01-preflight.md) |
| fetcher start over WS 9888; `fetchFile` wrote marker file into `/APPS/.alvidaa-write-test`; readback byte-exact | verified | [findings/01-preflight.md](findings/01-preflight.md) |
| `sw2.js` placed into `pkgs/tv.vidaa.jsservice.basic/CHA/functions/fetch/` via fetchFile | verified | [findings/01-preflight.md](findings/01-preflight.md) |
| superwatch socket alive from FaaS context: invalid id → `\x07\x00\x00\x00999:604` | verified | [findings/01-preflight.md](findings/01-preflight.md) |
| Lane 1 launcher + MQTT pairing working (owner's external server) | verified | owner report |
| superwatch 83/82 install lands on this board; postinst uid 0 | untested | not armed |