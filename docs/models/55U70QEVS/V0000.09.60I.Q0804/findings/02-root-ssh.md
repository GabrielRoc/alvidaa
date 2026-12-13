# 02 — Root SSH achieved (and the fill_passwd trap)

**Date:** 2026-12-13
**Method:** full 100U7Q-family chain via `tools/u7q` (fetcher → sw2 → superwatch
83+82), owner's unit, from a LAN host serving the installer page; pages pushed
with the owner server's `/api/open`.

## Chain execution (first install)

| Step | Status | Detail |
| --- | --- | --- |
| start fetcher | ✅ | WS `wss://localhost:9888` |
| place sw2.js | ✅ | fetchFile into the jsservice.basic CHA fetch dir |
| download installer.ipk | ✅ | to `/APPS/installer.ipk` |
| superwatch 83 + 82 | ✅ | `90:0` / install accepted |
| postinst | ✅ | uid 0, `CapEff 000001ffffffffff`, dropbear on 8008, firewall ACCEPT injected |

## The trap: a6q-only build rejects the key

The first build used the a6q/e7qtuk patch set (shell-check bypass,
`checkpubkeyperms` bypass, `get_user_shell` override) **without** the
`fill_passwd()` patch from the 100U7Q/65U70QEVS recipe. Result: every login was
`Permission denied (publickey)` even though `authorized_keys` existed at
`/APPS/.re_sshd/root_home/.ssh/authorized_keys` (0600 root), because without
`fill_passwd` root's home stays `/basic` (read-only) and Dropbear looked for
the key at `/basic/.ssh/authorized_keys` (ENOENT).

Diagnosis was read-only: installer log (postinst uid 0 + listening 8008),
`/etc/passwd` (`root:x:0:0:root:/basic:/etc/rootlogin.sh`), FaaS `readfile`
helper proving `root_home` exists but is 0700 root (correct for Dropbear,
invisible to uid 314).

Fix: rebuild with the a7k `fill_passwd` patch on top of the a6q set (unknown
user → `re`/314/`/APPS/.re_sshd/home`; resolved uid 0 →
`/APPS/.re_sshd/root_home` + `/bin/bash`), new IPK, reinstall via the same
chain. Binary: aarch64 static-pie Dropbear 2026.94, zig cc musl, 627,584 B.

## Verified login

`ssh -p 8008 root@<tv>` — key-only (Bitwarden SSH agent signs; the agent item
needs the TV address in its hostname/URI field or it silently offers nothing).
Session shell is minimal-PATH (`id`/`uname` not in PATH; busybox applets or
absolute paths).

## Notes for repeaters

- The TV browser does not reload the **same** URL via `/api/open` — push a
  renamed copy to force a fresh run.
- FaaS module resolution can switch between `CHA/` and `current/` between
  runs; write helpers to both.
- `fetchFile` needs the parent dir to exist; create dirs with a tiny FaaS
  `mkdirSync` helper triggered over `POST /function/basic/fetch/<name>`.