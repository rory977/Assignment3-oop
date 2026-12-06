#include "BoardGame_Framework.h"
#include "Numerical Tic-Tac-Toe.h"

#include <iostream>

using namespace std;

void menu()
{
       int userChoice;

       cout << "=========== Board Game ============" << endl;
       cout << "1. SUS" << endl;
       cout << "2. Numerical Tic-Tac-Toe" << endl;
       cout << "3. Infinity Tic-Tac-Toe" << endl;
       cout << "4. Exit" << endl;
       cout << "===================================" << endl;
       cout << "Enter your choice: ";

       cin >> userChoice;

       cout << " Choose Player 1 Type: " << endl;
       cout << "1. HUMAN" << endl;
       cout << "2. RANDOM" << endl;
       cout << "Enter your choice: ";
       int player1Type;
       cin >> player1Type;

       cout << " Choose Player 2 Type: " << endl;
       cout << "1. HUMAN" << endl;
       cout << "2. RANDOM" << endl;
       cout << "Enter your choice: ";
       int player2Type;
       cin >> player2Type;

       switch (userChoice) {
    case 1:
        play_sus(player1Type, player2Type);
        break;
    case 2:
        play_numerical(player1Type, player2Type);
        break;
    case 3:
        play_infinity(player1Type, player2Type);
        break;
    default:
        cout << "Invalid choice." << endl;
        break;
    }
}
