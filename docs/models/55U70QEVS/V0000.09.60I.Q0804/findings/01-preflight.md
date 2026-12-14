# 01 — Preflight: chain primitives, nothing armed

**Date:** 2026-12-13
**Method:** one page pushed to the TV browser via the owner server's
`/api/open`, served from a separate LAN host. The probe page was
reconstructed from this firmware's sibling findings
([65U70QEVS findings 01–03](../../../65U70QEVS/V0000.09.60I.Q0804/findings/)),
because the original one-off probe HTML is intentionally not committed.
Wire formats copied from `tools/u7q/web/install.html` and `tools/u7q/faas/sw2.js`.

## Procedure (all steps benign)

1. `vowOS.service.syncExecute("hiutils", {api:"fileRead", …})` against the
   FaaS tree (read-only).
2. Start the fetcher: WS `wss://localhost:9888`, send
   `{"path":"phoenix://service/basic/fetcher","method":"start",…}`.
3. `fetchFile` a marker file from the LAN host into
   `/APPS/.alvidaa-write-test` (perm 420), read it back via `hiutils`.
4. `fetchFile` `sw2.js` into the FaaS fetch dir (chain step 2).
5. POST `https://localhost:9888/function/basic/fetch/sw2` with the deliberately
   **invalid** payload `{"list":["999:999:999"]}` — expects the formatted
   invalid-id error; arms nothing.

## Results

| Step | Result |
| --- | --- |
| vowOS | present |
| fileRead `…jsservice.basic/CHA/functions/fetch/` | EISDIR (dir exists, as on sibling) |
| fileRead `…fetch/fetchfile.js` | ret=true, 6133 bytes |
| fetcher start | sent |
| fetchFile marker write | `true "download finished"` |
| readback | byte-exact marker |
| fetchFile `sw2.js` | `true`, placed at the **basic** candidate path |
| superwatch invalid-id probe | `{"result":true,"out":[{"payload":"999:999:999",…,"text":"\x07\x00\x00\x00999:604",…}]}` |

## Interpretation

- Matches the sibling Q0804 findings line for line (bridge jail, fetcher write,
  sw2 placement, `604` superwatch reply).
- The `604` reply is the decisive gate: it proves `/var/run/superwatch_socket`
  is alive and that the FaaS uid 314 (group 616) may connect. On 55U67LEVS
  (Q0707) the equivalent install path answered `rc -1` and root failed; on this
  unit the socket behaves as on 65U70QEVS/100U7Q.
- Residual state (user space, inert): `/APPS/.alvidaa-write-test`,
  `/APPS/pkgs/tv.vidaa.jsservice.basic/CHA/functions/fetch/sw2.js`.
- **Not done:** superwatch `83`/`82`, IPK install, Dropbear, SSH. Root remains
  untested on this unit.