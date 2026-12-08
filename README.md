# Weekly-Task-Tracker

A lightweight, zero-dependency weekly task tracker CLI written in C for Windows. It tracks tasks with unit targets, calculates overall completion percentage, and persists state in a local binary file (`week_state.bin`).

## Features

* **Fast terminal workflow:** Add tasks, increment partial progress, mark tasks done, and view completion status from the command line.
* **Unit-based tracking:** Each task has a `target_units` goal and `done_units` counter (clamped to never exceed the target).
* **Binary state persistence:** Saves `WeekStat` directly to `week_state.bin` after state-changing commands and loads it on startup.
* **Zero external dependencies:** Uses only standard C headers (`stdio.h`, `stdlib.h`, `string.h`).

## Build

Compile with `gcc` (MinGW / MSYS2 on Windows):

# Powershell
gcc -Wall -Wextra -O2 task_cli.c -o wtkr.exe

## Commands
task_cli or task_cli ls — Show overall progress percentage and list all tasks ([x] or [ ], ID, title, and done/target).

task_cli add "<title>" [units] — Add a task with optional target units (defaults to 1).

task_cli inc <id> [step] — Increase done_units for task <id> by step (defaults to 1), clamped at target_units.

task_cli done <id> — Set done_units equal to target_units for task <id>.

# Usage Examples
PowerShell
.\task_cli.exe add "Read socket programming notes" 4
.\task_cli.exe add "Finish weekly revision"
.\task_cli.exe inc 1 2
.\task_cli.exe done 2
.\task_cli.exe ls
