# 🏰 Dungeon Explorer — Pointer-Based 2D Adventure

A C-based dungeon simulation that uses **pointer arithmetic** to generate, explore, and navigate a randomized 2D environment.  
The player moves through a grid-based dungeon filled with walls, paths, a start point, and an exit — all handled using raw memory access rather than traditional array indexing.

---

## Project Overview

**Dungeon Explorer** is a text-based game and simulation that emphasizes low-level memory control in C.  
It demonstrates how to use **pointer arithmetic** to manipulate 2D arrays stored in contiguous memory while building an interactive environment where a player can move around, encounter walls, and reach an exit.

Key focuses:
- Hands-on practice with **pointer arithmetic**
- Understanding **row-major memory layout**
- Safe player movement and **input-driven interaction**
- Procedural generation using **randomization**

---

## Build Instructions

gcc main.c dungeon.c -o dungeon-explorer

./dungeon-explorer