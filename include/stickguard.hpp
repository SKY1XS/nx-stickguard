// StickGuard: stick drift filter for Nintendo Switch homebrew.
//
// Some replacement sticks (hall effect / TMR) report a large, jumpy offset
// after the console powers on, until the stick is pushed to the edge once.
// Measured at rest: one axis wanders between 0.27 and 0.80 and the other
// between 0.52 and 0.84, changing every frame and never settling.
// Centre-learning and dead-zone filters cannot handle that, because the stick
// is never still and the drift is larger than any sane dead zone.
//
// What drift never does is sit steadily near the edge. A real push does.
// So a direction only counts when the axis is pushed past `press` and stays
// there steadily (changing by less than `steady` per frame, same sign) for
// `hold_frames` frames in a row. It stays active until the axis drops under
// `release`.
//
// Header-only, no dependencies, C++17. Feed it raw axis values once per frame.
// License: MIT (see LICENSE).
#pragma once
#include <cmath>
#include <cstdint>

namespace stickguard {

struct Config {
    float press       = 0.88f;  // |axis| needed to start a push (0..1)
    float release     = 0.50f;  // |axis| below which an active push ends
    float steady      = 0.12f;  // max change per frame while confirming
    int   hold_frames = 5;      // frames of steady push needed (~83 ms at 60 fps)
};

class Axis {
public:
    // v: raw axis in -1..1. Returns v while the push is accepted, else 0.
    float Update(float v, const Config &c = Config{}) {
        const float m = std::fabs(v);
        if (active_) {
            if (m > c.release && (v > 0) == (last_ > 0)) { last_ = v; return v; }
            active_ = false; hold_ = 0; last_ = v;
            return 0.0f;
        }
        if (m > c.press) {
            if (hold_ > 0 && (v > 0) == (last_ > 0) && std::fabs(v - last_) < c.steady) hold_++;
            else hold_ = 1;
            last_ = v;
            if (hold_ >= c.hold_frames) { active_ = true; return v; }
            return 0.0f;
        }
        hold_ = 0; last_ = v;
        return 0.0f;
    }
    bool Active() const { return active_; }
    void Reset() { *this = Axis{}; }

private:
    bool  active_ = false;
    int   hold_   = 0;
    float last_   = 0.0f;
};

class Stick {
public:
    explicit Stick(Config c = Config{}) : cfg_(c) {}

    // Floats in -1..1.
    void Update(float &x, float &y) { x = ax_.Update(x, cfg_); y = ay_.Update(y, cfg_); }

    // Raw 16-bit values (SDL axes, or libnx HidAnalogStickState x/y).
    void Update(int32_t &x, int32_t &y) {
        float fx = x / 32767.0f, fy = y / 32767.0f;
        Update(fx, fy);
        x = (int32_t)std::lround(clamp1(fx) * 32767.0f);
        y = (int32_t)std::lround(clamp1(fy) * 32767.0f);
    }
    void Update(int16_t &x, int16_t &y) {
        int32_t ix = x, iy = y;
        Update(ix, iy);
        x = (int16_t)ix; y = (int16_t)iy;
    }

    bool Active() const { return ax_.Active() || ay_.Active(); }
    // Call after sleep / wake: drift can come back.
    void Reset() { ax_.Reset(); ay_.Reset(); }
    Config &config() { return cfg_; }

private:
    static float clamp1(float v) { return v < -1.0f ? -1.0f : (v > 1.0f ? 1.0f : v); }
    Config cfg_;
    Axis ax_, ay_;
};

} // namespace stickguard
