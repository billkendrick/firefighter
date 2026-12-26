# Firefighter Fonts

Fonts (character sets / tile graphics) for "Firefighter", a twin-stick
firefighting action game for the Atari 8-bit.

## Credits
By Bill Kendrick <bill@newbreedsoftware.com>  
https://www.newbreedsoftware.com/firefighter/

Lowercase from *Standstill* by Damien Guard  
https://damieng.com/typography/zx-origins/standstill/

Documented 2023-09-25 - 2026-12-26

------------------------------------------------------------------------

This folder contains the charactersets -- a text font, and a two-frame
animated graphical tile set -- used by this game.  Please see the
[Development Docs](../DEVELOPMENT.md) for additional details on how
the graphics are displayed.

## Original -- 8×8 monochrome tiles & uppercase characters

Originally, the game used just two character sets, with a few shapes
that differed to provide two frames of animation (fire, water spray,
gas leaks, the exit sign, and workers).  (0.1-beta-1 through 0.1-beta-9)

![Screenshot of the font from 2024-01-18](screenshots/firetext-20250118.png)  
*One frame of the original character set, with 8×8 tile graphics and text font (from the earliest beta releases of the game).*

A single 8×8 monochrome character was used to draw the tiles.
Half of the character set represented uppercase alphabetic characters,
numbers, and other symbols.

## High-Resolution -- 8×16 monochrome tiles + 8×8 uppercase characters

Later, a larger set of tiles were created that allow for higher resolution
shapes in the game (8×16 pixels, rather than 8×8 pixels, while taking
up the same amount of space on a 20×11 map of tiles).  A simple PHP
script, [`shape_pbm_to_fnt.php`](../tools/old/shape_pbm_to_fnt.php), was
created that generates four full fonts based on the text font, and a bitmap
graphic.  (0.1-beta-10 & 0.1-beta-11)

![Screenshot of the high-resolution tile graphics from 2024-01-18](screenshots/firefite-hirez-font-20250118.png)  
*Both frames of high resolution (8×16) tile graphics (used in a few versions of the game).*

## Multi-color -- 8×16 multicolor tiles + 8×8 upper- and lowercase characters

Finally, a set of multicolor tiles were created that allow for both
higher resolution shapes (8×16 pixels), and multiple colors per tile (4
colors, rather than just 2).  This doubled the amount of space required
to display a 20×11 map of tiles (to 40\*11=440).  (Since 0.2-beta-1)

![Screenshot of the high-resolution multicolor tile graphics from 2026-12-26](screenshots/firefite-hirez-multicolor-font-20261226.png)  
*Both frames of high resolution (8×16) mulitcolor tile graphics, now used in the game.*

**Note:** To reduce the amount of work needed when altering static (non-animated)
tile shapes, a solid magenta color is used in the section containing
the second animation frame.  This tells the newer multi-color tile
graphics conversion tool, [`shape_ppm_to_fnt.php`](../tools/shape_ppm_to_fnt.php),
to repeat the shape from the first animation frame.

The tile graphics represent both objects and obstacles, as well as the player,
workers, fire, gas leaks, and water.  (See [shapes.h](../src/shapes.h).)

* 0 - Blank
* Pipes & valves:
  * 1 - Vertical pipe
  * 2 - Vertical pipe, damaged
  * 3 - Horizontal pipe
  * 4 - Horizontal pipe, damaged
  * 5 - Pipe connecting down to right
  * 6 - Pipe connecting down to left
  * 7 - Pipe connecting up to left
  * 8 - Pipe connecting up to right
  * 9 - Valve operator, open
  * 10 - Valve operator, closed
* 11 - Worker
* Gas leaks:
  * 12 - Gas leak, spraying right
  * 13 - Gas leak, spraying left
  * 14 - Gas leak, spraying down
  * 15 - Gas leak, spraying up
* Barrels & crates:
  * 16 - Barrel
  * 17 - Crate
  * 18 - Crate, damaged
* Firefighter
  * 19 - Firefighter, facing left
  * 20 - Firefighter, facing right
* 21 - Ax
* Fire
  * 22 - Fire, small
  * 23 - Fire, medium
  * 24 -  Fire, large
* Wall, Door, Exit:
  * 25 - Brick wall
  * 26 - Door
  * 27 - Exit sign, left half
  * 28 - Exit sign, right half
* 29, 30, 31 - Unused

The final 32 characters all represent the 8 directions the
water sprays can occur:

* Up (North):
  * 32 - Far left
  * 33 - Far center
  * 34 - Far right
  * 35 - Near
* Left (West):
  * 36 - Far top
  * 37 - Far middle
  * 38 - Far bottom
  * 39 - Near
* Down (South):
  * 40 - Near
  * 41 - Far left
  * 42 - Far center
  * 43 - Far right
* Right (East):
  * 44 - Near
  * 45 - Far top
  * 46 - Far center
  * 47 - Far bottom
* Right-Down (Southeast):
  * 48 - Near
  * 49 - Far top-right
  * 50 - Far center
  * 51 - Far bottom-left
* Left-down (Southwest):
  * 52 - Far top-left
  * 53 - Near
  * 54 - Far center
  * 55 - Far bottom-right
* Right-up (Northeast):
  * 56 - Far top-left
  * 57 - Far center
  * 58 - Near
  * 59 - Far bottom-right
* Left-up (Northwest):
  * 60 - Far center
  * 61 - Far top-right
  * 62 - Far bottom-left
  * 63 - Near

## Text Font

The numerals, punctuation, and uppercase characters are meant to
evoke the letters seen on the side of a firetruck in the US.

The lowercase characters, added when multicolor tiles were implemented
(and a separate text font character set was needed, since all 128 characters
were required for the tile shapes), are from the 8-bit font
[*Standstill*](https://damieng.com/typography/zx-origins/standstill/)
by Damien Guard.  (Freely available to be used in games, in exchange for a
mention in the credits section.)

![Screenshot of the text font from 2026-12-26](screenshots/firetext-20261226.png)  
*The full text font character set, now used in the game.*

This font is used on lines of text -- the top large line of text on the
title screen and in-game (uppercase only), and the smaller lines
of text on the title screen and status bar in-game (upper- and lowercase).

Five special characters are amongst them:

* `@` -- ✠ Maltese Cross (firefighter badge); used in the title
* `]` -- 🪓 ax; used in game to indicate you've collected the ax
* `^` -- 🔥 fire; used in game to represent how many workers have perished
* `_` -- ↵ carriage return; used when entering high score initials
* `◆` -- ⎹ vertical bar on the right; used to "cap" the left side of inverse-video text

The first 59 characters (ATASCII / ASCII space through `Z`) may be entered
as high score initials.

