# 55U70QEVS V0000.09.60I.Q0804 — modding notes

## Lane 1 (no-root launcher)

- Works with an external server (owner runs `vidaa_server.py` on a LAN host;
  pages delivered through `/api/open`).
- Pairing: MQTT RemoteNow 36669, cert + token auth, as on other U09.60 units.
- SSDP exposes only a stub `dd.xml` on :3366 (modelName `55U7QE`, no
  `transport_protocol`) — fingerprint via `launcher/fingerprint-full.html`;
  probe TCP 36669 (firmware disables ICMP).

## Root lane (achieved + persistent, 2026-12-13)

- Chain: 100U7Q family via [tools/u7q/](../../../../tools/u7q/README.md);
  boot persistence via the `re_sshd` service (65U70QEVS pattern), deployed
  over the fetcher lane without SSH.
- **OTA freeze: active on this unit** (findings/04) — `OTA_FREEZE` chain
  REJECTs `131.189.69.51` (`ota-tv.vidaahub.com`, resolved on-unit), re-armed
  by the postinst on every boot via re_sshd. Teardown: flush the chain, or
  uninstall the package.
- **Build trap:** the a6q/e7qtuk patch set alone (shell/perms bypass) yields a
  Dropbear that silently rejects every key login on this build — root's home
  stays `/basic` (read-only). Add the 100U7Q/65U70QEVS `fill_passwd()` patch
  (uid-0 home → `/APPS/.re_sshd/root_home`). Binary: aarch64 static-pie
  Dropbear 2026.94 via `zig cc -target aarch64-linux-musl`.
- Re-arm after a manual uninstall or OTA: `trigger.html` (83+82), or just
  reboot — `re_sshd` re-arms automatically.

## Operational gotchas (this unit, 2026-12-13)

- The TV browser does not reload the **same** URL via `/api/open`; push a
  renamed copy to force a fresh page run.
- FaaS module resolution can switch between `CHA/` and `current/` between
  runs; write helper modules to both.
- `fetchFile` has no mkdir; create dirs with a FaaS `fs.mkdirSync` helper.
- `fetchFile` targets must have an existing parent dir.
- The `re_sshd` service runs uid 314 and cannot write its marker under
  `0700 root /APPS/.re_sshd` — read `/tmp/re_sshd_boot.log` for the boot
  trace.
- Bitwarden SSH agent only signs for hosts listed in the item's hostname/URI
  field; add the TV IP or it offers nothing silently.

## Teardown

Persistence off: restore `serviceList.json.bak`, remove `services/re_sshd/`,
reboot. Full cleanup: superwatch `83` + remove `/APPS/.re_sshd`,
`/APPS/installer.ipk`, `/APPS/shell`, helper modules, preflight residuals.