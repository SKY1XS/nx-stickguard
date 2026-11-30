# How StickGuard works

## The drift
Measured on a Mariko Switch with GuliKit TMR sticks, recording every frame for 20 s after power-on (`tests/data/`):

- **Left stick:** clean (reads 0).
- **Right stick at rest:**
  - x jumps between about **0.27 and 0.80** and y between **0.52 and 0.84** of full scale.
  - The value changes almost every frame; no two consecutive samples match for long.
  - After the stick is pushed fully to the edge **once**, the drift disappears and it reads exactly 0 from then on.

Ideas that were tried and failed on this data:
1. **Arm after a rotation.** It blocks drift, but the stick is dead until the user rotates it.
2. **Learn the resting centre whenever the stick is still, and accept only fast pushes away from it.** It fails because this stick is never still, so the centre is never learned, and the drift's sudden jumps look like fast pushes.

## The rule
For each axis, separately:

```
inactive:
  |v| > press (0.88)  and  same sign as last frame  and  |v - last| < steady (0.12)
      -> hold++ ; when hold reaches hold_frames (5) -> active
  otherwise hold = 0
active:
  stays active while |v| > release (0.50) and the sign doesn't flip
output = v while active, else 0
```

Why it separates drift from pushes:
- **Drift peaked at 0.84.** It never even reaches 0.88, and when it comes close it doesn't stay there steadily.
- **A real push to the edge reads 0.99–1.00** and is rock steady, so it's accepted after about 83 ms.
- **The release at 0.50** gives hysteresis, so a held push doesn't flicker on and off while you scroll.

## Tuning
| Field | Default | Raise it if… | Lower it if… |
|---|---|---|---|
| `press` | 0.88 | your drift reaches higher | your sticks can't reach the edge |
| `steady` | 0.12 | real pushes get rejected (noisy sticks) | drift slips through |
| `hold_frames` | 5 | drift slips through | pushes feel laggy |
| `release` | 0.50 | holds end too late | holds drop out while scrolling |

Record your own data: log raw values every frame (`ms lx ly rx ry flags`) and replay them with `tests/replay.cpp`.
