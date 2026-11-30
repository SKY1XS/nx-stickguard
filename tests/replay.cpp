// Replays recorded stick logs through StickGuard on the computer.
// Log format (one line per frame): ms lx ly rx ry flags   (axes -32767..32767)
//
//   c++ -std=c++17 -O2 -Iinclude tests/replay.cpp -o replay && ./replay
//
// drift-at-rest.log            : nobody touches the console; the right stick drifts.
//                                Expected: zero accepted frames.
// pushes-before-recentre.log   : full pushes in every direction right after boot,
//                                before the drift cleared. Expected: every push accepted.
#include "stickguard.hpp"
#include <cstdio>
#include <cstdlib>

struct Result { int frames = 0, accepted = 0, pushes = 0, pushes_accepted = 0; };

static Result Run(const char *path) {
    Result r;
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }
    stickguard::Stick l, rs;
    long ms; int lx, ly, rx, ry; char flags[16];
    bool in_push = false, push_ok = false;
    while (fscanf(f, "%ld %d %d %d %d %15s", &ms, &lx, &ly, &rx, &ry, flags) == 6) {
        r.frames++;
        int32_t a = lx, b = ly, c = rx, d = ry;
        l.Update(a, b); rs.Update(c, d);
        const bool accepted = a || b || c || d;
        if (accepted) r.accepted++;
        // A "push" = some raw axis at >= 95 % of full scale.
        const bool full = abs(lx) > 31000 || abs(ly) > 31000 || abs(rx) > 31000 || abs(ry) > 31000;
        if (full && !in_push) { in_push = true; push_ok = false; r.pushes++; }
        if (in_push && accepted) push_ok = true;
        if (!full && in_push) { in_push = false; if (push_ok) r.pushes_accepted++; }
    }
    if (in_push && push_ok) r.pushes_accepted++;
    fclose(f);
    return r;
}

int main() {
    int fail = 0;
    Result d = Run("tests/data/drift-at-rest.log");
    printf("drift-at-rest:          %d frames, %d accepted  -> %s\n", d.frames, d.accepted, d.accepted == 0 ? "PASS" : "FAIL");
    fail |= d.accepted != 0;
    Result p = Run("tests/data/pushes-before-recentre.log");
    printf("pushes-before-recentre: %d full pushes, %d accepted -> %s\n", p.pushes, p.pushes_accepted,
           (p.pushes > 0 && p.pushes_accepted == p.pushes) ? "PASS" : "FAIL");
    fail |= !(p.pushes > 0 && p.pushes_accepted == p.pushes);
    return fail;
}
