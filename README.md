
# Haunted Mansion: The Secret of the Haunted Mansion

**A 2D Mystery Horror Detective Game Developed Using C and Raylib**

---

## 1. Project Overview

Haunted Mansion is a 2D mystery and horror-themed detective game developed using the C programming language and Raylib library.

The game takes place inside an old, mysterious mansion where the player explores different rooms, investigates objects, discovers hidden clues, and collects evidence to uncover the secrets of the mansion.

The project combines interactive 2D game development with practical implementation of data structures and algorithms, providing an engaging environment for problem-solving and exploration.

## 2. Objectives

- Develop an interactive 2D mystery-based game using C.
- Implement room exploration and player navigation.
- Introduce object interaction and clue investigation.
- Apply string-matching techniques to diary investigation.
- Integrate evidence collection into the gameplay.
- Demonstrate the practical application of programming concepts and algorithms.

## 3. Key Features

- **2D Game Environment:** A mystery-themed mansion with multiple rooms.
- **Player Navigation:** Keyboard-based movement and exploration.
- **Interactive Investigation:** Examine objects and discover hidden information.
- **Diary Investigation:** Search for secret keywords in diary entries.
- **Evidence Collection:** Collect and organize clues discovered during exploration.
- **Room Unlocking:** Access new areas through investigation and game progression.
- **Secret Archive:** Explore the hidden archive and uncover the mansion's secrets.

## 4. Algorithms Used

### Knuth-Morris-Pratt (KMP) Algorithm

The KMP string-matching algorithm is implemented to search for specific keywords within diary text.

It uses the Longest Prefix Suffix (LPS) array to improve pattern matching efficiency by avoiding unnecessary character comparisons.

This functionality connects algorithmic problem-solving with the game's diary investigation mechanism.

## 5. Technologies and Tools

| Technology | Purpose |
|---|---|
| C | Core programming language |
| Raylib | 2D graphics and game development |
| GCC | C compiler |
| MSYS2 UCRT64 | Development environment |
| Visual Studio Code | Source code editing |

## 6. Game Environments

The game includes the following areas:

1. Entrance Hall
2. Living Room
3. Bedroom
4. Kitchen
5. Secret Archive

Each environment contributes to the exploration and investigation experience.

## 7. Controls

| Key | Function |
|---|---|
| Arrow Keys | Move the player |
| E | Interact with objects |

## 8. Development Environment and Execution

### Requirements

- GCC Compiler
- Raylib Library
- MSYS2 UCRT64
- pkg-config

### Compilation

Open the MSYS2 UCRT64 terminal in the project directory and execute:

```bash
gcc main.c -o game.exe $(pkg-config --cflags --libs raylib)
```

### Run the Game

```bash
./game.exe
```

Ensure that all required game assets are available in their expected locations before running the executable.

## 9. Project Screenshots

Screenshots of the actual game environment, room exploration, diary investigation, and evidence collection are included to demonstrate the implemented functionalities.

## 10. Future Improvements

- Additional rooms and exploration environments.
- More interactive objects and investigation challenges.
- Improved visual effects and animations.
- Additional mystery-solving activities.
- Enhanced gameplay experience.

## 11. Project Information

**Project Name:** Haunted Mansion: The Secret of the Haunted Mansion

**Project Type:** 2D Mystery Horror Detective Game

**Programming Language:** C

**Graphics Library:** Raylib

**Department:** Computer Science and Engineering

**Institution:** Green University of Bangladesh

---

**Note:** This project was developed as an academic CSE lab project to demonstrate programming concepts, interactive game development, and the practical application of algorithms.
