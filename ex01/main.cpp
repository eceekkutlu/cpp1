#include "Zombie.hpp"

int main()
{
    const int count = 4;
    Zombie *horde = zombieHorde(count, "Horde zombie");

    for (int i = 0; i < count; i++)
        horde[i].announce();
    delete[] horde;
    return 0;
}
