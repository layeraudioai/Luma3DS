// SPDX-License-Identifier: GPL-3.0-or-later
#include <3ds.h>
#include "screen_lab.hpp"

static void draw(gfxScreen_t screen,bool top,const r9::State& state) {
    u16 nativeWidth=0,nativeHeight=0;
    auto* fb=gfxGetFramebuffer(screen,GFX_LEFT,&nativeWidth,&nativeHeight);
    // libctru reports rotated framebuffer dimensions (240 x 400/320).
    if(nativeWidth!=240||nativeHeight!=(top?400:320)||!fb)return;
    r9::Surface s{fb,static_cast<size_t>(nativeWidth)*nativeHeight*3,nativeHeight,nativeWidth};
    r9::render(s,state,top);
}
int main() {
    // Own application buffers only. No existing browser, HOME or other
    // process is opened, retained, suspended, modified or rendered into.
    gfxInitDefault();
    gfxSet3D(false);
    gfxSetDoubleBuffering(GFX_TOP,true);
    gfxSetDoubleBuffering(GFX_BOTTOM,true);
    r9::State state;
    while(aptMainLoop()) {
        hidScanInput();
        const u32 keys=hidKeysDown();
        if(keys&KEY_START)break;
        if(keys&KEY_B)state.reset();
        if(keys&KEY_A)state.next();
        if(keys&KEY_X)state.paused=!state.paused;
        state.step();
        draw(GFX_TOP,true,state);
        draw(GFX_BOTTOM,false,state);
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }
    gfxExit();
    return 0;
}
