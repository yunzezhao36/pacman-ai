#ifndef CORE_GAMESTATE_HPP
#define CORE_GAMESTATE_HPP

#include <cstdint>
#include <random>
#include <vector>
#include "core/map.hpp"

class DistanceTable;

struct Ghost {
    Pos pos, spawn;
    Dir dir = Dir::NONE;
    int releaseDelay = 0;
    long releaseTick = 0;
    bool frightened = false;
    bool inHouse = true;
};

struct Roll {
    int chance;
    int pick;
};

class GameState {
public:
    GameState(const Map& m, const DistanceTable& t, unsigned seed);
    void step(Dir wanted);
    bool won() const;
    bool lost() const;

    void enterSimulation(std::uint32_t seed);

    static constexpr int FRIGHT_DURATION = 48;
    static constexpr int RANDOM_CHANCE   = 30;

    const Map* map;
    const DistanceTable* table;
    Pos pac, pacStart;
    Dir pacDir = Dir::NONE;
    std::vector<Ghost> ghosts;
    std::vector<char> pellets;
    int pelletsLeft = 0, score = 0, lives = 3;
    long tick = 0;
    int frightenedTicks = 0;
    int ghostCombo = 0;
    int powerLeft = 0;

private:
    void movePac(Dir wanted);
    void moveGhosts();
    Roll rollFor(int ghostIndex);
    Dir chooseGhostDir(const Ghost& g, Roll roll) const;
    Dir chooseFleeDir(const Ghost& g, Roll roll) const;
    void activatePowerPellet();
    void updateFrightTimer();
    void sendGhostHome(Ghost& g);
    void resetPositions();
    bool ghostCanEnter(const Ghost& g, Pos p) const;
    std::vector<Dir> ghostOptions(const Ghost& g) const;
    bool isStacked(size_t i) const;

    std::mt19937 rng;
    bool simulated = false;
    std::uint32_t simSeed = 0;
    bool hasDoor = false;
};

#endif