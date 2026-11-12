// Faery Tale Adventure - the Settings window (macOS)
//
// A native window with two tabs: Game (settings, empty for now) and Keys (every key the game
// uses). It opens from Settings... in the application menu, or with Cmd+comma, and closes with
// its close button or Cmd+W. The game keeps running behind it.

#pragma once

// adds Settings... to the application menu; call once the game's window exists
void settings_init(void);

// opens the window, or brings it to the front
void settings_show(void);
