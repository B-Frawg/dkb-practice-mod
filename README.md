# Practone: A DKB Practice Mod

This mod is for Donkey Kong Bananza, game build ID E25C90C1C136638885659FD55BF8A03B3403489D. Works on Lichii, Eglantine and a Switch 2 running kaiHEN.
On any other game version the mod does nothing.

The mod is a single file (subsdk0).

## Emulator
1. In your emulator's game list, right-click Donkey Kong Bananza and choose "Open Mod Data Location".
2. Copy the "practone" folder from the zip's Emulator folder into the folder that opens.

## Console (kaiHEN on firmware 23.0.1)
Before you start:
	1. Back up your DKB save if you have a way to (layer warps can leave odd states that autosave).
Install:
  1. Copy the "kaihen" folder from "Console (kaiHEN SD card)" to the root of the SD card, so the
     file ends up at
       sdmc:/kaihen/contents/040074A01BF12000/exefs/subsdk0
  2. Start kaiHEN, then DKB.
  3. After the first launch, open sdmc:/kaihen/layeredfs/status.txt. It names the folder kaiHEN
     uses for DKB. If it isn't 040074A01BF12000, move the exefs folder into the folder it names.
Check it's running: hold R3 during gameplay. The game's rumble should go quiet, and R3+Right
(before saving anything) should give two buzzes.
Turn it off: delete subsdk0, or create the file sdmc:/kaihen/layeredfs/disabled.

## Controls 
First, click the right stick in and keep holding it (R3), then press:


| Button | Action |
| --- | --- |
| D-pad Left | save DK's position in the current slot (remembers which layer it was in) |
| D-pad Right | load the current slot's position (only in the layer you saved in) |
| A | reload the current slot's layer and put DK back at its position (enemies, objects and breakables reset; DK is placed about a second after the layer starts; works from any layer) |
| X | Activate levitation |
| D-pad Down | reset scene (reload the current layer from its start) |
| D-pad Up | warp to the next layer (two buzzes if you're already at the last one) |
| Minus | warp to the previous layer (two buzzes if you're already at the first one) |
| L | fill Bananergy to full (also tops it up during a Bananza) |
| ZR / ZL | next / previous save slot (5 slots). The controller buzzes once per slot number: 3 short buzzes = slot 3. You start on slot 1. |

While R3 is held, the game doesn't see R3, the D-pad, A, L, ZL, ZR or Minus.
If you tap R3 without using a combo, the game still gets the R3 press when you let go.

## Rumble
One long buzz = the action worked. Two buzzes = it didn't (for example, loading an empty
slot, or loading a position saved in a different layer). The game's own rumble is muted
while R3 is held.

## Layer Order
The game's own order; Up/Minus step through it and stop at the ends. Layer order is as follows:

  Ingot Isle, Ingot Isle Cave-In, Lagoon, Hilltop, Canyon, The Divide, Freezer, Forest,
  The Junction, Resort, Tempest, Landfill, Racing, Radiance, Groove, Feast, Forbidden,
  Planet Core, Banandium Root Tower, then New Donk City and DK Island.

In a challenge stage, Up/Minus count from the layer that stage belongs to.
