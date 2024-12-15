# Welcome to My Mouse

## Task
The goal of this project is to find the shortest path through a labyrinth while avoiding obstacles. The program reads a map file, parses its contents, and uses the Breadth-First Search (BFS) algorithm to solve the maze.

The challenge lies in correctly handling the input format, validating the labyrinth, and implementing an efficient pathfinding algorithm that adheres to specific movement priorities (up > left > right > down).

## Description
This project tackles the problem of navigating through a labyrinth by:

Input Parsing:

Reading and validating a map file that specifies the labyrinth's dimensions and contents.
Ensuring the map has exactly one entry and one exit, with valid characters only.
Pathfinding:

Using the BFS algorithm to explore all possible paths and find the shortest one.
Marking the shortest path with a path character (e.g., o).
Output:

Printing the solved labyrinth with the path marked.
Reporting the total number of steps required.

## Installation
To compile and set up the project:

Clone this repository:

```
git clone <repository_url>
```

```
cd <repository_name>
```
Compile the program:

```
make
```

To clean up object files:

```
make clean
```

To recompile the program:

```
make re
```

## Usage
Run the program with a labyrinth map file as an argument:

```
./my_mouse <map_file>
```

Example:
Create a map file using the Ruby script:

```
./maze_generator.rb 10 10 '* o12' > 01.map
```

Run the program with the generated map:

```
./my_mouse 01.map
```

### The Core Team
Artem M. and Alessandro P.

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
