# 55U70QEVS / V0000.09.60I.Q0804 — root achieved + boot-persistent (MTK9655, EU_A/PRT)

**Status:** 2026-12-13, owner's own unit. Lane 1 launcher working; root SSH
(key-only Dropbear on 8008) achieved via the 100U7Q-family chain and
**boot persistence verified across a real cold reboot** (re_sshd autostart
service re-arms ~45 s into boot).

> **Applies to `55U70QEVS` (serial type `55U7QE`; SSDP stub modelName
> `55U7QE`) running `V0000.09.60I.Q0804`, MediaTek MTK9655 with aarch64
> native userland, VIDAA U09.60, region `EU_A` country `PRT`.** The same
> firmware string is documented on the 65-inch sibling
> [65U70QEVS](../../65U70QEVS/V0000.09.60I.Q0804/README.md); this unit adds
> the 55" board to that verified set, with the `fill_passwd` build requirement
> (see findings/02).

> **Contributed by [@crazz](https://github.com/crazz) (unit owner, own LAN).**
> Probe pages reconstructed from sibling findings; wire formats from
> `tools/u7q/`.

## What the chain rests on

Architecture-level properties of this build, in dependency order:

1. **`vowOS.service.syncExecute` + `hiutils` fileRead, jailed to `/APPS`.**
   `WebSDK_*` absent on this build (as on the sibling); `..` traversal blocked.
2. **`basic/fetcher` FaaS with ungated `fetchFile`.** Arbitrary writes as
   uid 314 under `/APPS`; FaaS modules (`sw2.js`, helpers) execute from the
   jsservice.basic fetch dir; a FaaS `mkdirSync` helper creates dirs
   (`fetchFile` has none).
3. **Superwatch UDS reachable from the FaaS context.** `83`/`82` land: vendor
   opkg installs the IPK, `postinst` runs as uid 0 with full capabilities.
4. **aarch64 native userland → Dropbear must be aarch64 static** (zig cc
   musl, static-pie). **Build needs BOTH patch sets:** the a6q/e7qtuk TV
   patches (shell-check / pubkey-perms bypass) *and* the 100U7Q/65U70QEVS
   `fill_passwd()` patch — without the latter, root's home stays `/basic` and
   every key login is silently rejected (findings/02).
5. **serviceManager autostart.** `services/serviceList.json` +
   `services/re_sshd/` (uid 314 at boot) re-arms Dropbear via superwatch
   ~15 s into boot; verified across a cold reboot (findings/03).

## What was measured

| Claim | Evidence | Source |
| --- | --- | --- |
| Fingerprint constants (model/serial/FW/SoC/region/panel/UA) | verified | [findings/00](findings/00-fingerprint.md) |
| vowOS present; FaaS tree layout matches sibling | verified | [findings/01](findings/01-preflight.md) |
| fetcher write into `/APPS` + readback; sw2 placement | verified | [findings/01](findings/01-preflight.md) |
| Superwatch 83+82 land; postinst uid 0, CapEff full | verified | [findings/02](findings/02-root-ssh.md) |
| Key-only SSH on 8008 as root (aarch64 static Dropbear 2026.94) | verified | [findings/02](findings/02-root-ssh.md) |
| Boot persistence: re_sshd arms Dropbear ~45 s into a cold reboot | verified | [findings/03](findings/03-boot-persistence.md) |
| OTA freeze (`OTA_FREEZE` REJECT on `131.189.69.51`), re-armed per boot via `re_sshd` across a second cold reboot | verified | [findings/04](findings/04-ota-freeze.md) |
| Lane 1 launcher + MQTT pairing (owner's external server) | verified | owner report |
| `..` traversal outside `/APPS` | blocked (sibling-documented on Q0804; not re-measured) | [65U70QEVS finding 01](../../65U70QEVS/V0000.09.60I.Q0804/findings/01-recon-surface.md) |

## What this guide includes and leaves out

| Included | Left out |
| --- | --- |
| the fingerprint and firmware constants | working payloads |
| the chain at the architecture level + the fill_passwd trap | the exact install command sequence (tools/u7q) |
| the evidence for each claim | key material, tokens, certificates |
| the teardown path | vendor binaries |

The line falls where it does because the install sequence lives in
[tools/u7q/](../../../../tools/u7q/README.md) and the sibling guides; this
guide's value is the 55" board confirmation plus the build trap.

## Teardown

Persistence off: `cp services/serviceList.json.bak serviceList.json`,
`rm -rf services/re_sshd/`, reboot.
Full cleanup: superwatch `83` uninstall + remove `/APPS/.re_sshd`,
`/APPS/installer.ipk`, `/APPS/shell`, the preflight residuals
(`.alvidaa-write-test`, helper modules), then reboot.
An OTA update will also remove root (and may patch the gates).

## Open items

- Lane 3 native Home not attempted on this unit.
- Parental PIN / Ethernet / BT edges: untested (as on sibling).

## Cross-reference

- Related guides: [65U70QEVS / Q0804](../../65U70QEVS/V0000.09.60I.Q0804/README.md)
  · [100U7Q / Q0813](../../100U7Q/V0000.09.60I.Q0813/README.md) ·
  [55U67LEVS / Q0707](../../55U67LEVS/V0000.09.60A.Q0707/README.md)
- Method catalogue: [EXPLOITS.md](https://github.com/carteakey/alvidaa/blob/main/docs/research/EXPLOITS.md)
- Publication policy: [DISCLOSURE.md](https://github.com/carteakey/alvidaa/blob/main/docs/DISCLOSURE.md)