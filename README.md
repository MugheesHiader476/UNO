# UNO

A two-player UNO card game for the Windows console, written in C++.

![C++](https://img.shields.io/badge/C++-console-00599C?logo=cplusplus&logoColor=white)

## Features

- Full 108-card deck: shuffling, dealing and drawing.
- Card validation against the top of the discard pile, by colour or value.
- Special cards, including wild cards with a colour choice.
- "UNO" call check, with a penalty when a player forgets it.
- Coloured card display in the console.
- Win tracking: results are saved to `saved_game_result.txt` and shown from the menu.

## Build and run

The game uses `conio.h` and `windows.h`, so build it on Windows:

```bash
g++ UNO.cpp -o uno.exe   # MinGW
uno.exe
```

Or open `UNO.cpp` in Visual Studio and run it as a console application.
