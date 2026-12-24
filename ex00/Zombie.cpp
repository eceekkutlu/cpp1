#include "Zombie.hpp"
#include <iostream>

Zombie::Zombie(const std::string &name) : name(name)
{
}

Zombie::~Zombie()
{
    std::cout << name << " was destroyed." << std::endl;
}

void Zombie::announce()
{
    std::cout << name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}
