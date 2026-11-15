# The Faery Tale Adventure — keys and how to play

The keys below are for this Mac port. They come from the game's own key tables (`letter_list` in
`fmain.c`, `sdl_to_ft_key` in `sdlsubs.c`) and were checked against the source code.

The game's Settings window (**⌘,**, Keys tab) is built from this file: each table's rows under
its heading (`utility/keys_table.awk` turns them into `keys_table.h` when the game is built). So a
key changed here is changed there too; the text between the tables is in this file only.

## Moving and fighting

| Key | What it does |
| --- | --- |
| Keypad 8 / 2 / 4 / 6 | Walk north / south / west / east |
| Keypad 7 / 9 / 1 / 3 | Walk diagonally |
| Left mouse button on the compass | Walk in that direction |
| Keypad 0 or 0, held | Fight: hold it and walk into an enemy |
| Right mouse button, held | Fight |

## Menus

The bar at the bottom of the screen holds the menus. Click a word with the left mouse button,
or use these shortcut keys.

### Items

| Key | What it does |
| --- | --- |
| I | List what you are carrying |
| T | Take the object you are next to |
| U | Open the Use menu |
| G | Give something to the person you are next to |
| — | Look: no key in this port; click **Look** in the menu |

### Talk

Stand next to someone first.

| Key | What it does |
| --- | --- |
| S | Say: talk to them |
| A | Ask them about things |
| Y | Yell: reaches people further away |

### Use

| Key | What it does |
| --- | --- |
| 1 | Dirk |
| 2 | Mace |
| 3 | Sword |
| 4 | Bow |
| 5 | Wand |
| 6 | Lasso |
| 7 | Shell |
| K | Key, for locked doors: then 1 to 6 for gold, green, blue, red, grey or white |

### Buy

Only next to a shopkeeper.

| Key | What it does |
| --- | --- |
| O | Food |
| R | Arrows |
| 8 | Vial |
| C | Mace |
| W | Sword |
| B | Bow |
| E | Totem |

### Magic

| Key | What it does |
| --- | --- |
| F1 | Stone |
| F2 | Jewel |
| F3 | Vial |
| F4 | Orb |
| F5 | Totem |
| F6 | Ring |
| F7 | Skull |

### Game

| Key | What it does |
| --- | --- |
| Space | Pause |
| M | Music on or off |
| F | Sound effects on or off |
| Q | Quit |
| L | Load a saved game |
| Save menu, then V | Save the game (open the Save menu with the mouse) |
| Save menu, then X | Leave the Save menu |

## Added by this port

| Key | What it does |
| --- | --- |
| ⌘, (Cmd+comma) | The Settings window: game settings and this list of keys |
| F10 (fn+F10 on a Mac keyboard) | Painted art on or off |
| F12 (fn+F12 on a Mac keyboard) | Smoothing filter on or off (on by default) |
| \` (backquote) | Save a screenshot into `logs/` |
| Ctrl+C or Ctrl+Esc | Quit at once |

## Game pad (buttons named as on an Xbox pad)

Any pad the Mac recognises works: an Xbox or PlayStation pad, for example. Buttons are named by
their place on the pad. The pad gives the game the same keys as the keyboard (`pad.c`).

| Control | What it does |
| --- | --- |
| PlayStation pad | A is Cross, B Circle, X Square, Y Triangle |
| Left stick | Walk, in eight directions; let go to stop |
| A or R2, held | Fight |
| B | Look |
| X | Take |
| Y | Say |
| Press the left stick (L3) | Ask |
| Press the right stick (R3) | Yell |
| L1 / R1 | The previous / next weapon you carry |
| Menu (Start) | Pause; skips the opening |
| View (Back) | List what you are carrying |

The d-pad, L2 and the right stick do nothing yet: they are kept for moving a highlight over the
menu bar, a magic wheel and a pause list (APPLE-TV.md, section 5). Until then, the other menu
commands need the keyboard or the mouse.

## Debug cheats left in the original code

These work while **Ctrl** is held. They were the author's testing aids, not part of the game.

| Keys | What it does |
| --- | --- |
| Ctrl+arrow keys | Jump a long way in that direction |
| Ctrl+F9 | Move time on (day to night) |
| Ctrl+F10 | Show map coordinates in the log |
| Ctrl+= | Show coordinates |
| Ctrl+B | Bring the swan, and the golden lasso to ride it |
| Ctrl+. | Add a few random items |
| Ctrl+R | Play the princess's rescue |
| Option (Alt), held | Time passes quickly |

## How to play

You guide three brothers, Julian, Phillip and Kevin, on a quest across the land of Holm to
recover the stolen Talisman from the Necromancer. You start as Julian in the village of Tambry.
If he dies, the next brother sets out in his place.

- **Talk to everyone.** People in villages and inns give the clues that tell you where to go
  next. Stand next to someone and press **S**.
- **Watch your stats.** The bottom line shows Bravery, Luck, Kindness, Vitality and Wealth.
  Vitality is your health; fighting and hunger wear it down.
- **Eat and rest.** Buy food in shops and eat it, and sleep (in a bed, for example) when you are
  tired, or your hero weakens.
- **Pick things up.** Press **T** next to objects: weapons, keys, gold and magic items all matter
  later.
- **Keys open doors.** Each locked door needs a key of the right colour.
- **The world is big.** It is far larger than it first looks; the original game came with a
  paper map.

## The original manual

The original 1987 manual and paper map are still under copyright, so their text is not
reproduced here. These describe the game and where the manual can be found:

- [Wikipedia: The Faery Tale Adventure](https://en.wikipedia.org/wiki/The_Faery_Tale_Adventure)
- [Amiga Game Database entry](https://agdb.abime.net/DBA1/FTA.html)
- [Aminet: a patch readme that mentions the paper map](https://morphos.aminet.net/game/patch/ftpatch.readme)
