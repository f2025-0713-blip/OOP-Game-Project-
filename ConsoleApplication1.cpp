#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// ============================================================
//  BASE CLASS — Game (provided by instructor)
// ============================================================
class Game {
protected:
    string gameName;
    string gameDescription;

public:
    Game(string name, string desc)
        : gameName(name), gameDescription(desc) {
    }

    virtual void play() = 0;   // pure virtual

    string getName()        const { return gameName; }
    string getDescription() const { return gameDescription; }

    virtual ~Game() {}
};

// ============================================================
//  COMPOSITION CLASS — FuelGauge
// ============================================================
class FuelGauge {
private:
    int fuel;
    int maxFuel;

public:
    FuelGauge(int startFuel = 100) {
        maxFuel = 100;
        fuel = startFuel;
    }

    void drain(int amount) {
        fuel -= amount;
        if (fuel < 0) fuel = 0;
    }

    void refuel(int amount) {
        fuel += amount;
        if (fuel > maxFuel) fuel = maxFuel;
    }

    bool isEmpty() const { return fuel <= 0; }
    int  getFuel() const { return fuel; }

    // Prints ASCII bar like:  Fuel: [########..] 80%
    void display() const {
        int filled = fuel / 10;
        int empty = 10 - filled;
        cout << "  Fuel: [";
        for (int i = 0; i < filled; i++) cout << '#';
        for (int i = 0; i < empty; i++) cout << '.';
        cout << "]  " << fuel << "%\n";
    }
};

// ============================================================
//  DERIVED CLASS — TimeWarpMath  (inherits from Game)
// ============================================================
class TimeWarpMath : public Game {
private:

    // --- Composition ---
    FuelGauge gauge;

    // --- Game state ---
    int currentYear;
    int targetYear;
    int score;
    int questionsAnswered;
    int correctAnswers;

    // --- Leaderboard file ---
    static const string LEADERBOARD_FILE;

    // --- Difficulty based on distance to target ---
    int getDifficulty() const {
        int gap = targetYear - currentYear;
        if (gap > 150) return 1;   // easy
        if (gap > 60)  return 2;   // medium
        return 3;                  // hard
    }

    // --- Random operand scaled to difficulty ---
    int generateOperand(int difficulty) {
        switch (difficulty) {
        case 1: return rand() % 10 + 1;
        case 2: return rand() % 20 + 5;
        default: return rand() % 50 + 10;
        }
    }

    // --- Random operator unlocked by difficulty ---
    char generateOperator(int difficulty) {
        int r;
        switch (difficulty) {
        case 1:
            return (rand() % 2 == 0) ? '+' : '-';
        case 2:
            r = rand() % 3;
            if (r == 0) return '+';
            if (r == 1) return '-';
            return '*';
        default:
            r = rand() % 4;
            if (r == 0) return '+';
            if (r == 1) return '-';
            if (r == 2) return '*';
            return '/';
        }
    }

    // --- Compute correct answer ---
    int computeAnswer(int a, int b, char op) {
        switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        }
        return 0;
    }

    // --- HUD display ---
    void displayHUD() const {
        cout << "\n";
        cout << "  +------------------------------------------+\n";
        cout << "  |         <<  TIME WARP MATH  >>           |\n";
        cout << "  +------------------------------------------+\n";
        cout << "  | Target Year  : " << setw(4) << targetYear << "                       |\n";
        cout << "  | Current Year : " << setw(4) << currentYear << "   [";

        // Progress bar (20 chars)
        int total = targetYear - 1800;
        int progress = currentYear - 1800;
        int filled = (progress * 20) / total;
        for (int i = 0; i < filled; i++) cout << '=';
        for (int i = filled; i < 20; i++) cout << '.';
        cout << "] |\n";

        gauge.display();
        cout << "  | Score        : " << setw(4) << score << "                       |\n";
        cout << "  +------------------------------------------+\n";
    }

    // --- Welcome banner ---
    void displayBanner() const {
        cout << "\n";
        cout << "  ================================================\n";
        cout << "  |                                              |\n";
        cout << "  |      ** TIMEWARP MATH CHALLENGE **           |\n";
        cout << "  |                                              |\n";
        cout << "  |  Your time machine is stuck in year 1800.   |\n";
        cout << "  |  Solve math questions to generate fuel       |\n";
        cout << "  |  and jump forward through time!              |\n";
        cout << "  |                                              |\n";
        cout << "  |  Correct answer => jump forward in time      |\n";
        cout << "  |  Wrong  answer  => drift backwards + lose    |\n";
        cout << "  |                   fuel                       |\n";
        cout << "  |                                              |\n";
        cout << "  |  Reach year 2024 to WIN!                     |\n";
        cout << "  |  Fuel hits 0    => GAME OVER                 |\n";
        cout << "  |                                              |\n";
        cout << "  ================================================\n\n";
    }

    // --- Save best score to file ---
    void saveToLeaderboard() const {
        int bestScore = 0;
        ifstream inFile(LEADERBOARD_FILE.c_str());
        if (inFile.is_open()) {
            inFile >> bestScore;
            inFile.close();
        }
        if (score > bestScore) {
            ofstream outFile(LEADERBOARD_FILE.c_str());
            if (outFile.is_open()) {
                outFile << score << "\n";
                outFile.close();
                cout << "\n  [NEW HIGH SCORE saved!]\n";
            }
        }
    }

    // --- Read leaderboard from file ---
    void displayLeaderboard() const {
        ifstream inFile(LEADERBOARD_FILE.c_str());
        cout << "\n  --- LEADERBOARD ---\n";
        if (inFile.is_open()) {
            int best;
            inFile >> best;
            inFile.close();
            cout << "  Best Score Ever: " << best << "\n";
        }
        else {
            cout << "  No scores saved yet.\n";
        }
        cout << "  -------------------\n";
    }

public:

    // --- Constructor ---
    TimeWarpMath()
        : Game("TimeWarp Math",
            "Solve math equations to fuel your time machine!"),
        gauge(100),
        currentYear(1800),
        targetYear(2024),
        score(0),
        questionsAnswered(0),
        correctAnswers(0)
    {
    }

    // --- play() overrides base class (POLYMORPHISM) ---
    void play() override {

        // Reset state so game can be replayed
        currentYear = 1800;
        score = 0;
        questionsAnswered = 0;
        correctAnswers = 0;
        gauge = FuelGauge(100);

        displayBanner();
        displayLeaderboard();

        cout << "\n  Press ENTER to start...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // ---- Main game loop ----
        while (currentYear < targetYear && !gauge.isEmpty()) {

            displayHUD();

            // Generate question
            int  diff = getDifficulty();
            int  a = generateOperand(diff);
            char op = generateOperator(diff);
            int  b = generateOperand(diff);

            // Fix division: avoid zero and ensure clean result
            if (op == '/') {
                b = (b == 0) ? 1 : b;
                a = a * b;
            }
            // Fix subtraction: avoid negative result
            if (op == '-' && b > a) swap(a, b);

            int correctAns = computeAnswer(a, b, op);

            string diffLabel = (diff == 1) ? "EASY" :
                (diff == 2) ? "MEDIUM" : "HARD";

            cout << "\n  [" << diffLabel << "] Question "
                << (questionsAnswered + 1) << ":  "
                << a << " " << op << " " << b << " = ?\n";
            cout << "  Your answer: ";

            int userAns;
            while (!(cin >> userAns)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  Enter a number: ";
            }

            questionsAnswered++;
            int yearJump = 10 + (diff * 10);   // 20 / 30 / 40 years

            if (userAns == correctAns) {
                correctAnswers++;
                score += (diff * 10);
                currentYear += yearJump;
                if (currentYear > targetYear) currentYear = targetYear;
                gauge.refuel(10);
                cout << "\n  *** CORRECT!  +" << yearJump << " years jumped! ***\n";
            }
            else {
                cout << "  (Correct answer was: " << correctAns << ")\n";
                currentYear -= (yearJump / 2);
                if (currentYear < 1800) currentYear = 1800;
                gauge.drain(25);
                cout << "\n  XXX WRONG!  -" << (yearJump / 2) << " years drifted! XXX\n";
            }
        }

        // ---- End screen ----
        if (currentYear >= targetYear) {
            cout << "\n  ================================================\n";
            cout << "  |  *** YOU REACHED 2024! MISSION COMPLETE! *** |\n";
            cout << "  |  Questions : " << setw(3) << questionsAnswered << "                           |\n";
            cout << "  |  Correct   : " << setw(3) << correctAnswers << "                           |\n";
            cout << "  |  Score     : " << setw(4) << score << "                          |\n";
            cout << "  ================================================\n";
        }
        else {
            cout << "\n  ================================================\n";
            cout << "  |    *** FUEL DEPLETED - LOST IN TIME ***      |\n";
            cout << "  |  Reached year : " << setw(4) << currentYear << "                       |\n";
            cout << "  |  Final Score  : " << setw(4) << score << "                       |\n";
            cout << "  ================================================\n";
        }

        saveToLeaderboard();
        displayLeaderboard();
        cout << "\n  Thanks for playing TimeWarp Math!\n\n";
    }
};

// Static member definition
const string TimeWarpMath::LEADERBOARD_FILE = "timewarp_scores.txt";

// ============================================================
//  MAIN — Polymorphic game hub
// ============================================================
int main() {
    srand(static_cast<unsigned>(time(0)));

    // All games stored as base class pointers (POLYMORPHISM)
    vector<Game*> games;
    games.push_back(new TimeWarpMath());
    // Your group members add their games here:
    // games.push_back(new Hangman());
    // games.push_back(new Anagram());

    cout << "\n  Welcome to the Game Hub Arcade!\n";

    bool running = true;
    while (running) {

        // --- Menu ---
        cout << "\n  +------------------------------------------+\n";
        cout << "  |          ** GAME HUB ARCADE **           |\n";
        cout << "  +------------------------------------------+\n";
        for (int i = 0; i < (int)games.size(); i++) {
            cout << "  |  " << (i + 1) << ". " << games[i]->getName() << "\n";
        }
        cout << "  |  R. Random Game                          |\n";
        cout << "  |  Q. Quit                                 |\n";
        cout << "  +------------------------------------------+\n";
        cout << "  Your choice: ";

        string input;
        cin >> input;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (input == "Q" || input == "q") {
            running = false;

        }
        else if (input == "R" || input == "r") {
            int idx = rand() % games.size();
            cout << "\n  >> Randomly selected: " << games[idx]->getName() << " <<\n";
            games[idx]->play();   // POLYMORPHIC CALL

        }
        else {
            int choice = atoi(input.c_str());
            if (choice >= 1 && choice <= (int)games.size()) {
                games[choice - 1]->play();   // POLYMORPHIC CALL
            }
            else {
                cout << "\n  Invalid choice. Try again.\n";
            }
        }
    }

    cout << "\n  Goodbye!\n\n";

    // Clean up
    for (int i = 0; i < (int)games.size(); i++) delete games[i];

    return 0;
}
