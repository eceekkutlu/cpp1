#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

#include <string>

class Zombie
{
private:
    std::string name;

public:
    explicit Zombie(const std::string &name);
    ~Zombie();

    void announce();
};

Zombie *newZombie(std::string name);
void randomChump(std::string name);

#endif
