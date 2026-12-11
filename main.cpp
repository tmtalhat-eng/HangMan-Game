#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <fstream>
#include <algorithm>
#include <limits>

using namespace std;

const int MAX_WRONG = 6;

void drawHangman(int wrong)
{
    const string stages[] = {
        "  +---+\n  |   |\n      |\n      |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n      |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n  |   |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|   |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n /    |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n / \\  |\n      |\n=========\n"
    };

    cout << stages[wrong] << '\n';
}

int loadHighScore()
{
    ifstream file("hangman_score.txt");
    int score = 0;
    if (file.is_open())
        file >> score;
    return score;
}

void saveHighScore(int score)
{
    ofstream file("hangman_score.txt");
    if (file.is_open())
        file << score;
}

int chooseDifficulty()
{
    int choice;
    cout << "\nChoose difficulty:\n";
    cout << "1. Easy   (8 wrong attempts)\n";
    cout << "2. Medium (6 wrong attempts)\n";
    cout << "3. Hard   (4 wrong attempts)\n";
    cout << "Enter choice: ";

    while (!(cin >> choice) || choice < 1 || choice > 3)
    {
        cout << "Invalid choice. Enter 1, 2, or 3: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

int getMaxWrong(int difficulty)
{
    if (difficulty == 1) return 8;
    if (difficulty == 3) return 4;
    return 6;
}

string chooseWord(string &category, string &hint)
{
    vector<string> categories = {"Animals", "Programming", "Countries"};
    int selected = rand() % categories.size();
    category = categories[selected];

    vector<string> words;
    vector<string> hints;

    if (selected == 0)
    {
        words = {"elephant", "kangaroo", "dolphin", "penguin", "giraffe"};
        hints = {"A very large land animal", "An animal that hops", "An intelligent sea mammal",
                 "A flightless bird", "An animal with a very long neck"};
    }
    else if (selected == 1)
    {
        words = {"compiler", "variable", "function", "keyboard", "algorithm"};
        hints = {"Translates source code", "Stores a value in programming", "A reusable block of code",
                 "An input device", "A step-by-step problem-solving method"};
    }
    else
    {
        words = {"bangladesh", "japan", "brazil", "canada", "australia"};
        hints = {"A country in South Asia", "An island country in East Asia", "A country in South America",
                 "A country known for maple leaves", "A country and continent"};
    }

    int index = rand() % words.size();
    hint = hints[index];
    return words[index];
}

bool alreadyGuessed(const vector<char> &guessed, char letter)
{
    return find(guessed.begin(), guessed.end(), letter) != guessed.end();
}

int calculateScore(int wrong, int maxWrong, int difficulty)
{
    int base = difficulty == 3 ? 150 : (difficulty == 2 ? 100 : 70);
    return max(10, base - wrong * 10 + (maxWrong - wrong) * 5);
}

void playGame(int &totalScore, int &highScore)
{
    string category, hint;
    string secretWord = chooseWord(category, hint);
    vector<char> guessedLetters;
    int wrong = 0;
    int maxWrong = chooseDifficulty();

    if (maxWrong == 1) maxWrong = 8;
    else if (maxWrong == 2) maxWrong = 6;
    else maxWrong = 4;

    cout << "\nCategory: " << category << '\n';
    cout << "Hint: " << hint << "\n\n";

    while (wrong < maxWrong)
    {
        drawHangman(min(wrong, MAX_WRONG));

        cout << "Word: ";
        bool completed = true;
        for (char c : secretWord)
        {
            if (alreadyGuessed(guessedLetters, c))
                cout << c << ' ';
            else
            {
                cout << "_ ";
                completed = false;
            }
        }

        cout << "\nGuessed letters: ";
        if (guessedLetters.empty()) cout << "None";
        else
            for (char c : guessedLetters) cout << c << ' ';

        cout << "\nAttempts remaining: " << maxWrong - wrong << '\n';

        if (completed)
        {
            int earned = calculateScore(wrong, maxWrong, maxWrong == 8 ? 1 : (maxWrong == 4 ? 3 : 2));
            cout << "\nCongratulations! You guessed the word: " << secretWord << '\n';
            cout << "You earned " << earned << " points!\n";
            totalScore += earned;

            if (totalScore > highScore)
            {
                highScore = totalScore;
                saveHighScore(highScore);
                cout << "New high score!\n";
            }
            return;
        }

        cout << "Enter a letter (A-Z): ";
        string input;
        getline(cin, input);

        if (input.length() != 1 || !isalpha(static_cast<unsigned char>(input[0])))
        {
            cout << "Please enter exactly one alphabet letter.\n";
            continue;
        }

        char guess = static_cast<char>(tolower(static_cast<unsigned char>(input[0])));

        if (alreadyGuessed(guessedLetters, guess))
        {
            cout << "You already guessed '" << guess << "'. Try another letter.\n";
            continue;
        }

        guessedLetters.push_back(guess);

        if (secretWord.find(guess) != string::npos)
            cout << "Good guess! The letter is in the word.\n";
        else
        {
            cout << "Wrong guess!\n";
            wrong++;
        }
    }

    drawHangman(MAX_WRONG);
    cout << "\nGame over! The correct word was: " << secretWord << '\n';
    cout << "Better luck next time!\n";
}

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    int totalScore = 0;
    int highScore = loadHighScore();
    char playAgain = 'y';

    cout << "=====================================\n";
    cout << "          HANGMAN GAME\n";
    cout << "=====================================\n";
    cout << "Guess the hidden word one letter at a time.\n";
    cout << "Avoid wrong guesses or the hangman will be completed!\n";
    cout << "Saved High Score: " << highScore << "\n";

    do
    {
        playGame(totalScore, highScore);
        cout << "\nCurrent session score: " << totalScore << '\n';
        cout << "Do you want to play again? (Y/N): ";

        string answer;
        getline(cin, answer);
        if (answer.empty()) playAgain = 'n';
        else playAgain = static_cast<char>(tolower(static_cast<unsigned char>(answer[0])));

    } while (playAgain == 'y');

    cout << "\nThanks for playing Hangman!\n";
    cout << "Final session score: " << totalScore << '\n';
    cout << "High score: " << highScore << '\n';
    return 0;
}
