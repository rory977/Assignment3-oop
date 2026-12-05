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
       cout << "1. Human" << endl;
       cout << "2. Random" << endl;
       cout << "Enter your choice: ";
       int player1Type;
       cin >> player1Type;

       cout << " Choose Player 2 Type: " << endl;
       cout << "1. Human" << endl;
       cout << "2. Random" << endl;
       cout << "Enter your choice: ";
       int player2Type;
       cin >> player2Type;
}
