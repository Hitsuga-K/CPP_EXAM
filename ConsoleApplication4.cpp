#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int Random(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

int main()
{
    srand((static_cast<unsigned int>(time(nullptr))));

    int totalScore = 0;
    int playAgain = 1;

    while (playAgain == 1)
    {
        int secretNumber = Random(1, 100);
        int attemptsUsed = 0;
        bool win = false;

        cout << "\nNUMBER GAME\n";
        cout << "Guess a number from 1 to 100. You have 7 attempts\n";

        while (attemptsUsed < 7 && !win)
        {
            int guess;

            cout << "Attempt " << attemptsUsed + 1 << "/7. Your number: ";

            if (!(cin >> guess))
            {
                cout << "Invalid input! Enter a number\n";
                continue;
            }

            if (guess < 1 || guess > 100)
            {
                cout << "The number must be from 1 to 100. Attempt was not used\n";
                continue;
            }

            attemptsUsed++;

            if (guess == secretNumber)
            {
                win = true;
                int points = (7 - attemptsUsed) * 10;
                totalScore += points;

                cout << "You win! The secret number was " << secretNumber << ".\n";
                cout << "Points for this game: " << points << "\n";
            }
            else if (guess < secretNumber)
            {
                cout << "The secret number is greater\n";
            }
            else
            {
                cout << "The secret number is smaller\n";
            }
        }

        if (!win)
        {
            cout << "You lose! The secret number was " << secretNumber << ".\n";
        }

        cout << "Total score: " << totalScore << "\n";
        cout << "Play again? (1 - Yes, 0 - No): ";

        if (!(cin >> playAgain))
        {
            playAgain = 0;
        }
    }

    cout << "Goodbye!\n";

    return 0;
}



// Ответы на теорию
// 1 - b
// 2 - a
// 3 - b
// 4 - c
// 5 - b
// 6 - a