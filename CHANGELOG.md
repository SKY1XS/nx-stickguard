# Changelog

## v1.0.0 (2026-11-30)
- Header-only `stickguard.hpp`: edge + steadiness filter (press 0.88, release 0.50, steady 0.12, 5 frames), per-axis hysteresis, int16/int32/float inputs, `Reset()` for wake.
- Replay test with recorded TMR drift logs (0 / 581 drift frames accepted, 7 / 7 real pushes accepted).
- libnx example.
- Patch + prebuilt sLaunch XMB+ v1.0.0 with StickGuard on both sticks.

### Development history
Earlier private versions tried arming after a stick rotation (worked, but the stick was dead until rotated) and centre learning with fast-push detection (failed: this drift never sits still). The edge + steadiness rule replaced both.
