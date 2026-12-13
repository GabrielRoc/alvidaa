# 55U70QEVS / V0000.09.60I.Q0804 — preflight verified, root not attempted (MTK9655, EU_A/PRT)

**Status:** 2026-12-13, owner's own unit. Lane 1 launcher working. The root
chain's primitives (vowOS bridge, fetcher write into `/APPS`, superwatch
socket liveness) verified read-only / benign on-device. The chain itself was
**not armed**; root remains untested on this unit.

> **Applies to `55U70QEVS` (serial type `55U7QE`; SSDP stub modelName
> `55U7QE`) running `V0000.09.60I.Q0804`, MediaTek MTK9655 with aarch64
> native userland, VIDAA U09.60, region `EU_A` country `PRT`.** The same
> firmware string is documented root-achieved on the 65-inch sibling
> [65U70QEVS](../../65U70QEVS/V0000.09.60I.Q0804/README.md); this guide claims
> only the primitives verified on this unit on 2026-12-13, not the landing.

> **Contributed by the unit owner (own device, own LAN).** The probe pages
> were reconstructed from the sibling model's findings, because the one-off
> probe HTML of those sessions is intentionally not committed (PR policy:
> docs + JSON only).

## What the chain rests on

Architecture-level properties of this build, in dependency order. Same family
as the [100U7Q chain](../../100U7Q/V0000.09.60I.Q0813/README.md), confirmed on
this unit:

1. **`vowOS.service.syncExecute` + `hiutils` fileRead, jailed to `/APPS`.**
   The bridge surface is live (`WebSDK_*` absent on this build, as on the
   sibling); reads resolve under `/APPS`. `..` traversal is documented blocked
   on Q0804 (sibling finding 01); not re-measured on this unit.
2. **`basic/fetcher` FaaS with ungated `fetchFile`.** Arbitrary file writes as
   uid 314 to any absolute path under `/APPS` — verified on this unit with a
   marker file + readback.
3. **Superwatch UDS reachable from the FaaS context.** `/var/run/superwatch_socket`
   answers from uid 314 (group 616): a deliberately invalid command id returns
   the properly formatted `604` error, proving the daemon reads and validates
   frames. This is the step that failed with `rc -1` on 55U67LEVS/Q0707; it is
   green here.
4. **aarch64 native userland.** As on 65U70QEVS (unlike the 32-bit 100U7Q),
   any Dropbear for this board must be an aarch64 static binary.

## What was measured

| Claim | Evidence | Source |
| --- | --- | --- |
| Fingerprint: model 55U70QEVS, serial type 55U7QE, FW V0000.09.60I.Q0804, MTK9655, U09.60, EU_A/PRT, Chromium 111 aarch64 | verified | [findings/00](findings/00-fingerprint.md) |
| `vowOS.service.syncExecute` present; FaaS tree `pkgs/tv.vidaa.jsservice.basic/CHA/functions/fetch/` exists | verified | [findings/01](findings/01-preflight.md) |
| fetcher start (WS 9888) + `fetchFile` write into `/APPS` + readback exact match | verified | [findings/01](findings/01-preflight.md) |
| `sw2.js` placed into the FaaS fetch dir (chain step 2) | verified | [findings/01](findings/01-preflight.md) |
| Superwatch socket alive: invalid id `999:999:999` → formatted `604` | verified | [findings/01](findings/01-preflight.md) |
| Lane 1 launcher working (owner's external server, MQTT 36669 pairing) | verified | owner report, 2026-12-13 |
| Superwatch `83`+`82` install lands; `postinst` runs as uid 0; SSH on 8008 | untested | not armed on this unit |
| Boot persistence behavior of this board | untested | not armed on this unit |

## What this guide includes and leaves out

| Included | Left out |
| --- | --- |
| the fingerprint and firmware constants | working payloads |
| the chain at the architecture level | the exact install command sequence |
| the preflight measurements and their residual state | key material, tokens, certificates |
| the teardown path for the preflight residuals | vendor binaries |

The line falls where it does because this unit stopped at the primitives: the
install sequence lives in the sibling guides and [tools/u7q/](../../../../tools/u7q/README.md),
and nothing was armed here to describe.

## Teardown

Nothing was armed. Residual state from the preflight, all inside `/APPS`
(uid-314 user space):

- `/APPS/.alvidaa-write-test` — marker file (overwritable; no delete API used).
- `/APPS/pkgs/tv.vidaa.jsservice.basic/CHA/functions/fetch/sw2.js` — the
  chain's helper module, inert until triggered.

If the chain is armed in future: superwatch `83` uninstall plus the operator
checklist in the [100U7Q README](../../100U7Q/V0000.09.60I.Q0813/README.md#rollback)
(`83` removes package + data files, not every `postinst` side effect).

## Open items

- Arm the chain on this unit: needs an aarch64 static Dropbear build and the
  operator's SSH public key (`tools/u7q/scripts/make_installer.py`).
- Verify `83`+`82` land and `postinst` reaches uid 0 on this board.
- Determine boot persistence on the 55" board (sibling 65" is persistent via
  the `re_sshd` service; 100U7Q is not).

## Cross-reference

- Related guides: [65U70QEVS / Q0804](../../65U70QEVS/V0000.09.60I.Q0804/README.md)
  · [100U7Q / Q0813](../../100U7Q/V0000.09.60I.Q0813/README.md) ·
  [55U67LEVS / Q0707](../../55U67LEVS/V0000.09.60A.Q0707/README.md) (the documented superwatch failure point)
- Method catalogue: [EXPLOITS.md](https://github.com/carteakey/alvidaa/blob/main/docs/research/EXPLOITS.md)
- Publication policy: [DISCLOSURE.md](https://github.com/carteakey/alvidaa/blob/main/docs/DISCLOSURE.md)