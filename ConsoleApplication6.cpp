#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int SIZE = 11;

char maze[SIZE][SIZE];

int playerX = 1;
int playerY = 1;

bool treasure = false;
bool enemy = true;

void GenerateMaze()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (i == 0 || j == 0 || i == SIZE - 1 || j == SIZE - 1)
            {
                maze[i][j] = '#';
            }
            else
            {
                if (rand() % 100 < 30)
                    maze[i][j] = '#';
                else
                    maze[i][j] = ' ';
            }
        }
    }

    // Создаем гарантированный путь до выхода

    for (int i = 1; i < SIZE - 1; i++)
        maze[i][1] = ' ';

    for (int j = 1; j < SIZE - 1; j++)
        maze[SIZE - 2][j] = ' ';

    maze[1][1] = 'P';
    maze[4][1] = 'C';
    maze[SIZE - 2][5] = 'A';
    maze[SIZE - 2][SIZE - 2] = 'E';
}

void ShowMaze()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (i == playerY && j == playerX)
                cout << "P ";
            else
                cout << maze[i][j] << " ";
        }

        cout << endl;
    }

    cout << endl;
    cout << "W" << endl;
    cout << "S" << endl;
    cout << "A" << endl;
    cout << "D" << endl;
}

void MovePlayer(char move)
{
    int newX = playerX;
    int newY = playerY;

    if (move == 'w' || move == 'W')
        newY--;

    if (move == 's' || move == 'S')
        newY++;

    if (move == 'a' || move == 'A')
        newX--;

    if (move == 'd' || move == 'D')
        newX++;


    if (maze[newY][newX] == '#')
    {
        cout << "Wall" << endl;
        return;
    }

    playerX = newX;
    playerY = newY;


    if (maze[playerY][playerX] == 'C')
    {
        cout << "you find treasure!" << endl;

        treasure = true;
        maze[playerY][playerX] = ' ';
    }


    if (maze[playerY][playerX] == 'A')
    {
        cout << "Enemy" << endl;
        cout << "You win enemy" << endl;

        enemy = false;
        maze[playerY][playerX] = ' ';
    }


    if (maze[playerY][playerX] == 'E')
    {
        cout << "You find exit!" << endl;

        if (treasure)
            cout << "ТTreasure" << endl;
        else
            cout << "No treasure" << endl;
    }
}

int main()
{
    srand(time(0));

    GenerateMaze();

    char move;

    cout << "Welcome to maze" << endl;

    while (true)
    {
        ShowMaze();

        if (maze[playerY][playerX] == 'E')
        {
            cout << "You Win!" << endl;
            break;
        }

        cout << "Your turn: ";
        cin >> move;

        MovePlayer(move);
    }

    return 0;
}