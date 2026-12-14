# 03 — Boot persistence verified (re_sshd service)

**Date:** 2026-12-13
**Method:** deploy the `re_sshd` autostart service (65U70QEVS finding 06
pattern) entirely over the fetcher lane (no SSH), then reboot over root SSH.

## Deploy (no SSH)

1. Read `services/serviceList.json` via vowOS `hiutils` fileRead; merge the
   `{"id":"re_sshd","autoStart":true,"isKeepAlive":false}` entry; keep the
   original as `serviceList.json.bak`.
2. `fetchFile` merged list, backup, and the canonical
   `services/re_sshd/{index.js,package.json}` (from
   `docs/models/65U70QEVS/V0000.09.60I.Q0804/source/re_sshd/`) into
   `/APPS/pkgs/tv.vidaa.jsservice.basic/CHA/services/`.
3. The `re_sshd/` dir does not exist and `fetchFile` has no mkdir: create it
   with a FaaS `fs.mkdirSync` helper (uid 314), triggered over
   `POST /function/basic/fetch/mkmkdir`.

## Reboot test

Reboot issued over root SSH at 15:46:30 (connection dropped). LAN probe saw a
~15 s offline gap; port 8008 open again afterwards.

`/tmp/re_sshd_boot.log` (the service's fallback log — the primary marker under
`/APPS/.re_sshd/` is not writable by uid 314 because that dir is 0700 root;
read the fallback instead):

```
15:46:45 re_sshd start pid=2580 uid=314
15:47:10 attempt 1 uninstall=[90:0] install=[91:0]
15:47:15 ARMED: dropbear up
```

Same shape as the 65U70QEVS trace: service starts ~15 s into boot, first arm
attempt succeeds, Dropbear listening ~45 s after boot. Uptime at check ≈ 233 s
confirms a real cold reboot.

## Teardown (unchanged)

1. `cp serviceList.json.bak serviceList.json`
2. `rm -rf services/re_sshd/`
3. Reboot — Dropbear no longer starts automatically.
Full cleanup adds `83` uninstall + removal of `/APPS/.re_sshd`,
`/APPS/installer.ipk`, `/APPS/shell`.