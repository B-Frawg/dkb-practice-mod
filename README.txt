practone
==============================

For Donkey Kong Bananza, game build ID E25C90C1C136638885659FD55BF8A03B3403489D. Works on Lichii, Eglantine and a Switch 2 running kaiHEN.
On any other game version the mod does nothing.

The mod is a single file (subsdk0).

EMULATOR
	-In your emulator's game list, right-click Donkey Kong Bananza and choose "Open Mod Data Location"
	-Copy the "practone" folder from the zip's Emulator folder into the folder that opens

CONSOLE (kaiHEN on firmware 23.0.1)
Before you start:
  - Back up your DKB save if you have a way to (layer warps can leave odd states that autosave).
Install:
  1. Copy the "kaihen" folder from "Console (kaiHEN SD card)" to the root of the SD card, so the
     file ends up at
       sdmc:/kaihen/contents/040074A01BF12000/exefs/subsdk0
  2. Start kaiHEN, then DKB.
  3. After the first launch, open sdmc:/kaihen/layeredfs/status.txt. It names the folder kaiHEN
     uses for DKB. If it isn't 040074A01BF12000, move the exefs folder into the folder it names.
Check it's running: press L3 during gameplay. The mod menu should show up at the top of the
screen.
Turn it off: delete subsdk0, or create the file sdmc:/kaihen/layeredfs/disabled.

CONTROLS - click the right stick in and keep holding it (R3), then press:
  D-pad Left   save DK's position in the current slot (remembers which layer it was in)
  D-pad Right  load the current slot's position (only in the layer you saved in)
  A            reload the current slot's layer and put DK back at its position
               (enemies, objects and breakables reset; DK is placed about a second
               after the layer starts; works from any layer)
  D-pad Down   reset scene (reload the current layer from its start)
  D-pad Up     warp to the next layer (stops at the last one)
  Minus        warp to the previous layer (stops at the first one)
  ZR / ZL      next / previous save slot (5 slots). The slot number shows up at the top
               of the screen. You start on slot 1.

While R3 is held, the game doesn't see R3, the D-pad, A, L3, ZL, ZR or Minus.
If you tap R3 without using a combo, the game still gets the R3 press when you let go.

LEVITATE - tap L (no R3) to turn it on/off. Only works while "Levitate (tap L)" is on in
the mod menu, which it is by default. While it's on, DK floats, goes through walls and
can't be hit; turning it off drops him from there.
It only counts as a tap if you let go of L within a quarter of a second and don't press R
or ZL during it, so holding L to whistle and L+R to drum still work like normal. The game
still sees the L tap.

MOD MENU - press L3 (click the left stick in) during gameplay to open/close it. It shows
up in place of the quest text at the top of the screen, one page at a time:
  D-pad Up / Down     previous / next option
  D-pad Left / Right  previous / next page
  A                   turn the option on/off, or raise a skill's level
  Y                   lower a skill's level
  B                   close the menu (L3 closes it too)
The game doesn't see the D-pad, A, B or Y while the menu is open, and never sees L3
during gameplay.
Infinite page:
  Health             While it's on, DK's health refills right after he takes damage
  Bananza            While it's on, Bananergy stays full and the bar next to DK during a
                     Bananza stays full too, so a Bananza never runs out
  Balloons           While it's on, DK's balloon count never goes down, so losing all
                     his health doesn't use one up. If you have none when you turn it on,
                     you get 1
Elephant page:
  Infinite trunk     While it's on, chunks the Elephant Bananza fires go straight back
                     into its trunk, so once it has sucked something up it never runs out
  Infinite breath    While it's on, the purple breath meter under the crosshair doesn't
                     drain, so the Elephant Bananza can keep sucking in for as long as
                     you hold the button
Practice page:
  Levitate (tap L)   Starts on. Turns the tap-L levitate keybind on/off. Turning it off
                     while levitating drops DK
  Disc dupe trainer  While it's on, press X, Y, B or A, then R, and the result shows at
                     the top of the screen, like "Perfect X (17)" or "3 frames early Y
                     (9)". The number in brackets is how many frames apart the two
                     presses were. Perfect is:
                       X then R      17-18 frames
                       Y then R      12-13 frames
                       B or A then R 16-17 frames
                     Pressing the same button again restarts the count, other start
                     buttons are ignored until it finishes, and no R within 2 seconds
                     cancels it
  Freeze K. Rool     While it's on, King K. Rool stops moving and attacking in both of
                     his boss fights, so you can practice hitting him
  Infinite chunk jumps
                     Normally only the first chunk jump before DK lands gives him the
                     full boost. While this is on, every one does, so you can keep
                     pulling out chunks with the Elephant Bananza and chunk jumping
                     without landing. Turn on Infinite trunk too so the elephant doesn't
                     run out of chunks to pull out
Game page:
  Free shops         Starts on. While it's on, everything in Stuff Shops and Style Shops
                     costs 0. Things you buy stay bought after you turn it off
  No saving          While it's on, autosaves don't get written to your save. Quit with
                     it on and you go back to your last save from before you turned it
                     on. Turn it off and the next autosave saves normally
Display page:
  Freecam            Turning it on closes the menu and unhooks the camera from DK so you
                     can fly it around (controls below). DK ignores the controller while
                     it's on. Press B, or turn it off here, to put the camera back
  Speed display      While it's on, DK's speed shows at the top of the screen in place of
                     the quest text, like "Speed 14.2  Vert -3.1". Speed is his horizontal
                     speed (any direction along the ground), Vert is how fast he's going
                     up (positive) or down (negative), both in the game's units per
                     second. It updates about 10 times a second. The menu and short
                     messages cover it for a moment
  Death plane        While it's on, shows how close DK is to the areas that kill him
                     when he falls or goes out of bounds, like "Death: 23.5 below, 8.2
                     away". The first number is how far he'd fall straight down before
                     hitting one ("none" if there isn't one below him), the second is the
                     closest one in any direction (same units as the speed display). It
                     says "In a death area" when he's in one, and "No death areas here"
                     if the layer has none. Shows under the speed if both are on.
                     While freecam is on, it measures from the camera instead of DK and
                     starts with "Cam", so you can fly around and find exactly where the
                     death areas start: when it says "Cam In a death area", the camera is
                     inside one. It also draws red outlines around the nearest death
                     areas, so you can see their edges on screen
  Death plane fill   While it's on (and Death plane is on), the nearest death areas are
                     also filled in with see-through red, so you can see their whole shape.
                     Ground, walls and DK in front of a death area hide the fill
  Invisible walls    While it's on, draws the nearest invisible walls as yellow grids,
                     including the flat ones that keep DK on the path in 2D sections. A
                     few custom-shaped ones (in Lagoon, Tempest, Racing and Planet Core)
                     aren't drawn
  Input display      While it's on, shows a small controller in the bottom-left corner.
                     Buttons light up while they're held, the dots show where each stick
                     is pointing, and a stick's ring turns gold while it's clicked in
  A CPS              While it's on, shows how many times you've pressed A in the last
                     second (clicks per second), under the speed if that's on
  B CPS              The same for B. With both on, they share one line: "CPS: A 7  B 5"
  Boss HP            While it's on, shows the health of the boss you're fighting as a
                     number, like "Boss HP: 245 / 470". If the boss's health is split
                     into phases (like K. Rool's), it also shows the phase you're on and
                     what's left of it, like "Phase 2: 95 / 150". It says "no boss" when
                     no boss health bar is up. If a boss's exact numbers can't be read,
                     it shows a percentage instead
Travel page - warp straight to any layer:
  Up/Down picks a layer (the one you're in says "(here)"), A warps there and closes the
  menu. Same as warping with R3+Up/Minus, just without going through every layer in
  between. It uses the scenario picked on the Scenario page if that layer has one picked.
  Doesn't work in a sinkhole.
Scenario page - load a layer in a different part of the story:
  Scenario           Shows the scenario picked for the layer you're in. A/Y go through
                     the ones that layer has, like "Scenario: 3 Void chase", and back to
                     Auto (the game picks from your save, like normal). The game itself
                     doesn't change until the layer loads again
  Reload layer       Reloads the layer you're in from its start, using the scenario above
                     (same as R3+D-pad Down)
  Once a scenario is picked, every mod reload, warp or slot load into that layer uses it,
  until you set it back to Auto. Warps to other layers aren't affected. Layers with only
  one scenario say "only one here", and challenge stages don't have any. Emerald Rush
  scenarios aren't in the list.
  Some scenarios start story cutscenes or fights, and one you haven't reached yet in your
  save can load things in an odd state. The game also saves which scenario it loaded, so
  turn on No saving first if you don't want that kept.

Bananzas page - give yourself or take away any Bananza:
  Kong, Zebra, Ostrich, Elephant and Snake each show On if you have that Bananza and Off
  if you don't. Press A to switch it. Turning one on lets DK transform into it even if
  you haven't reached it in the story yet, and turning one off stops him from picking
  it. It changes your save data, so it's kept the next time the game autosaves unless
  No saving is on.

Skill pages (pages 9-15) - change any skill's level without spending Skill Points:
  1. Press L3 to open the mod menu.
  2. Press D-pad Right until the title says "DK skills" (page 9), or D-pad Left from
     page 1 to go straight to the last page. The skill pages are:
       DK skills        Health, Apple Juice, Melon Juice, Bananergy, Drumbeat,
                        Punch Power, Better Collecting, Better Sonar, Charge Slap,
                        Spin Jump
       Chunk skills     Jump Shot, Better Turf Surfing, Surf Surf
       Kong skills      Charge Punch, Fast Charge, Kong Armor, Golden Punch
       Zebra skills     Brake Blast, Charge Dash, Spin Slam, Spin Shot, Golden Dash
       Ostrich skills   Glide, Better Flutter, Egg Bomb, Golden Egg Bomb
       Elephant skills  Trunk Room, Better Inhaling, Stronger Lungs, Quick Storage,
                        Golden Vacuum
       Snake skills     Jump Burst, Better Glare, Better Charge Jump, Meteor Punch,
                        Golden Jump
  3. Skill pages show one skill at a time. Press D-pad Up/Down to go to the next/previous
     skill until you get to the one you want.
  4. Each line shows the skill's level now and its max, like "Health: Lv 3/7".
     Press A to raise it by 1 and Y to lower it by 1. Raising past the max goes back to
     0, and lowering below 0 goes to the max.
  5. Press B or L3 to close the menu.
  Lv 0 means you don't have the skill. Changing levels here doesn't spend or refund Skill
  Points, and the new levels get saved like normal unless No saving is on. Skills can't
  be changed in Emerald Rush.

MOD INFO
"DLC Info" in the pause menu is now "Mod Info". It shows the mod's version, credits and
links. Use D-pad Left / Right to flip through the pages.

WHILE LEVITATING (R3 not held):
  Left stick   move DK (relative to the camera, like normal)
  ZR / ZL      rise / sink
  R            hold to move faster
The game doesn't see ZR, ZL or R while levitating.

WHILE IN FREECAM:
  Left stick   move the camera (forward goes where it's pointing)
  Right stick  look around
  ZR / ZL      rise / sink
  R            hold to move faster
  Y            move the camera back to DK (where the normal camera would be)
  B            leave freecam
The game doesn't see any buttons or sticks while freecam is on, except + (pause). L3
still opens the mod menu and R3 combos still work.

MESSAGES
Short messages show up at the top of the screen for a moment: the slot number when you
change slots, "Saved to slot N" when you save, the disc dupe trainer's result, and
"Can't do that here" when something didn't work (for example, loading an empty slot, or
loading a position saved in a different layer). The mod doesn't use rumble.

LAYER ORDER (the game's own order; Up/Minus step through it and stop at the ends)
  Ingot Isle, Ingot Isle Cave-In, Lagoon, Hilltop, Canyon, The Divide, Freezer, Forest,
  The Junction, Resort, Tempest, Landfill, Racing, Radiance, Groove, Feast, Forbidden,
  Planet Core, Banandium Root Tower, then New Donk City and DK Island.
In a challenge stage, Up/Minus count from the layer that stage belongs to.
In a sinkhole, warps, resets and reloads don't work (the game can't leave a sinkhole early).
