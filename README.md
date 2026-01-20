2048 – Qt implementation

This project is a graphical implementation of the classic 2048 game using Qt.
In the game, tiles with the same value are merged until the player-defined target number (usually 2048) is reached. 
The game includes a timer, a user interface with buttons, and the option to choose a seed value before starting the game.

The user interface is built on top of the provided course template.

Game functionality
- The player enters a seed value and a target number
- Movement using WASD keys
- The goal is to merge tiles with the same value
- After each move, the board generates a new value of 2 in a random tile
- The game ends when the target number is reached or when the board is full
- The game includes a timer
- “Reset game” starts a new game at any time

Running the project:
- Open the project in Qt Creator
- Select the Desktop Qt MinGW/GCC kit
- Click “Run”; the game will open in a separate window
