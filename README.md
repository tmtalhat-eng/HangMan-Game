# Hangman Game (C++)

A console-based Hangman game built with C++. The player guesses a hidden word one letter at a time while trying to avoid completing the hangman.

## Features

- Random word selection
- Three word categories: Animals, Programming, and Countries
- Three difficulty levels: Easy, Medium, and Hard
- A hint for every selected word
- Input validation (accepts one alphabet letter at a time)
- Duplicate-letter detection
- Score calculation
- Persistent high score saved in `hangman_score.txt`
- ASCII hangman drawing
- Option to play multiple rounds

## Requirements

- A C++ compiler (G++, MinGW, or an equivalent compiler)
- Visual Studio Code or another C++ IDE (optional)

## Project Structure

```text
Hangman-Game-CPP/
├── src/
│   └── main.cpp
├── .gitignore
└── README.md
```

## How to Compile and Run

### Windows (MinGW / G++)

Open a terminal in the project folder and run:

```bash
g++ -std=c++11 src/main.cpp -o HangmanGame.exe
.\HangmanGame.exe
```

### Linux / macOS

```bash
g++ -std=c++11 src/main.cpp -o HangmanGame
./HangmanGame
```

## How to Play

1. Start the program.
2. Select a difficulty level:
   - Easy: 8 incorrect guesses allowed
   - Medium: 6 incorrect guesses allowed
   - Hard: 4 incorrect guesses allowed
3. Read the category and hint.
4. Enter one letter from A to Z.
5. Correct guesses reveal the matching letters.
6. Incorrect guesses add a part to the hangman.
7. Guess the full word before attempts run out.
8. Choose whether to play another round.

## High Score

The game stores the highest score in `hangman_score.txt` in the program's current working directory. The file is created automatically when a new high score is saved.

## Concepts Used

- Functions
- Conditional statements and loops
- Strings and vectors
- Random number generation (`rand()` and `srand()`)
- File handling (`ifstream` and `ofstream`)
- Input validation
- Basic algorithms and searching

## Future Improvements

- Add more word categories and words
- Add two-player mode
- Load words from an external text file
- Add a graphical user interface
- Add player names and a leaderboard

## Author

**Md. Talha**

---

This project was created for learning and practicing C++ programming.
