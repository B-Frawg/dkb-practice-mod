# Practone: A DKB Practice Mod

This mod is for Donkey Kong Bananza, game build ID E25C90C1C136638885659FD55BF8A03B3403489D. Works on Lichii, Eglantine and a Switch 2 running kaiHEN.
On any other game version the mod does nothing.

The mod is a single file (`subsdk0`).

## Emulator
1. In your emulator's game list, right-click Donkey Kong Bananza and choose "Open Mod Data Location".
2. Copy the "practone" folder from the zip's Emulator folder into the folder that opens.

## Console (kaiHEN on firmware 23.0.1)
**Before you start:**
1. Back up your DKB save if you have a way to (layer warps can leave odd states that autosave).

**Install:**
1. Copy the "kaihen" folder from "Console (kaiHEN SD card)" to the root of the SD card, so the file ends up at `sdmc:/kaihen/contents/040074A01BF12000/exefs/subsdk0`
2. Start kaiHEN, then DKB.
3. After the first launch, open `sdmc:/kaihen/layeredfs/status.txt`. It names the folder kaiHEN uses for DKB. If it isn't `040074A01BF12000`, move the exefs folder into the folder it names.

**Check it's running:** hold R3 during gameplay. The game's rumble should go quiet, and R3+Right (before saving anything) should give two buzzes.

**Turn it off:** delete `subsdk0`, or create the file `sdmc:/kaihen/layeredfs/disabled`.

## Controls
First, click the right stick in and keep holding it (R3), then press:

| Button | Action |
| --- | --- |
| D-pad Left | save DK's position in the current slot (remembers which layer it was in) |
| D-pad Right | load the current slot's position (only in the layer you saved in) |
| A | reload the current slot's layer and put DK back at its position (enemies, objects and breakables reset; DK is placed about a second after the layer starts; works from any layer) |
| D-pad Down | reset scene (reload the current layer from its start) |
| D-pad Up | warp to the next layer (two buzzes if you're already at the last one) |
| Minus | warp to the previous layer (two buzzes if you're already at the first one) |
| L | fill Bananergy to full (also tops it up during a Bananza) |
| L3 | open/close the mod menu (click the left stick in, see Mod Menu below) |
| ZR / ZL | next / previous save slot (5 slots). The controller buzzes once per slot number: 3 short buzzes = slot 3. You start on slot 1. |

While R3 is held, the game doesn't see R3, the D-pad, A, L, L3, ZL, ZR or Minus.
If you tap R3 without using a combo, the game still gets the R3 press when you let go.

## Mod Menu
Hold R3 and press L3. The menu shows up in place of the quest text at the top of the screen, one option at a time.

| Button | Action |
| --- | --- |
| D-pad Up / Down | previous / next option (Left / Right work too) |
| A | turn the option on/off (one long buzz = on, one short buzz = off) |
| B | close the menu (R3+L3 closes it too) |

The game doesn't see the D-pad, A or B while the menu is open.

| Option | What it does |
| --- | --- |
| Levitate | While it's on, DK floats, goes through walls and can't be hit; turning it off drops him from there |
| Infinite Health | While it's on, DK's health refills right after he takes damage |
| Infinite Bananza | While it's on, Bananergy stays full and the bar next to DK during a Bananza stays full too, so a Bananza never runs out |
| Free Shops | Defaulted on. While it's on, everything in Stuff Shops and Style Shops costs 0. Things you buy stay bought after you turn it off |
| Infinite Trunk | While it's on, chunks the Elephant Bananza fires go straight back into its trunk, so once it has sucked something up it never runs out |
| No Autosaving | While it's on, autosaves don't get written to your save. Quit with it on and you go back to your last save from before you turned it on. Turn it off and the next autosave saves normally |
| Disc Dupe Trainer | While it's on, press X then R: three medium buzzes = Perfect (17-18 frames apart), quick taps = early, long buzzes = late (one per frame off, up to 5). X again restarts the count; no R within 2 seconds cancels it |

## Mod Info
"DLC Info" in the pause menu is now "Mod Info". It shows the mod's version, credits and links. Use D-pad Left / Right to flip through the pages.

## While Levitating (R3 not held)
| Button | Action |
| --- | --- |
| Left stick | move DK (relative to the camera, like normal) |
| ZR / ZL | rise / sink |
| R | hold to move faster |

The game doesn't see ZR, ZL or R while levitating.

## Rumble
One long buzz = the action worked. Two buzzes = it didn't (for example, loading an empty slot, or loading a position saved in a different layer). The game's own rumble is muted while R3 is held.

## Layer Order
The game's own order. Up/Minus step through it and stop at the ends.

Ingot Isle, Ingot Isle Cave-In, Lagoon, Hilltop, Canyon, The Divide, Freezer, Forest, The Junction, Resort, Tempest, Landfill, Racing, Radiance, Groove, Feast, Forbidden, Planet Core, Banandium Root Tower, then New Donk City and DK Island.

In a challenge stage, Up/Minus count from the layer that stage belongs to.
