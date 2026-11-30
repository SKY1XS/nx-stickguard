// Minimal libnx example: print filtered stick values.
// Build inside a normal libnx NRO template (devkitPro), add ../include to INCLUDES.
#include <switch.h>
#include <cstdio>
#include "stickguard.hpp"

int main() {
    consoleInit(nullptr);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    stickguard::Stick left, right;   // default config: press 0.88, release 0.50, 5 steady frames

    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus) break;

        HidAnalogStickState l = padGetStickPos(&pad, 0), r = padGetStickPos(&pad, 1);
        int32_t lx = l.x, ly = l.y, rx = r.x, ry = r.y;
        left.Update(lx, ly);
        right.Update(rx, ry);

        printf("\x1b[1;1Hraw L %6d %6d   R %6d %6d\n", l.x, l.y, r.x, r.y);
        printf("out L %6d %6d   R %6d %6d\n", lx, ly, rx, ry);
        printf("press + to exit\n");
        consoleUpdate(nullptr);
    }
    consoleExit(nullptr);
    return 0;
}
