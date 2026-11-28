# Sokoban: Freshie Survival

This is a 2D puzzle game written in C++ using SFML. Your goal is to push all the boxes onto the target spots to clear each level.

## Controls

Press W, A, S, D or the Arrow keys to move. Press R to restart the current level. Press Enter or Space to start or move to the next level. On the start screen, press keys 1 to 6 to pick a level, or press Esc to close the game.

## What Is in the Game

The game has six levels loaded from text files (`level1.txt` to `level6.txt`), where `#` means a wall, `@` is the player, `$` is a box, and `.` is a target spot. It counts your moves, warns you when a box gets stuck in a corner, shows floating balloons when you win, and plays music and sound effects.

## Folders Needed

Keep `Sokoban.cpp` with three folders: `levels` (for your six text maps), `images` (for all the PNG pictures), and `sounds` (for `push.wav`, `wall.wav`, `win.wav`, and `music.wav`).

## How to Run It

Install C++ and SFML, open `Sokoban.cpp` in your editor or IDE, link the SFML graphics and audio libraries, and run the code.
