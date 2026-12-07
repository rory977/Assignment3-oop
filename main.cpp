#include "BoardGame_Framework.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Infinity Tic-Tac-Toe.h"

#include <iostream>
#include <limits>

using namespace std;

void play_numerical()
{
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity()
{
    auto ui = make_shared<InfinityConsoleUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void menu()
{
    int userChoice;
    while (true)
    {
        cout << "=========== Board Game ============" << endl;
        cout << "1. Numerical Tic-Tac-Toe" << endl;
        cout << "2. Infinity Tic-Tac-Toe" << endl;
        cout << "3. Exit" << endl;
        cout << "===================================" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> userChoice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (userChoice)
        {
        case 1:
            play_numerical();
            break;
        case 2:
            play_infinity();
            break;
        case 3:
            cout << "Exiting the game." << endl;
            return;
        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    }
}

int main()
{
    menu();
    return 0;
}