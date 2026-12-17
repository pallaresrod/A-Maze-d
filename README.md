# A-Maze-d

## About the project

**A-Maze-d** is an Epitech first-year project written in C. The objective is to guide a group of robots through a maze, from the entrance to the exit, in as few turns as possible.

`amazed` reads a maze description from **standard input**. The maze is a graph: **rooms** connected by **tunnels**. All robots start in the entrance room (`##start`). The program has to get every robot to the exit room (`##end`) in the smallest number of **laps** (turns).

The rules:

- On each lap, each robot can move **once**, through **one** tunnel.
- An intermediate room can hold **only one robot at a time**. The start and end rooms can hold any number of robots.
- A robot can only move into a room that is free.

To get robots out quickly, the program finds several routes from start to end and spreads the robots across them, so more than one robot moves at a time.

This project covers parsing standard input, building a graph with adjacency lists, and pathfinding.

## Building

```sh
make        # builds libmy, then the amazed binary
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

The project uses a small personal C library (`lib/my`, built as `libmy.a`), which the main Makefile compiles automatically.

## Usage

```sh
./amazed < labyrinth
```

The program takes no arguments. It reads the maze from standard input. It returns `0` on success and `84` on error.

## Input format

```text
3               <- number of robots
##start         <- the next room is the entrance
0 1 0           <- room: <name> <x> <y>
##end           <- the next room is the exit
1 13 0
2 5 0
# a comment     <- lines starting with '#' are comments
3 9 0
0-2             <- tunnel: <room>-<room>
2-3
3-1
```

| Line              | Meaning                                                  |
|-------------------|----------------------------------------------------------|
| First line        | Number of robots in the entrance                         |
| `name x y`        | A room with its name and its integer coordinates         |
| `name1-name2`     | A two-way tunnel between two rooms                       |
| `##start`         | Command: the next room is the entrance                   |
| `##end`           | Command: the next room is the exit                       |
| `#...`            | Comment (unknown `##` commands are also ignored)         |

Room names can be any string, not just numbers (for example `zdfg`, `256`, `qwerty`).

## Output format

The program first prints the maze it parsed, with a section header before each part, and then prints the moves, one line per lap:

```text
$> ./amazed < labyrinth
#number_of_robots
3
#rooms
##start
0 1 0
##end
1 13 0
2 5 0
3 9 0
#tunnels
0-2
2-3
3-1
#moves
P1-2
P1-3 P2-2
P1-1 P2-3 P3-2
P2-1 P3-3
P3-1
```

Each move is written `P<n>-<room>`: robot number `n` enters room `<room>`. In this example, all three robots reach the exit after **5 laps**.

## How it works

1. **Read and parse** (`src/amazed.c`, `src/linked_robots/`)
   The whole of standard input is read with `getline`, split into lines, and turned into a graph. Each room is a node in a linked list, and each room keeps its own list of links to neighbouring rooms (an adjacency list).

2. **Find paths** (`src/algorithm/algorithm.c`)
   A recursive depth-first search starts at the entrance and lists every simple path (a path that never visits the same room twice) that ends at the exit.

3. **Sort and pick paths** (`src/algorithm/sorting.c`, `src/algorithm/edit_paths.c`)
   The paths are put in start-to-end order and sorted from shortest to longest. The program then goes through them in that order and keeps a path only if it does not clash with a path it has already kept, so that robots on different paths get in each other's way as little as possible.

4. **Move the robots** (`src/robots_movement/`)
   Robots are shared out among the kept paths in turn. On each lap, the robots that have made the most progress move first. A robot moves forward only if its next room is free (or is the exit). The lap's moves are printed on one line, and this repeats until no robot can move.

## Project structure

```text
.
├── Makefile
├── include/
│   ├── amazed.h            # data structures (rooms, links, paths, robots) and prototypes
│   └── lib/                # headers of libmy (copied from lib/my/include at build time)
├── lib/my/                 # personal C library (string, io, math, core helpers)
├── src/
│   ├── main.c              # entry point: parse → find paths → move robots
│   ├── amazed.c            # reads stdin, checks the input, frees everything
│   ├── linked_robots/        # builds rooms and tunnels from the input lines
│   ├── algorithm/          # path search, sorting, path filtering, memory handling
│   └── robots_movement/    # gives robots their paths, simulates laps, prints the output
└── input                   # sample maze
```

## Developers
Project done by:
- Pol Cortadellas [(@polcortadellas)](https://github.com/polcortadellas)
- Ana Pallarés [(@pallaresrod)](https://github.com/pallaresrod)
