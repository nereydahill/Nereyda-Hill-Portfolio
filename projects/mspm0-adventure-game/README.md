# Handheld Adventure Game (MSPM0G3507)

ECE 319K, Fall 2025. A Pokémon-inspired adventure game that runs bare-metal on a TI MSPM0G3507 (ARM Cortex-M0+) with an ST7735 160×128 LCD, buttons, and DAC audio.

- Three tile-map dungeons (grass, fire, ice) with their own enemies
- Player movement with a walking animation, turn-based battles, victory and game-over screens
- Main menu and settings screen with English / Spanish text
- Only redraws the tiles under a moving sprite, so the slow SPI display doesn't flicker
- Game loop runs on a 30 Hz timer interrupt; sound effects play through the DAC

| File | What it does |
|---|---|
| `Lab9Main.c` | Setup, main loop, timer interrupt |
| `GrassDungeon.c`, `FireDungeon.c`, `IceDungeon.c` | Maps, enemy placement, tile redraw |
| `Player.c`, `Sprite.c` | Movement, animation, drawing |
| `Battle.c` | Battle logic, win/lose, next dungeon |
| `Menu.c`, `StatusBar.c` | Menus, language setting, HUD |
| `Switch.c`, `Sound.c` | Button input, sound playback |

The course's driver library (`inc/`: LCD, clock, timer, UART, DAC drivers) and the sprite bitmap arrays aren't included, so this won't build by itself. It's here so you can read the code.
