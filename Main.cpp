// C++ Snake & Ladder Game
// Author: Yokisha Poudel
// Description: Simple console-based Snake & Ladder game for 1 or 2 players.
// Rules and Features:
/*
1. Game starts with both players at position 1.
2. Winner is the first to reach tile 100.
3. If both players land on the same tile, [BP] is shown.
4. Snakes: 96->42, 47->16, 26->10
5. Ladders: 21->32, 3->16, 54->88
6. Works on Mac/Linux/Windows (no sleep/wait functions used)
7. Dice rolls are randomized.
8. Player can play vs Player or vs Computer.
*/

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

// Dice roll function
int DiceFunction() {
    int dicevalue = rand() % 6 + 1;
    cout << "***************************************" << endl;
    cout << "*                                     *\n";
    cout << "* Roll of dice gives the value of:  " << dicevalue << " *" << endl;
    cout << "*                                     *\n";
    cout << "***************************************" << endl;
    return dicevalue;
}

// Display board for two players
void BoardDisplay(int positionnumberP1, int positionnumberP2) {
    for (int i = 1; i < 28; i++) cout << "* ";
    cout << endl;

    for (int row = 10; row > 0; row--) {
        cout << "* ";
        int valuetoprint = (row % 2 == 0) ? 10 * row : 10 * (row - 1) + 1;

        for (int col = 1; col <= 10; col++) {
            if (row % 2 == 0) {
                if (valuetoprint == positionnumberP1 && valuetoprint == positionnumberP2)
                    cout << "[BP] ";
                else if (valuetoprint == positionnumberP1)
                    cout << "[P1] ";
                else if (valuetoprint == positionnumberP2)
                    cout << "[P2] ";
                else
                    cout << setw(3) << valuetoprint << "  ";
                valuetoprint--;
            } else {
                if (valuetoprint == positionnumberP1 && valuetoprint == positionnumberP2)
                    cout << "[BP] ";
                else if (valuetoprint == positionnumberP1)
                    cout << "[P1] ";
                else if (valuetoprint == positionnumberP2)
                    cout << "[P2] ";
                else
                    cout << setw(3) << valuetoprint << "  ";
                valuetoprint++;
            }
        }
        cout << "*" << endl;
        cout << "*                                                   *" << endl;
    }
    for (int i = 1; i < 28; i++) cout << "* ";
    cout << endl;
}

// Simple move forward function
int SimpleTurn(int currentPosition, int valueOfDice) {
    return currentPosition + valueOfDice;
}

// Check for snake bites
int SnakeTurn(int currentPosition) {
    switch (currentPosition) {
        case 96: cout << "* Snake 96->42 *\n"; return 42;
        case 47: cout << "* Snake 47->16 *\n"; return 16;
        case 26: cout << "* Snake 26->10 *\n"; return 10;
    }
    return currentPosition;
}

// Check for ladder climbs
int LadderTurn(int currentPosition) {
    switch (currentPosition) {
        case 21: cout << "* Ladder 21->32 *\n"; return 32;
        case 3:  cout << "* Ladder 3->16 *\n"; return 16;
        case 54: cout << "* Ladder 54->88 *\n"; return 88;
    }
    return currentPosition;
}

// Display main menu
void MainMenuText() {
    cout << "***************************************\n";
    cout << "*          SNAKES AND LADDERS        *\n";
    cout << "*          By: Yokisha Poudel        *\n";
    cout << "***************************************\n";
    cout << "* 1. Play the game                   *\n";
    cout << "* 2. About the game                  *\n";
    cout << "* 3. Exit                             *\n";
    cout << "Enter your choice: ";
}

// About the game
void AboutTheGame() {
    cout << "***************************************\n";
    cout << "*          ABOUT THE GAME             *\n";
    cout << "***************************************\n";
    cout << "* Snakes and Ladders is a classic     *\n";
    cout << "* board game. Avoid snakes, climb     *\n";
    cout << "* ladders, reach tile 100 to win.     *\n";
    cout << "* Developed by Yokisha Poudel.       *\n";
    cout << "***************************************\n\n";
}

// Check winner
int wincheck(int valueofposition) {
    return (valueofposition >= 100) ? 1 : 0;
}

int main() {
    srand(time(0));

    int mainMenuOption;
    string dummy;
MainMenu:
    MainMenuText();
    cin >> mainMenuOption;
    cin.ignore(); // clear newline

    if (mainMenuOption == 2) {
        AboutTheGame();
        goto MainMenu;
    } else if (mainMenuOption == 3) {
        cout << "Thank you for playing!\n";
        return 0;
    } else if (mainMenuOption != 1) {
        cout << "Invalid option! Try again.\n";
        goto MainMenu;
    }

    // Game setup
    int p1 = 1, p2 = 1;
    int mode;
    cout << "Choose Mode: 1 = vs Computer, 2 = vs Player: ";
    cin >> mode;
    cin.ignore();

    BoardDisplay(p1, p2);

    while (true) {
        // Player 1
        cout << "\nPlayer 1's turn! Press Enter to roll dice...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        int roll = DiceFunction();
        if (p1 + roll <= 100) p1 += roll;
        p1 = LadderTurn(p1);
        p1 = SnakeTurn(p1);
        BoardDisplay(p1, p2);
        if (wincheck(p1)) { cout << "🎉 Player 1 wins! 🎉\n"; break; }

        // Player 2
        if (mode == 2) {
            cout << "\nPlayer 2's turn! Press Enter to roll dice...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            roll = DiceFunction();
        } else {
            cout << "\nComputer's turn!\n";
            roll = rand() % 6 + 1;
            cout << "Dice: " << roll << endl;
        }
        if (p2 + roll <= 100) p2 += roll;
        p2 = LadderTurn(p2);
        p2 = SnakeTurn(p2);
        BoardDisplay(p1, p2);
        if (wincheck(p2)) { 
            cout << (mode==2 ? "🎉 Player 2 wins! 🎉\n" : "💻 Computer wins! 💻\n"); 
            break; 
        }

        // Collision check
        if (p1 == p2) {
            cout << "[BP] collision! ";
            if (mode==2) {
                cout << "Player 2 goes back to start.\n";
                p2 = 1;
            } else {
                cout << "Player 1 goes back to start.\n";
                p1 = 1;
            }
        }
    }

    cout << "\nThanks for playing!\n";
    return 0;
}
