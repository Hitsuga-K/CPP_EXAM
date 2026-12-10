#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int Random(int max)
{
    return rand() % max;
}

int ChooseAction(int hp, int mana, int potions)
{
    if (hp <= 25 && potions > 0)
    {
        return 2;
    }

    if (mana >= 15)
    {
        return 4;
    }

    if (Random(100) < 30)
    {
        return 3;
    }

    return 1;
}

int main()
{
    srand((unsigned int)time(0));

    int playerHP = 100;
    int enemyHP = 100;

    int playerMana = 30;
    int enemyMana = 30;

    int playerPotions = 3;
    int enemyPotions = 3;

    bool playerBlock = false;
    bool enemyBlock = false;


    while (playerHP > 0 && enemyHP > 0)
    {
        cout << "\nYOUR TURN \n";

        cout << "Your HP: " << playerHP << "\n";
        cout << "Your Mana: " << playerMana << "\n";
        cout << "Your Potions: " << playerPotions << "\n";

        cout << "\nEnemy HP: " << enemyHP << "\n";

        cout << "\nChoose action:\n";
        cout << "1. Attack\n";
        cout << "2. Drink potion\n";
        cout << "3. Block\n";
        cout << "4. Magic attack\n";

        int choice;
        cout << "Your choice: ";
        cin >> choice;

        playerBlock = false;

        if (choice == 1)
        {
            int damage = Random(11) + 10;

            if (enemyBlock)
            {
                damage /= 2;
                enemyBlock = false;
            }

            enemyHP -= damage;

            cout << "You attacked enemy| Damage: " << damage << "\n";
        }
        else if (choice == 2)
        {
            if (playerPotions > 0)
            {
                playerHP += 25;

                if (playerHP > 100)
                {
                    playerHP = 100;
                }

                playerPotions--;

                cout << "You restored your health\n";
            }
            else
            {
                cout << "You have no potions\n";
            }
        }
        else if (choice == 3)
        {
            playerBlock = true;

            cout << "You are defending\n";
        }
        else if (choice == 4)
        {
            if (playerMana >= 15)
            {
                int damage = Random(16) + 15;

                enemyHP -= damage;
                playerMana -= 15;

                cout << "Magic attack| Damage: " << damage << "\n";
            }
            else
            {
                cout << "Not enough mana\n";
            }
        }
        else
        {
            cout << "Invalid action\n";
            continue;
        }

        if (enemyHP <= 0)
        {
            break;
        }

        cout << "\nENEMY TURN\n";

        int action = ChooseAction(enemyHP, enemyMana, enemyPotions);

        enemyBlock = false;

        if (action == 1)
        {
            int damage = Random(11) + 10;

            if (playerBlock)
            {
                damage /= 2;
            }

            playerHP -= damage;

            cout << "Enemy attacks| Damage: " << damage << "\n";
        }
        else if (action == 2)
        {
            enemyHP += 25;

            if (enemyHP > 100)
            {
                enemyHP = 100;
            }

            enemyPotions--;

            cout << "Enemy drinks a potion\n";
        }
        else if (action == 3)
        {
            enemyBlock = true;

            cout << "Enemy is defending\n";
        }
        else if (action == 4)
        {
            int damage = Random(16) + 15;

            if (playerBlock)
            {
                damage /= 2;
            }

            playerHP -= damage;
            enemyMana -= 15;

            cout << "Enemy uses magic| Damage: " << damage << "\n";
        }

        cout << "\nSTATUS";
        cout << "Your HP: " << playerHP << "\n";
        cout << "Enemy HP: " << enemyHP << "\n";
    }

    cout << "\nGAME OVER";

    if (playerHP <= 0)
    {
        cout << "\nYou lose";
    }
    else
    {
        cout << "\nYou win";
    }

    return 0;
}