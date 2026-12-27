# R9 screen ownership lab
A reversible experiment for the browser applet multitasking project's
display modes. It is a separate diagnostic 3DSX, not an alternate browser,
LayeredFS patch, system module, or modified boot.firm. Nothing in this
directory is included in Luma's firmware build.

## Build and run
In a configured devkitPro 3DS shell (3ds-dev, devkitARM and libctru):

    cd experiments/r9-screen-lab
    make

Copy only r9-screen-lab.3dsx to sd:/3ds/r9-screen-lab/ and launch it from
the usual Homebrew Launcher. Keep the existing Luma boot.firm and LayeredFS
configuration unchanged. Remove the 3dsx to uninstall.

Controls:
- A: cycle Both -> Top only -> Bottom only -> Hidden -> Dual video -> Both.
- X: pause/resume the synthetic animation counter.
- B: reset.
- START: exit normally.

The turquoise moving bar represents a browser/video surface. Purple
APP MOCK represents a hypothetical second surface, NOT HOME Menu or a
running game. The progress bar moves even in Hidden mode while this
diagnostic is foreground, unless paused. GFX_TOP and GFX_BOTTOM display
distinct roles using the application's own buffers. Dual video mirrors
the synthetic animation, not a decoded MP4 or stereoscopic video.

## Report from hardware
1. Are the TOP/BOTTOM labels upright and the correct physical screens?
2. Do all five roles change on A? Does X pause and resume?
3. Do both counters continue moving in Hidden while still in the lab?
4. Does START return cleanly to the launcher? Does normal HOME/suspend
   behaviour remain intact? Do not expect the lab to run while suspended.

The test does not install a browser overlay, keep applets alive outside
their supported lifetime, access other processes, intercept game input,
patch OS services, read/write NAND, or bypass access controls. Real
concurrent applet support would require a supported cooperative lifecycle,
graphics/display and input ownership, bounded memory/audio resources and
normal cleanup; replacing resource files cannot supply that.

## Verification
On a regular C++17 host, run make host-test. The test covers all five role
mappings, wrapping, mock hidden-clock progress, pause/reset, orientation,
BGR byte order, bounds and guard bytes on both target buffer sizes.

Host test passed with warnings-as-errors. The devkitARM toolchain was
not available in the build environment, so the actual 3DSX build and
physical display behaviour are unverified. This is source only.
