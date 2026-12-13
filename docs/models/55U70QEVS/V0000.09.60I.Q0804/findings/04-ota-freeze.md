# 04 — OTA freeze (kernel layer, boot-persistent)

**Date:** 2026-12-13
**Method:** 55E7QTUK pattern — the freeze lives in the installer IPK's
`postinst` (the first root executor on every boot; `re_sshd` re-runs it), so
it re-arms across reboots without a boot hook.

## Endpoints (resolved ON-UNIT, not assumed)

FaaS `dns.lookup` helper over `POST /function/basic/fetch/dnsres`:

| Name | Resolved | Action |
| --- | --- | --- |
| `ota-tv.vidaahub.com` | `131.189.69.51` | REJECT (OTA freeze) — same constant as 55E7QTUK/owner |
| `vidaa-base-auth(-eu).vidaahub.com` | `131.189.128.123` | already in the shared ALV_BLOCK list (owner-side collateral, unit lives with it) |
| `dns.google` | `8.8.4.4` | DoH bootstrap already REJECTed in ALV_BLOCK (8.8.8.8/8.8.4.4:443) |

CDN collateral: `131.189.69.51` is shared with auth/file-ul; accepted by owner
(55E7QTUK precedent).

## Build + apply

Custom builder = `tools/u7q/scripts/make_installer.py` with one postinst step
added before the launcher-host step: dedicated `OTA_FREEZE` chain
(`-N`/`-F` idempotent, `REJECT 131.189.69.51`, hooked at OUTPUT position 1).
Installed via the normal chain (fetchFile → superwatch 83+82); `postinst`
logged the rule count.

## Verified

- Pre-reboot: `OTA_FREEZE` at OUTPUT #1; `(exec 3<>/dev/tcp/131.189.69.51/80)`
  fails while LAN host connects (control).
- Post-reboot (reboot issued over root SSH): SSH back via `re_sshd`, freeze
  rule re-present at OUTPUT #1, OTA connect still blocked — the freeze
  re-armed from this boot's own postinst, no PC involved.

## Notes

- Session shells have a minimal PATH: `iptables` lives at
  `/basic/bin/iptables/iptables`; `tail`/`cut`/`busybox`/`wget` absent from
  PATH — use absolute paths or bash `/dev/tcp` for tests.
- Teardown: `iptables -F OTA_FREEZE; iptables -D OUTPUT -j OTA_FREEZE`
  (rules vanish at reboot anyway once the package is uninstalled / the step
  is removed from the IPK).