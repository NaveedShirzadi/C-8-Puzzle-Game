# 8 Puzzle Game (C)

A text based sliding tile puzzle written in C. The board is a 3 by 3 grid with eight numbered tiles and one empty space, and you slide tiles into the empty space using the keyboard.

## How to play

The empty space is shown as an underscore. The board starts shuffled using 1000 random legal moves, so it can always be solved.

Type a command and press Enter:

| Command | What it does |
|---|---|
| `u` | Slide the tile below the empty space up |
| `d` | Slide the tile above the empty space down |
| `l` | Slide the tile to the right of the empty space left |
| `r` | Slide the tile to the left of the empty space right |
| `s` | Show the board again |
| `q` | Quit |

If a move would go off the board, the game prints `illegal move`. Any other input prints `Unrecognized command`.

## Build and run

You need a C compiler such as gcc or clang.

```
gcc puzzle.c -o puzzle
./puzzle
```

## How the code is organized

Everything is in `puzzle.c`:

- `createboard` builds the grid with `malloc`, fills it with the numbers 0 to 8 (0 is the empty space), then shuffles it
- `randomize` makes random legal moves to mix up the board
- `move` slides a tile into the empty space if the move is legal, and returns whether it worked
- `displayboard` prints the grid
- `deallocateboard` frees the memory when the game ends
- `play` runs the loop that reads and handles commands

## Not done yet

- The game does not detect when the puzzle has been solved
- The board size is fixed at 3 in `main`, even though the functions accept any size
