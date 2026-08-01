# snake_game_c
A terminal-based Snake game written in C with dynamic memory allocation, random food generation, and toggleable obstacles.

The game runs in the terminal and includes the basic Snake mechanics together with a few extra features such as randomly generated food and obstacles that appear and disappear during the game.

## Features

- Move the snake using **W, A, S, D**
- Random food generation
- Snake grows after eating food
- Collision detection with:
  - Walls
  - Snake body
  - Obstacles
- Obstacles toggle (appear/disappear) every 10 moves
- Dynamic 2D game grid using dynamic memory allocation
- Final score is displayed when the game ends

## Technologies

- C
- Standard C Libraries
  - stdio.h
  - stdlib.h
  - stdbool.h
  - time.h

## How to Run

Compile the program:

```bash
gcc mygame.c -o snake_game
```

Run it:

```bash
./snake_game
```

On Windows:

```bash
snake_game.exe
```

## Controls

| Key | Action |
|-----|--------|
| W | Move Up |
| A | Move Left |
| S | Move Down |
| D | Move Right |

## Project Structure

```
snake_game/
│── mygame.c
└── README.md
```

## Notes

- Food is placed randomly on empty cells.
- The snake grows by 2 segments after eating food.
- Obstacles change their visibility every 10 moves.
- The game ends if the snake hits a wall, itself, or an obstacle.

## Author

Anara Yusifzada
