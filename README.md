# KaputMachen

Connect to `KaputMachen` and open http://4.3.2.1/ to choose a game.

## Kaputmachen

Use the **Aantal keer per glas** setting to choose 1–14 hits per ring; 1
fills a ring in one hit. Three hits light 5, 10, then 14 LEDs. Choose which
rings participate by tapping their numbers, keep at least one enabled, and
press **Begin!**. A short press spins among the enabled rings. Completed rings
stay lit until a spin lands on one. That ring clears and rotates a light around
itself until the next short press starts another round.

Hold the game button for at least one second and release to clear progress,
even during a spin. The ring selection and hit target survive a reboot.
Progress resets when starting a game or rebooting.

## Crash

Hold the game button to fill the meter from the bottom of ring 1 to the top
of ring 6. Each row fades from off to on during its 125 ms step. Release
before crashing to keep only completely filled rings in the secondary color.
Releasing before the first full ring scores zero.

At the start of each round, one draw in six allows a full meter. Otherwise,
the game chooses a crash point uniformly from rows 2–48. Reaching that row
ends the round. Previously completed rings stay in the secondary color, and
the failing ring rounds up to a full ring in red; later rings stay dark.
Reaching the top safely banks all six rings and starts their traveling-light
animation. Press again to start another round.

## Stack

Three adjacent circles move across the six rings. Press the game button to
freeze them as a layer; each next layer keeps only circles overlapping the
previous layer. Overlapping circles interleave primary and secondary colors
LED by LED to distinguish the two layers.
The group gets faster each round. After a placement, feedback waits for the
next button press. On a partial hit, matches stay split, missed moving
circles pulse red, and unmatched circles from the previous layer pulse
secondary; all others are off. A perfect hit flashes the secondary half of
each matched circle.
Press again to start the next round. If no circles overlap, the end display
keeps the previous layer primary, pulses the failed placement red, and turns
all other circles solid red. Press to restart. Holding the button for at least
one second and releasing also resets the game.

The app's **Stapel** settings control the starting step interval
(`stackStartInterval`, 100–1000 ms, default 300) and how much faster each round
gets (`stackSpeedIncrease`, 5–100%, default 20).

## Bak-off

Each player has a separate countdown, initially set to 2 minutes per player.
The six rings alternate primary and secondary colors. Press to randomly choose
which color starts; the rings spin to that color, then it flashes while the
other color stays dark. Press again to start its clock. When a player finishes
their drink, press to pause their clock and start the other player's. If a clock
runs out, the winner's remaining time stays solid in their color while the rest
of the board flickers. Hold the button for at least one second and release to
reset.

## Game settings

POST JSON to `/json/si`. Modes are Kaputmachen (0 for one hit per ring, 2 for
multiple hits), Bier Kwartier (1), Crash (3), Stack (4), and Bak-off (5). For
example,
`{"gamemode":2,"levels":3,"enabledSegments":37}` starts Kaputmachen with
three hits per ring and glasses 1, 3 and 6. The lowest bit represents glass 1.
Values from 1 to 63 are valid. Bier Kwartier and Crash always use all rings.
Bier Kwartier accepts `bierMinRoll` from 1 to 6. The selected number and all
higher numbers remain possible initial rolls. Lower numbers stay lit and are
skipped by the roll animation.
After the 15-minute timer ends, all LEDs pulse red until a long press stops the
alert.
Crash accepts `crashRoundUp` (default `true`) to round the failing ring up to
solid red. The **Alles of niets** option turns this off: reached rows stay
solid red while the unreached meter pulses red. `crashSixChance` is an integer
percentage from 0 to 100 (default 17). If a six is not hit, the crash row is
still chosen randomly.
Bak-off accepts `bakOffTime` in seconds from 30 to 900; it sets each player's
clock (default 120).

## OTA and recovery

For the first upgrade, connect to the existing hotspot and run
`pio run -e ota_build -t upload`. This rebuilds and embeds the interface and
needs no filesystem upload. Button recovery becomes available after this
upgrade.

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
g++ -std=c++17 -Itest/host -Isrc test/host/game.cpp src/gamemodes/KaputtMachen.cpp src/gamemodes/BierKwartier.cpp src/gamemodes/Crash.cpp src/gamemodes/BakOff.cpp -o /tmp/kap-game && /tmp/kap-game
g++ -std=c++17 -Itest/host -Isrc test/host/stack.cpp src/gamemodes/Stack.cpp -o /tmp/kap-stack && /tmp/kap-stack
g++ -std=c++17 -Itest/host -Isrc test/host/button.cpp src/Button.cpp -o /tmp/kap-button && /tmp/kap-button
```
