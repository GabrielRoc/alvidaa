# 70A6K V0000.09.09K.P1124 — evidence ledger

All observations on the owner's unit ([@GabrielRoc](https://github.com/GabrielRoc)),
2026-12-22, host WSL2 `Helios16`. Captures and logs referenced below were
collected in-session; secret/PII fields (MACs, tokens, keys) are redacted
from anything committed.

| Claim | Grade | Evidence | Source |
| --- | --- | --- | --- |
| Identity: 70A6K / `70A51HSV`, MTK9602, U09.09, `V0000.09.09K.P1124`, Chromium 111 armv7l | verified | `Hisense_*` bridge calls via `launcher/fingerprint-full.html` (prior session) | [findings/00](findings/00-fingerprint.md) |
| Precise browser: Odin/111.5563.5.1, Chrome/111.0.5563.146; model string `70A51HSV;MTK9602/V0000.09.09K.P1124;UHD;70A5HS` | verified | recon v1 UA capture | [findings/02](findings/02-recon-ladder.md) |
| Pairing: Sidee `modern` profile (static rc=5 / modern rc=0), brand `his`; applist round-trip | verified | sidee pair log + `sidee.py list` (BRA tiles; TV Browser id 16) | [findings/01](findings/01-pairing.md) |
| SSDP: `transport_protocol=3290`, `region=8`, `brand=his`, descriptor on :38400 | verified | `GET /MediaServer/rendererdevicedesc.xml` (MACs redacted) | [findings/04](findings/04-root-ssh.md) |
| File bridge: base `/APPS`, single-`../` traversal open, errno leaks resolved path, boolean `ret`, wire `POST localhost:9009/service/hiutils` | verified | recon-55 v1–v4 captures | [findings/02](findings/02-recon-ladder.md) |
| Mounts: `/usr/local` dm-4 ro, `/opt` dm-5 ro, root squashfs ro; `/APPS` p41, `/var/local` p39, `/OAD` p42 rw; SELinux enforce=0 | verified | `../proc/mounts`, `../sys/fs/selinux/enforce` reads | [findings/02](findings/02-recon-ladder.md) |
| `/etc/rc.d/rc.local` exists and execs `/var/local/otaTest.sh` as root when present; hook target absent pre-session | verified | full rcS + rc.local text captures; `otaTest.sh` ENOENT | [findings/02](findings/02-recon-ladder.md) |
| phoenix uid 314, groups incl. 616 (superwatch); jsservice.basic CHA | verified | `../proc/self/cmdline`, `../proc/self/status` | [findings/02](findings/02-recon-ladder.md) |
| serviceList.json: 4 stock entries (ipchandler/tvinfo/hiutils/fetcher); fetcher is a service, `permission:{}`; `functions/fetch/` dir exists, `sw2.js` absent | verified | paced constants ladder reads | [findings/02](findings/02-recon-ladder.md) |
| Write surface ungated: hiutils `fileWrite` + fetcher `fetchFile` into `/APPS` and package dirs, marker readbacks exact | verified | write-test capture (4 markers) | [findings/03](findings/03-write-surface.md) |
| Superwatch install **53** / uninstall **54** on this build | verified | socket replies `90:0`, `91:0` to the 53/54 list | [findings/04](findings/04-root-ssh.md) |
| IPK postinst runs uid 0, CapEff `0000003fffffffff` | verified | postinst log (`/proc/self/status` inside postinst) + root SSH session reading | [findings/04](findings/04-root-ssh.md) |
| Key-only dropbear 2022.83 (a7k patches) on 0.0.0.0:8008; iptables ACCEPT rule 1 in FIREWALL_IN_EULAON | verified | `:1F48` LISTEN in `/proc/net/tcp`, pid 5445, `iptables -L --line-numbers`, successful SSH | [findings/04](findings/04-root-ssh.md) |
| OTA `upgradeFlag:"0"` (BRA); file EACCES as uid 314 | verified | root-SSH read of `/OAD/AppUpgradeSwitch.json` | [findings/04](findings/04-root-ssh.md) |
| Build date 2025-11-24 | verified (inferred from two concordant readings) | kernel `#1 SMP PREEMPT Mon Nov 24 … 2025` + package versions `…20251124k` | [findings/02](findings/02-recon-ladder.md) |
| busybox present (`/usr/local/bin/busybox`); `id`/`wget`/`curl`/`nc` absent; bash 3.2.57 | verified | `command -v` sweep over root SSH | [findings/04](findings/04-root-ssh.md) |
| Boot hook armed (`/var/local/otaTest.sh`), live idempotence `ARMED at attempt 0` | verified | hook log `/var/local/alvidaa-hook.log` | [findings/04](findings/04-root-ssh.md) |
| Boot persistence across cold boot | verified | new boot_id `8977ffd7…` ≠ pre-reboot `30a69a47…`; hook log `uptime=6.09 … ARMED at attempt 0`; root SSH at uptime 28.99 s, no manual re-arm; owner pressed Power after `/bin/reboot` powered the set off | [findings/05](findings/05-boot-persistence.md) |
| Reboot paths: `/sbin/reboot` absent; `/usr/local/bin/reboot` needs libdirect; `/bin/reboot` (mtk_reboot) powers off | verified | measured attempts over root SSH | [findings/05](findings/05-boot-persistence.md) |
| `make_installer.py` postinst whitelist bug (missing separator before `printf`) | verified | `/APPS/shell` contained `bash present printf /bin/bash`; rewritten cleanly over SSH | [findings/04](findings/04-root-ssh.md) |
| `scp` SFTP mode fails (no sftp-server); `cat >` over SSH works | verified | scp error + successful hook deployment | [findings/04](findings/04-root-ssh.md) |