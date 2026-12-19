#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <stdio.h>
#include <string.h>

PSP_MODULE_INFO("BlockWorld ISO", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define W 9
#define H 9
static unsigned char world[H][W];
static int px = 4, py = 4, inventory = 0;
static unsigned int seed = 0x12345678;

static unsigned int rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static void new_world(void) {
    int x,y;
    for (y=0;y<H;y++) for (x=0;x<W;x++) {
        unsigned int r = rnd() % 100;
        world[y][x] = (r < 12) ? 2 : (r < 22 ? 3 : 1); /* stone, tree, grass */
    }
    world[py][px] = 1;
}
static void draw_world(void) {
    int y,x;
    pspDebugScreenSetTextColor(0xFFFFFFFF);
    pspDebugScreenPrintf("\n          BLOCK WORLD: ISO\n");
    pspDebugScreenPrintf("      X: move  O: place  []: mine\n");
    pspDebugScreenPrintf("      Blocks: %d\n\n", inventory);
    for (y=0;y<H;y++) {
        int indent = (H-y-1)*2;
        for (x=0;x<indent;x++) pspDebugScreenPrintf(" ");
        for (x=0;x<W;x++) {
            if (x==px && y==py) pspDebugScreenPrintf(" @ ");
            else if (world[y][x]==1) pspDebugScreenPrintf(" . ");
            else if (world[y][x]==2) pspDebugScreenPrintf(" # ");
            else pspDebugScreenPrintf(" T ");
            pspDebugScreenPrintf(" ");
        }
        pspDebugScreenPrintf("\n");
    }
    pspDebugScreenPrintf("\nD-pad: move   X: mine   O: place\nTriangle: new world   START: exit\n");
}
int main(void) {
    SceCtrlData pad, old;
    memset(&old,0,sizeof(old));
    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    new_world();
    for (;;) {
        sceCtrlReadBufferPositive(&pad,1);
        if ((pad.Buttons & PSP_CTRL_START) && !(old.Buttons & PSP_CTRL_START)) sceKernelExitGame();
        if ((pad.Buttons & PSP_CTRL_TRIANGLE) && !(old.Buttons & PSP_CTRL_TRIANGLE)) { px=4; py=4; new_world(); }
        if ((pad.Buttons & PSP_CTRL_UP) && !(old.Buttons & PSP_CTRL_UP) && py>0) py--;
        if ((pad.Buttons & PSP_CTRL_DOWN) && !(old.Buttons & PSP_CTRL_DOWN) && py<H-1) py++;
        if ((pad.Buttons & PSP_CTRL_LEFT) && !(old.Buttons & PSP_CTRL_LEFT) && px>0) px--;
        if ((pad.Buttons & PSP_CTRL_RIGHT) && !(old.Buttons & PSP_CTRL_RIGHT) && px<W-1) px++;
        if ((pad.Buttons & PSP_CTRL_CROSS) && !(old.Buttons & PSP_CTRL_CROSS)) {
            if (world[py][px] != 0) { world[py][px]=0; inventory++; }
        }
        if ((pad.Buttons & PSP_CTRL_CIRCLE) && !(old.Buttons & PSP_CTRL_CIRCLE) && inventory>0) {
            if (world[py][px]==0) { world[py][px]=1; inventory--; }
        }
        old=pad;
        pspDebugScreenClear();
        draw_world();
        sceKernelDelayThread(65000);
    }
    return 0;
}
