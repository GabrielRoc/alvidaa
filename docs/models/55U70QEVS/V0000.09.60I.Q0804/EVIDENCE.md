# 55U70QEVS V0000.09.60I.Q0804 — evidence ledger

All measurements 2026-12-13 on the owner's unit.

| Claim | Evidence | Source |
| --- | --- | --- |
| Model 55U70QEVS, serial type 55U7QE, FW V0000.09.60I.Q0804, MTK9655, U09.60, EU_A/PRT, panel 3840x2160 | verified | [findings/00](findings/00-fingerprint.md) |
| Browser Chromium 111.0.0.0 "WebExplorer/3.0.5", Linux aarch64 | verified | [findings/00](findings/00-fingerprint.md) |
| SSDP :3366 dd.xml stub (no transport_protocol); TCP 36669 open; 22/2222/8008 closed pre-chain | verified | [findings/00](findings/00-fingerprint.md) |
| vowOS present; FaaS tree readable inside /APPS | verified | [findings/01](findings/01-preflight.md) |
| fetcher fetchFile write + byte-exact readback (uid 314) | verified | [findings/01](findings/01-preflight.md) |
| sw2.js placed; superwatch invalid-id probe -> formatted 604 | verified | [findings/01](findings/01-preflight.md) |
| Superwatch 83+82 land; postinst uid 0 / CapEff 000001ffffffffff; dropbear on 8008 + firewall ACCEPT | verified | [findings/02](findings/02-root-ssh.md) |
| a6q-only build (no fill_passwd) rejects all key logins; with fill_passwd, key-only login as root works | verified | [findings/02](findings/02-root-ssh.md) |
| Cold reboot: re_sshd start uid=314, attempt 1 [90:0]/[91:0], ARMED ~45 s into boot; SSH back | verified | [findings/03](findings/03-boot-persistence.md) |
| OTA freeze (`OTA_FREEZE` REJECTs `131.189.69.51`), re-armed by `postinst` via `re_sshd` and verified across a second cold reboot | verified | [findings/04](findings/04-ota-freeze.md) |
| Lane 1 launcher + MQTT pairing working | verified | owner report |