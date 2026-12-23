# 70A6K V0000.09.09K.P1124 — modding notes

Operational notes for the owned unit, 2026-12-22. The chain and its
evidence: [README](README.md), [findings/04](findings/04-root-ssh.md),
[findings/05](findings/05-boot-persistence.md). Own-TV-only, LAN-local;
every write is on rw partitions and reversible.

## Root SSH

```sh
ssh -p 8008 -i server/keys/tv_root_ed25519 root@<tv-ip>
```

- Key-only (no password auth compiled in). The private key stays in
  `server/keys/` (gitignored).
- The session PATH is minimal — export
  `PATH=/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin` first (the
  `server/tv` wrapper idiom; override its default host with
  `TV_HOST=<tv-ip>`).
- No `id`/`uname` on the stock PATH: identity proof is
  `grep -E '^(Uid|CapEff):' /proc/self/status`. `busybox` exists at
  `/usr/local/bin/busybox` (applets not symlinked; call
  `/usr/local/bin/busybox <applet>`). bash 3.2.57 present.
- File transfer: **`scp` in SFTP mode fails** (no sftp-server). Use
  `ssh … 'cat > /path' < localfile`.
- PTY: not separately characterized on this unit yet (the 43A6K P0930
  report documents broken UNIX98 PTYs on its kernel; this build's
  `CONFIG_UNIX98_PTYS` state is unverified — non-PTY commands work).

## Re-arm / persistence

- Boot persistence is the native hook: `/var/local/otaTest.sh` (executed
  by `/etc/rc.d/rc.local` as root). Cold-boot verified; log at
  `/var/local/alvidaa-hook.log`.
- Manual re-arm without reboot (if the hook is ever removed):
  `tools/u7q/web/trigger-u909.html` served from the installer server —
  superwatch uninstall 54 → install 53 re-runs the IPK postinst.
- Reboot: `/sbin/reboot` absent; `/usr/local/bin/reboot` needs
  `libdirect-1.4.so.0`; **`/bin/reboot` (mtk_reboot) powers the set off** —
  press Power to bring it back (same as the 43A6K).

## Host environment (WSL2 NAT)

- The TV reaches served pages only via Windows portproxy on the Windows
  LAN IP. This session: 8765 (recon pages, `launcher/` docroot) and 9000
  (`tools/u7q/web/server.py` — installer pages, `pub/` artifacts, POST
  captures). Teardown of a forward (PowerShell Admin):
  `netsh interface portproxy delete v4tov4 listenaddress=0.0.0.0 listenport=<port>;
  Remove-NetFirewallRule -DisplayName "WSL alvidaa <port>"`
- Pairing: Sidee (`Empi9245/Sidee`), `modern` profile, brand `his`;
  session at `~/.sidee/session.json` (never committed). One MQTT client
  per TV — quit any GUI/other server before CLI calls.
- Page launch over MQTT: `tools/common/scripts/launch_tile.py`
  (`SIDEE=/tmp/sidee-check`).

## OTA freeze (in place)

- Owner: auto-update off in the TV menu + router DNS block of
  `ota-tv.vidaahub.com`.
- On-unit: `/OAD/AppUpgradeSwitch.json` `upgradeFlag:"0"` (BRA) —
  readable only as root (EACCES as uid 314). Never write `/OAD`.

## Teardown

Full list in [findings/04 § State on the TV now](findings/04-root-ssh.md)
and [findings/05 § Teardown](findings/05-boot-persistence.md). Summary:
remove the hook (`/var/local/otaTest.sh` + log), `opkg remove
re.installer`, delete `/APPS/.re_sshd`, `/APPS/shell`,
`/APPS/installer.ipk`, the `sw2.js` shim, the four recon markers, and the
firewall rules (8008 ACCEPT + ALV_BLOCK chain); reboot clears volatile
state. No read-only partition was modified; verified boot stays green.

## Launcher / Lane 3+

Untested on this unit. The write surface and root SSH are in place for
the launcher lanes when wanted; nothing was installed beyond the root
kit and the ad/telemetry REJECT chain the canonical postinst carries.