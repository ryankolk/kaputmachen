# KaputMachen

Connect to `KaputMachen` and open http://4.3.2.1/ to choose a game.

## Kaputt Machen

Tap the numbered glasses in either Kaputt Machen dialog to choose which
rings participate. Keep at least one enabled and press **Begin!**. A short
press spins among the enabled rings. Classic fills a ring in one hit.
**Levels** takes 1–14 hits per ring. Three hits light 5, 10, then 14 LEDs.
Completed rings stay lit until a spin lands on one. That ring then clears and
rotates a light around itself until the next short press starts another round.

Hold the game button for at least one second and release to clear progress,
even during a spin. Both modes share the enabled rings. The selection, mode
and level target survive a reboot. Progress resets when starting a game or
rebooting.

## Crash

Hold the game button to fill the meter from the bottom of ring 1 to the top
of ring 6. The first LED lights immediately, then another row lights every
125 ms. Release before crashing to keep only completely filled rings in the
secondary color. Releasing before the first full ring scores zero.

At the start of each round, one draw in six allows a full meter. Otherwise,
the game chooses a crash point uniformly from rows 2–48. Reaching that row
ends the round. Previously completed rings stay in the secondary color, and
the failing ring rounds up to a full ring in red; later rings stay dark.
Reaching the top safely banks all six rings automatically. Release and press
again to play another round.

## Game settings

POST JSON to `/json/si`. Modes are classic (0), Bier Kwartier (1), Levels
(2) and Crash (3). For example, `{"gamemode":2,"levels":3,"enabledSegments":37}`
starts Levels with glasses 1, 3 and 6. The lowest bit represents glass 1.
Values from 1 to 63 are valid. Crash and Bier Kwartier always use all rings.

## OTA and recovery

For the first upgrade, connect to the existing hotspot and run
`pio run -e ota -t upload`. This uses the bundled interface and needs no
filesystem upload. Button recovery becomes available after this upgrade.

The normally closed game button connects GPIO13 to ground when released.
Pressing it opens the contact and the internal pull-up reads HIGH.

Hold the button while powering on or resetting the board.
Release it when `KaputMachen-Recovery` appears, join that hotspot and run
the same upload command. Recovery skips game, web and preference startup.
Reset with the button released to exit without uploading. Seven consecutive
boots with less than a minute of uptime also trigger recovery.

Both hotspots use the existing password `12345678`. ArduinoOTA listens on
`4.3.2.1` port 8266 with no separate authentication. Anyone connected can
upload firmware. Use a trusted environment.

## Development

- `pio run -e ota_build` rebuilds the React interface and embeds it in firmware.
  It requires Node.js, npm and the local Vite sources in `interface/`.
- `pio run -e ota` and `pio run -e d1` use the checked-in compressed header.
- Run the host simulations from the project root.

```sh
g++ -std=c++17 -Itest/host -Isrc test/host/game.cpp src/gamemodes/KaputtMachen.cpp src/gamemodes/Crash.cpp -o /tmp/kap-game && /tmp/kap-game
g++ -std=c++17 -Itest/host -Isrc test/host/button.cpp src/Button.cpp -o /tmp/kap-button && /tmp/kap-button
```
