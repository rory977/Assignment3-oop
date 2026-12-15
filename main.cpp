#include "BoardGame_Framework.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Infinity Tic-Tac-Toe.h"
#include "Misere Tic-Tac-Toe.h"
#include "4x4-Tic-Tac-Toe.h"
#include "5x5-Tic-Tac-Toe .h"
#include "Pyramid-Tic-Tac-Toe.h"
#include "Dimond Tic-Tac-Toe.h"
#include "Memory-Tic-Tac-Toe.h"
#include "SUS.h"
#include "Four-in-a-row.h"
#include "Word-Tic-Tac-Toe.h"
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

void play_Misere()
{
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4x4()
{
    auto ui = make_shared<fxfConsoleUI>();
    auto board = make_shared<fxfBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Pyramid()
{
    auto ui = make_shared<PyramidConsoleUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_5x5()
{
    auto ui = make_shared<FiveByFiveConsoleUI>();
    auto board = make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Dimond()
{
    auto ui = make_shared<DimondConsoleUI>();
    auto board = make_shared<DimondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Memory()
{
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_SUS()
{
    auto ui = make_shared<SUSConsoleUI>();
    auto board = make_shared<SUSBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_FourInARow()
{
    auto ui = make_shared<FourInARowConsoleUI>();
    auto board = make_shared<FourInARowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Word_TicTacToe()
{
    auto ui = make_shared<WordConsoleUI>();
    auto board = make_shared<WordBoard>();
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
        cout << "3. Misere Infinity Tic-Tac-Toe" << endl;
        cout << "4. 4x4 Tic-Tac-Toe" << endl;
        cout << "5. Pyramid Tic-Tac-Toe" << endl;
        cout << "6. 5x5 Tic-Tac-Toe" << endl;
        cout << "7. Dimond Tic-Tac-Toe" << endl;
        cout << "8. Memory Tic-Tac-Toe" << endl;
        cout << "9. SUS" << endl;
        cout << "10. Four-in-a-row" << endl;
        cout << "11. Exit" << endl;
        cout << "10. Four in a Row" << endl;
        cout << "11. Word Tic-Tac-Toe" << endl;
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
            play_Misere();
            break;
        case 4:
            play_4x4();
            break;
        case 5:
            play_Pyramid();
            break;
        case 6:
            play_5x5();
            break;
        case 7:
            play_Dimond();
            break;
        case 8:
            play_Memory();
            break;
        case 9:
            play_SUS();
            break;
        case 10:
            play_FourInARow();
            break;
        case 11:
            play_Word_TicTacToe();
            break;
        case 12:
            cout << "Exiting the program." << endl;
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