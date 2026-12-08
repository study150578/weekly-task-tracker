# Weekly-Task-Tracker

A lightweight, zero-dependency weekly task tracker CLI written in C for Windows. It tracks tasks with unit targets, calculates overall completion percentage, and persists state in a local binary file (`week_state.bin`).

## Features

* **Fast terminal workflow:** Add tasks, increment partial progress, mark tasks done, and view completion status from the command line.
* **Unit-based tracking:** Each task has a `target_units` goal and `done_units` counter (clamped to never exceed the target).
* **Binary state persistence:** Saves `WeekStat` directly to `week_state.bin` after state-changing commands and loads it on startup.
* **Zero external dependencies:** Uses only standard C headers (`stdio.h`, `stdlib.h`, `string.h`).

## Build

Compile with `gcc` (MinGW / MSYS2 on Windows):

```powershell
gcc -Wall -Wextra -O2 wtkr.c -o wtkr.exe
