# SnakeGame
Classic snake game that runs in terminal, build using C Programming to practice fundamentals of C

## Game Rules
1. Direction of snake is given using arrow keys or using 'w' for up, 'a' for left, 's' for down, 'd' for right
2. Games starts once initial direction is given
3. Snake grows as it eats the food (green dots)
4. It dies if it hits the border or its body
5. If all food is eaten without snake dying then you win the game
6. Each food counts for one score
7. Once a games in completed press, 'y' to continue or 'n' to end the game
8. After each game, Game Stats at right side shows total score, total wins, total games played

## Concepts used
1. Windows API-Sleep() to pause to program while running
2. ANSI escape sequence for changing cursor position as needed
3. _kbhit(), _getch() from <conio.h> for getting keyboard input while program is running
4. Struct arrays to store the coordinate positions of elements
5. rand() and srand() to generate random position coordinates
6. Pointers to access variables not in scope
7. Loops to run the game, do array operations like deleting, shifting, checking elements in array

## Requirments
1. Windows OS
2. GCC Compiler
3. Terminal supporting ANSI escape sequence

## Author
HEMANTH KUMAR K
