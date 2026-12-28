![Battleship Simulator project banner](docs/project-banner.svg)

# Battleship Game (C++)

## Overview

Battleship is a console-based strategy game developed in C++. The project allows users to play either against the computer or against another player on the same machine. Players place ships on a 10×10 grid and take turns attacking coordinates to locate and destroy enemy ships.

The game includes score tracking, ship destruction detection, turn management, a persistent leaderboard, and a colored console interface for an enhanced user experience.

## Project screens

I placed five ships and played a turn against the computer. We each scored five points. The red X marks the hit on my ship.

**First turn**

[![Both players have five points. The computer hit the ship at row 8, column 0.](docs/screens/scores.webp)](docs/screens/scores.webp)

<details>
<summary>View main menu · ship placement</summary>

**Main menu**

[![Start a game, read the instructions or check the leaderboard.](docs/screens/menu.webp)](docs/screens/menu.webp)

**Ship placement**

[![Five ships are in position on the 10 × 10 board.](docs/screens/ships.webp)](docs/screens/ships.webp)

</details>

*This terminal capture uses a Linux adapter for Windows console colors, keyboard input and screen clearing.*

[Project page](https://muhammad-zaid-folio.workspace-620377.chatgpt.site/projects/battleship) · [More projects](https://muhammad-zaid-folio.workspace-620377.chatgpt.site/projects)

---

## Features

### Game Modes

* Player vs Computer
* Player vs Player

### Ship System

* Carrier (Size 5)
* Battleship (Size 4)
* Cruiser (Size 3)
* Submarine (Size 3)
* Destroyer (Size 2)

### Gameplay Features

* Manual ship placement
* Random ship generation for computer opponent
* Turn-based attack system
* Hit and miss detection
* Ship sinking detection
* Dynamic attack count system
* Real-time score tracking

### Leaderboard System

* Persistent score storage using file handling
* Automatic leaderboard sorting
* Top player rankings display

### User Interface

* Colored console output using Windows API
* Multiple board views
* Interactive menu system

---

## Technologies Used

* C++
* File Handling (ifstream / ofstream)
* Arrays
* Functions
* Windows Console API
* Random Number Generation
* Modular Programming

---

## Project Structure

```text
Battleship/
│
├── main.cpp
├── leaderboard.txt
└── README.md
```

---

## How to Compile

### Using g++

```bash
g++ main.cpp -o Battleship
```

### Run

```bash
Battleship.exe
```

---

## How to Play

1. Launch the game.
2. Enter your player name.
3. Choose:

   * Play vs Computer
   * Play vs Player
4. Place your ships on the board.
5. Enter attack coordinates during your turn.
6. Destroy enemy ships to reduce their available turns.
7. Continue until one player wins.

---

## Scoring System

| Action         | Points |
| -------------- | ------ |
| Successful Hit | +10    |
| Missed Attack  | -1     |

### Special Rule

Whenever a ship is completely destroyed:

* The opponent loses one attack turn.
* The game becomes more challenging as available attacks decrease.

---

## Leaderboard

Player scores are stored in:

```text
leaderboard.txt
```

The leaderboard automatically:

* Loads saved scores
* Sorts players by highest score
* Displays the top rankings

---

## Learning Outcomes

Through this project, I gained practical experience in:

* Game development using C++
* Algorithm design
* Console UI development
* File handling
* Data management
* Problem solving
* Software design and testing

---

## Future Improvements

* Object-Oriented Design (Classes)
* Smarter AI opponent
* Difficulty levels
* Network multiplayer
* Graphical User Interface (GUI)
* Save and load game state
* Sound effects and animations

---

## Author

Muhammad Zaid

A C++ developer passionate about software development, problem solving, and game programming.


---
[More projects](https://github.com/muhammadzaid-ses) · [LinkedIn](https://www.linkedin.com/in/muhammad-zaid-8396353a8)
