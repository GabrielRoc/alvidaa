# Launcher and operational notes

## Deployment

- Lane 1: external server, no root.
- UGREEN DXP2800 NAS running Docker.
- Customized alvidaa v3.3 launcher and Python bridge.
- Native TV applications remain available.

## Owner-verified operation

- MQTT PIN pairing.
- Native application launching.
- HDMI input switching.
- Standby and reconnect.
- Automatic Home watcher.
- Temporary watcher pause to access stock VIDAA Home.
- Favorite/heart button returns to the custom launcher
  and reactivates the modified watcher.

## Cold-start observations

Two successful automatic cold recovery tests:

| Test | From MQTT connection | From first valid service response |
| --- | ---: | ---: |
| 1 | 45.68 s | 8.61 s |
| 2 | 50.37 s | 9.60 s |

The modified cold recovery and watcher implementation
passed 26 automated tests.

These results are not upstream performance benchmarks.
Cold boot without status notification was only simulated.
Slow network reconnect remains a documented limitation.

Root was not attempted.

The customization was developed with AI assistance.
No custom code or payloads are included in this report.
