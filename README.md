# StickGuard NX

![version](https://img.shields.io/badge/version-1.0.1-white) ![license](https://img.shields.io/badge/license-MIT-lightgrey) ![header-only](https://img.shields.io/badge/C%2B%2B17-header--only-lightgrey)

**A stick drift filter for Nintendo Switch homebrew, made for hall-effect / TMR replacement sticks that drift after every power-on.**

Some replacement Joy-Con sticks report a big, jumpy offset after the console boots, and keep doing it until the stick is pushed to the edge once. Menus then scroll and jump on their own. Normal fixes don't work:

| Fix | Why it fails on this drift |
|---|---|
| Bigger dead zone | The drift reaches **84 %** of full scale. A dead zone that big makes the stick useless |
| Re-centre when idle | The stick is **never still**; the value changes every frame |
| "Rotate the stick to arm it" | It works, but the stick does nothing until you remember to rotate it |

StickGuard looks at what drift **never** does: sit steadily near the edge. A real push does exactly that.

> A direction counts only when the axis is past **88 %** and holds **steady** (< 0.12 change per frame, same sign) for **5 frames** (~83 ms). It stays active until the axis drops under **50 %**.

So drift is ignored, real pushes work straight away, and no circle or calibration is needed.

## Tested on real recorded data
`tests/` replays logs recorded from a console with drifting TMR sticks:

```
$ make test
drift-at-rest:          581 frames, 0 accepted  -> PASS
pushes-before-recentre: 7 full pushes, 7 accepted -> PASS
```
- **drift-at-rest**: 20 s after boot without touching anything; the right stick drifts between 27–80 % on one axis and 52–84 % on the other. Nothing gets through.
- **pushes-before-recentre**: full pushes in every direction straight after boot, before the drift cleared. Every one is accepted.

## Use it in your homebrew
Copy `include/stickguard.hpp` (header-only, no dependencies):

```cpp
#include "stickguard.hpp"

stickguard::Stick left, right;           // one per stick

// every frame, with raw values (int16/int32 -32767..32767, or floats -1..1)
HidAnalogStickState l = padGetStickPos(&pad, 0);
int32_t x = l.x, y = l.y;
left.Update(x, y);                       // x/y are now 0 unless it's a real push

// after sleep/wake (drift can come back)
left.Reset(); right.Reset();
```
Tune it with `stickguard::Config{ press, release, steady, hold_frames }`. There's a full libnx example in [`examples/libnx_example.cpp`](examples/libnx_example.cpp).

## ⬇️ Download & install (ready-made HOME menu)

| Package | What's inside | Get it |
|---|---|---|
| **XMB Remastered with StickGuard** | [sLaunch XMB Remastered](https://github.com/SKY1XS/slaunch-xmb-remastered) HOME menu with StickGuard on both sticks + panel fonts | [**xmb-remastered-stickguard.zip**](https://github.com/SKY1XS/nx-stickguard/releases/latest/download/xmb-remastered-stickguard.zip) |
| **Library only** | `stickguard.hpp` for your own homebrew | [include/stickguard.hpp](include/stickguard.hpp) |

**You need first:** Atmosphère 1.12.x and [sLaunch v2.5.3](https://github.com/etonedemid/slaunch/releases/tag/v2.5.3).

1. Back up `qlaunch-ext/menus/menu.dnro` on your SD card.
2. Unzip `xmb-remastered-stickguard.zip` to the **root of the SD card** (merge / overwrite).
3. In sLaunch set **Layout → XMB** and **PS3 style**, then **fully restart**.

```
SD card root
├── qlaunch-ext/menus/menu.dnro        ← XMB Remastered menu with StickGuard
└── slaunch/fonts/qs/Roboto-*.ttf      ← Quick Settings font
```
The source change is in [`patches/slaunch-xmb-remastered-stickguard.patch`](patches/slaunch-xmb-remastered-stickguard.patch) (apply it in the XMB Remastered repo with `git apply`).

## Limits (read this)
- StickGuard filters input **inside the program that uses it**. It doesn't change what games see. A system-wide version would need a sysmodule that hooks HID; that isn't done yet.
- Very light, partial tilts don't register as a press; you have to push near the edge. For menus that's what you want; it's not meant for analogue camera control.
- The real hardware fix for boot drift on GuliKit TMR sticks is calibrating in System Settings → Controllers and Sensors → Calibrate Control Sticks.

Details and the data behind the numbers: [docs/HOW-IT-WORKS.md](docs/HOW-IT-WORKS.md)

## License
MIT. See [LICENSE](LICENSE). The patch applies to sLaunch XMB Remastered (GPLv3); the built menu is GPLv3.
