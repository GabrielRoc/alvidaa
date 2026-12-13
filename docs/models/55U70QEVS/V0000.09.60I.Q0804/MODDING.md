# 55U70QEVS V0000.09.60I.Q0804 — modding notes

## Lane 1 (no-root launcher)

- Works on this unit with an external server (owner runs `vidaa_server.py` on
  a LAN host; pages delivered through `/api/open`).
- Pairing: MQTT RemoteNow 36669, cert + token auth, as on other U09.60 units.
- SSDP exposes only a stub `dd.xml` on :3366 (modelName `55U7QE`, no
  `transport_protocol`) — fingerprint via `launcher/fingerprint-full.html`,
  probe TCP 36669 (firmware disables ICMP).

## Root lane (status: preflight only)

- Same firmware string and SoC as [65U70QEVS](../../65U70QEVS/V0000.09.60I.Q0804/README.md):
  the 100U7Q-family chain (fetcher write → superwatch 83/82 → IPK postinst)
  transplants, with the documented adaptation **aarch64 static Dropbear**
  (this board runs native aarch64 userland; armhf compat loader exists).
- Tooling: [tools/u7q/](../../../../tools/u7q/README.md) (`web/install.html`,
  `faas/sw2.js`, `scripts/make_installer.py`). `bin/` ships placeholders —
  build Dropbear yourself or supply a static aarch64 build.
- Preflight residuals on the unit (harmless, see README teardown):
  `/APPS/.alvidaa-write-test` and `sw2.js` in the FaaS fetch dir.

## Notes for the next session

- Check `/APPS` state before re-running preflight: a previous session may have
  left `sw2.js` or armed state (repo rule: check TV state + git log first).
- The decisive gate on this firmware generation is the superwatch reply to
  `83`/`82` (55U67LEVS/Q0707 failed there with `rc -1`); this unit's socket
  answered the benign invalid-id probe with `604`, so the gate looks open —
  only the install itself is unverified.