#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <random>
#include <cstdlib>
using namespace std;

struct WordEntry {
    string word, hint, category;
};

const string SCORE_FILE = "high_scores.txt";

string getLine(string prompt) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) {
        cout << "\nInput ended. Goodbye!\n";
        exit(0);
    }
    size_t first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = line.find_last_not_of(" \t\r\n");
    return line.substr(first, last - first + 1);
}

string upper(string value) {
    for (char& ch : value)
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return value;
}

bool lettersOnly(string value) {
    if (value.empty()) return false;
    for (unsigned char ch : value)
        if (!isalpha(ch)) return false;
    return true;
}

int getInt(string prompt, int low, int high) {
    while (true) {
        string line = getLine(prompt);
        stringstream input(line);
        int number;
        char extra;
        if (input >> number && !(input >> extra) && number >= low && number <= high)
            return number;
        cout << "Invalid input. Enter a whole number from " << low << " to " << high << ".\n";
    }
}

string getName(string prompt) {
    while (true) {
        string name = getLine(prompt);
        if (!name.empty() && name.size() <= 30 && name.find('|') == string::npos)
            return name;
        cout << "Enter a name from 1 to 30 characters. Do not use |.\n";
    }
}

vector<WordEntry> getWords() {
    return {
        {"TIGER", "A large striped wild cat.", "Animals"},
        {"DOLPHIN", "A smart sea animal that breathes air.", "Animals"},
        {"PENGUIN", "A bird that cannot fly and swims well.", "Animals"},
        {"EAGLE", "A large bird of prey.", "Animals"},
        {"BASKETBALL", "A sport played by shooting a ball through a hoop.", "Sports"},
        {"SOCCER", "A sport mainly played by kicking a ball.", "Sports"},
        {"TENNIS", "A racket sport played over a net.", "Sports"},
        {"HOCKEY", "A sport played with sticks and a puck.", "Sports"},
        {"PIZZA", "A round food often topped with cheese.", "Food"},
        {"BURGER", "A sandwich often made with a patty.", "Food"},
        {"PANCAKE", "A flat breakfast food cooked in a pan.", "Food"},
        {"SUSHI", "A Japanese dish often made with rice.", "Food"},
        {"KEYBOARD", "A device used to type on a computer.", "Technology"},
        {"ROBOT", "A machine that can perform tasks.", "Technology"},
        {"INTERNET", "A worldwide network of connected computers.", "Technology"},
        {"SOFTWARE", "Programs and instructions used by a computer.", "Technology"}
    };
}

string chooseCategory() {
    cout << "\nWord categories\n1. Animals\n2. Sports\n3. Food\n4. Technology\n5. Random category\n";
    int choice = getInt("Choose a category (1-5): ", 1, 5);
    if (choice == 1) return "Animals";
    if (choice == 2) return "Sports";
    if (choice == 3) return "Food";
    if (choice == 4) return "Technology";
    return "Random";
}

int chooseDifficulty() {
    cout << "\nDifficulty\n1. Easy (8 wrong guesses)\n2. Medium (6 wrong guesses)\n3. Hard (4 wrong guesses)\n";
    return getInt("Choose difficulty (1-3): ", 1, 3);
}

int attemptsFor(int difficulty) {
    if (difficulty == 1) return 8;
    if (difficulty == 2) return 6;
    return 4;
}

WordEntry chooseWord(string category) {
    vector<WordEntry> all = getWords(), choices;
    for (const WordEntry& entry : all)
        if (category == "Random" || entry.category == category)
            choices.push_back(entry);

    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<int> pick(0, static_cast<int>(choices.size()) - 1);
    return choices[pick(generator)];
}

WordEntry getCustomWord() {
    WordEntry entry;
    while (true) {
        string word = upper(getLine("Enter a secret word (2-20 letters): "));
        if (lettersOnly(word) && word.size() >= 2 && word.size() <= 20) {
            entry.word = word;
            break;
        }
        cout << "Invalid word. Use 2-20 letters only.\n";
    }

    while (true) {
        entry.hint = getLine("Enter a hint (1-100 characters): ");
        if (!entry.hint.empty() && entry.hint.size() <= 100) break;
        cout << "Hint cannot be empty or longer than 100 characters.\n";
    }
    entry.category = "Custom";
    return entry;
}

void drawHangman(int wrong, int maximum) {
    int parts = wrong == 0 ? 0 : (wrong * 6 + maximum - 1) / maximum;
    cout << "\n  +---+\n  |   |\n  " << (parts >= 1 ? "O" : " ") << "   |\n";
    cout << " " << (parts >= 3 ? "/" : " ") << (parts >= 2 ? "|" : " ")
         << (parts >= 4 ? "\\" : " ") << "  |\n";
    cout << " " << (parts >= 5 ? "/" : " ") << " " << (parts >= 6 ? "\\" : " ") << "  |\n";
    cout << "      |\n  =========\n";
}

void showWord(string word, vector<bool> revealed) {
    cout << "\nWord: ";
    for (size_t i = 0; i < word.size(); ++i)
        cout << (revealed[i] ? word[i] : '_') << ' ';
    cout << "\n";
}

int calculateScore(int difficulty, int wrong, bool usedHint) {
    int base = difficulty == 1 ? 100 : difficulty == 2 ? 150 : 200;
    return max(10, base - wrong * 10 - (usedHint ? 30 : 0));
}

void saveHighScore(string player, int score, string word) {
    ofstream out(SCORE_FILE, ios::app);
    if (out) out << player << "|" << score << "|" << word << "\n";
    else cout << "Warning: Could not save the high score file.\n";
}

void displayHighScores() {
    ifstream in(SCORE_FILE);
    vector<pair<int, string>> scores;
    string line;
    cout << "\n========== HIGH SCORES ==========\n";
    while (getline(in, line)) {
        stringstream data(line);
        string name, scoreText, word, extra;
        int score;
        if (getline(data, name, '|') && getline(data, scoreText, '|') &&
            getline(data, word) && !getline(data, extra)) {
            stringstream number(scoreText);
            char leftover;
            if (number >> score && !(number >> leftover) && score >= 0 && !name.empty() && !word.empty())
                scores.push_back({score, name + " - " + to_string(score) + " points (" + word + ")"});
        }
    }
    sort(scores.rbegin(), scores.rend());
    if (scores.empty()) cout << "No saved high scores yet.\n";
    for (size_t i = 0; i < scores.size() && i < 10; ++i)
        cout << i + 1 << ". " << scores[i].second << "\n";
    cout << "=================================\n";
}

void playGame(string player, WordEntry entry, int difficulty) {
    int maximum = attemptsFor(difficulty), wrong = 0;
    bool usedHint = false, won = false;
    vector<bool> revealed(entry.word.size(), false);
    vector<bool> guessed(26, false);
    vector<string> guessedWords;

    cout << "\nCategory: " << entry.category << "\nYou have " << maximum << " incorrect guesses available.\n";

    while (wrong < maximum && !won) {
        drawHangman(wrong, maximum);
        showWord(entry.word, revealed);
        cout << "Incorrect guesses: " << wrong << "/" << maximum << "\nGuessed letters: ";
        for (int i = 0; i < 26; ++i)
            if (guessed[i]) cout << static_cast<char>('A' + i) << ' ';
        cout << "\n";

        string action = upper(getLine("Enter a letter, guess the whole word, or type HINT: "));
        if (action == "HINT") {
            if (usedHint) cout << "You already used your hint.\n";
            else {
                cout << "Hint: " << entry.hint << "\n";
                usedHint = true;
            }
            continue;
        }

        if (!lettersOnly(action)) {
            cout << "Invalid input. Use letters only.\n";
            continue;
        }

        if (action.size() == 1) {
            int index = action[0] - 'A';
            if (guessed[index]) {
                cout << "You already guessed that letter. Try another one.\n";
                continue;
            }
            guessed[index] = true;
            bool found = false;
            for (size_t i = 0; i < entry.word.size(); ++i) {
                if (entry.word[i] == action[0]) {
                    revealed[i] = true;
                    found = true;
                }
            }
            if (found) cout << "Correct guess!\n";
            else {
                ++wrong;
                cout << "Sorry, that letter is not in the word.\n";
            }
            won = all_of(revealed.begin(), revealed.end(), [](bool value) { return value; });
        } else {
            if (find(guessedWords.begin(), guessedWords.end(), action) != guessedWords.end()) {
                cout << "You already guessed that word. Try again.\n";
                continue;
            }
            guessedWords.push_back(action);
            if (action == entry.word) {
                fill(revealed.begin(), revealed.end(), true);
                won = true;
                cout << "Correct! You guessed the whole word!\n";
            } else {
                ++wrong;
                cout << "That is not the word. Try again.\n";
            }
        }
    }

    drawHangman(wrong, maximum);
    if (won) {
        showWord(entry.word, revealed);
        int score = calculateScore(difficulty, wrong, usedHint);
        cout << "\nYou won, " << player << "!\nYour score: " << score << " points.\n";
        saveHighScore(player, score, entry.word);
    } else {
        cout << "\nGame over, " << player << ". The word was " << entry.word << ".\n";
    }
}

void playSinglePlayer() {
    string player = getName("\nEnter your player name: ");
    string category = chooseCategory();
    int difficulty = chooseDifficulty();
    playGame(player, chooseWord(category), difficulty);
}

void playTwoPlayer() {
    cout << "\n========== TWO-PLAYER MODE ==========\n";

    string setter = getName("Enter the word setter's name: ");
    string guesser = getName("Enter the guessing player's name: ");

    cout << "\n" << guesser << ", please look away!\n";
    cout << setter << ", enter the secret word and hint.\n\n";

    WordEntry entry = getCustomWord();

    // Move the secret word and hint off the screen
    for (int i = 0; i < 100; ++i)
        cout << "\n";

    cout << "========== WORD READY ==========\n";
    cout << setter << " has entered the secret word and hint.\n";
    cout << guesser << ", you may look at the screen now.\n";
    cout << "Pass the computer to " << guesser << ".\n";
    cout << "Press Enter when ready.";

    string pause;
    if (!getline(cin, pause))
        exit(0);

    cout << "\nLet the guessing begin!\n";

    playGame(guesser, entry, chooseDifficulty());
}

void displayInstructions() {
    cout << "\n========== HOW TO PLAY ==========\n";
    cout << "Choose Single Player to guess a computer-selected word.\n";
    cout << "Choose Two Player to enter a custom word and hint.\n";
    cout << "Guess letters or try to guess the whole word.\n";
    cout << "Incorrect guesses add parts to the hangman drawing.\n";
    cout << "Type HINT to use your hint once. A hint costs 30 points.\n";
    cout << "Difficulty changes the number of incorrect guesses allowed.\n";
    cout << "Winning scores are saved in high_scores.txt.\n";
    cout << "=================================\n";
}

void displayMenu() {
    cout << "\n====================================\n";
    cout << "          HANGMAN CHALLENGE\n";
    cout << "====================================\n";
    cout << "1. Single Player\n2. Two Player (Custom Word)\n";
    cout << "3. Instructions\n4. High Scores\n5. Exit\n";
    cout << "====================================\n";
}

int main() {
    cout << "Welcome to Hangman Challenge!\n";
    int choice;
    do {
        displayMenu();
        choice = getInt("Enter your choice (1-5): ", 1, 5);
        switch (choice) {
            case 1: playSinglePlayer(); break;
            case 2: playTwoPlayer(); break;
            case 3: displayInstructions(); break;
            case 4: displayHighScores(); break;
            case 5: cout << "\nThank you for playing Hangman Challenge!\n"; break;
        }
    } while (choice != 5);
    return 0;
}
