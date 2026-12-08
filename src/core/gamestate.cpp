#include "core/gamestate.hpp"
#include "ai/distancetable.hpp"
#include <climits>

GameState::GameState(const Map& m, const DistanceTable& t, unsigned seed)
    : map(&m), table(&t), rng(seed) {
    pellets.assign(m.rows() * m.cols(), 0);
    for (int r = 0; r < m.rows(); r++) {
        for (int c = 0; c < m.cols(); c++) {
            Tile tile = m.at({r, c});
            if (tile == Tile::PELLET) { pellets[m.index({r, c})] = 1; pelletsLeft++; }
            if (tile == Tile::POWER)  { pellets[m.index({r, c})] = 2; pelletsLeft++; powerLeft++; }
            if (tile == Tile::DOOR)   hasDoor = true;
        }
    }
    pacStart = pac = m.pacSpawn();
    int i = 0;
    for (Pos s : m.ghostSpawns()) {
        Ghost g;
        g.pos = g.spawn = s;
        g.releaseDelay = 8 + i * 24;
        g.releaseTick = g.releaseDelay;
        ghosts.push_back(g);
        i++;
    }
}

bool GameState::won() const  { return pelletsLeft == 0; }
bool GameState::lost() const { return lives <= 0; }

void GameState::enterSimulation(std::uint32_t seed) {
    simulated = true;
    simSeed = seed;
}

bool GameState::isStacked(size_t i) const {
    constexpr int CROWD_RADIUS = 3;

    const Ghost& g = ghosts[i];
    for (size_t j = 0; j < ghosts.size(); j++) {
        if (j == i) continue;
        const Ghost& other = ghosts[j];
        if (tick < other.releaseTick) continue;
        if (hasDoor && other.inHouse) continue;
        int d = table->dist(g.pos, other.pos);
        if (d >= 0 && d <= CROWD_RADIUS) return true;
    }
    return false;
}

void GameState::step(Dir wanted) {
    if (won() || lost()) return;
    tick++;

    Pos prevPac = pac;
    std::vector<Pos> prevGhosts;
    for (const auto& g : ghosts) prevGhosts.push_back(g.pos);

    movePac(wanted);

    char& p = pellets[map->index(pac)];
    if (p != 0) {
        bool isPower = (p == 2);
        score += isPower ? 50 : 10;
        p = 0;
        pelletsLeft--;
        if (isPower) { powerLeft--; activatePowerPellet(); }
    }

    moveGhosts();

    for (size_t i = 0; i < ghosts.size(); i++) {
        bool sameTile = ghosts[i].pos == pac;
        bool swapped  = ghosts[i].pos == prevPac && prevGhosts[i] == pac;
        if (!sameTile && !swapped) continue;
        if (ghosts[i].frightened) {
            score += 200 << ghostCombo;
            ghostCombo++;
            sendGhostHome(ghosts[i]);
        } else {
            lives--;
            resetPositions();
            return;
        }
    }

    updateFrightTimer();
}

void GameState::movePac(Dir wanted) {
    if (wanted != Dir::NONE && map->walkable(neighbor(pac, wanted)))
        pacDir = wanted;
    Pos next = neighbor(pac, pacDir);
    if (map->walkable(next)) pac = next;
}

void GameState::moveGhosts() {
    if (tick % 5 == 0) return;
    for (size_t i = 0; i < ghosts.size(); i++) {
        Ghost& g = ghosts[i];
        if (tick < g.releaseTick) continue;
        if (g.frightened && tick % 2 == 0) continue;
        Roll roll = rollFor((int)i);
        if (!isStacked(i)) roll.chance = 100; 
        Pos before = g.pos;
        if (g.inHouse && hasDoor)
            g.dir = chooseGhostDir(g, Roll{100, 0});
        else
            g.dir = g.frightened ? chooseFleeDir(g, roll) : chooseGhostDir(g, roll);
        g.pos = neighbor(g.pos, g.dir);
        if (map->at(before) == Tile::DOOR && map->at(g.pos) != Tile::DOOR)
            g.inHouse = false;
    }
}

static std::uint32_t mixHash(std::uint32_t seed, long tick, int ghostIndex) {
    std::uint64_t x = seed;
    x ^= (std::uint64_t)tick * 0x9E3779B97F4A7C15ULL;
    x ^= (std::uint64_t)(ghostIndex + 1) * 0xBF58476D1CE4E5B9ULL;
    x ^= x >> 30; x *= 0xBF58476D1CE4E5B9ULL;
    x ^= x >> 27; x *= 0x94D049BB133111EBULL;
    x ^= x >> 31;
    return (std::uint32_t)x;
}

Roll GameState::rollFor(int ghostIndex) {
    if (simulated) {
        std::uint32_t h = mixHash(simSeed, tick, ghostIndex);
        return {(int)(h % 100), (int)((h / 100) % 1000)};
    }
    return {(int)(rng() % 100), (int)(rng() % 1000)};
}

bool GameState::ghostCanEnter(const Ghost& g, Pos p) const {
    if (!map->ghostWalkable(p)) return false;
    if (map->at(p) == Tile::DOOR) return g.inHouse;
    return true;
}

std::vector<Dir> GameState::ghostOptions(const Ghost& g) const {
    std::vector<Dir> options;
    for (Dir d : DIRS) {
        if (d == opposite(g.dir)) continue;
        if (ghostCanEnter(g, neighbor(g.pos, d))) options.push_back(d);
    }
    return options;
}

Dir GameState::chooseGhostDir(const Ghost& g, Roll roll) const {
    std::vector<Dir> options = ghostOptions(g);
    if (options.empty()) return opposite(g.dir);
    if (options.size() == 1) return options[0];
    auto distAfter = [&](Dir d) {
        int dist = table->dist(neighbor(g.pos, d), pac);
        return dist < 0 ? INT_MAX : dist;
    };
    std::stable_sort(options.begin(), options.end(), [&](Dir a, Dir b) {
        return distAfter(a) < distAfter(b);
    });
    if (roll.chance < RANDOM_CHANCE) return options[1];
    return options[0];
}

Dir GameState::chooseFleeDir(const Ghost& g, Roll roll) const {
    std::vector<Dir> options = ghostOptions(g);
    if (options.empty()) return opposite(g.dir);
    if (roll.chance < RANDOM_CHANCE) return options[roll.pick % options.size()];

    Dir best = options[0];
    int bestDist = -1;
    for (Dir d : options) {
        int dd = table->dist(neighbor(g.pos, d), pac);
        if (dd > bestDist) { bestDist = dd; best = d; }
    }
    return best;
}

void GameState::activatePowerPellet() {
    frightenedTicks = FRIGHT_DURATION;
    ghostCombo = 0;
    for (auto& g : ghosts) {
        g.frightened = true;
        g.dir = opposite(g.dir);
    }
}

void GameState::updateFrightTimer() {
    if (frightenedTicks <= 0) return;
    frightenedTicks--;
    if (frightenedTicks == 0)
        for (auto& g : ghosts) g.frightened = false;
}

void GameState::sendGhostHome(Ghost& g) {
    g.pos = g.spawn;
    g.dir = Dir::NONE;
    g.frightened = false;
    g.inHouse = true;
    g.releaseTick = tick + 16;
}

void GameState::resetPositions() {
    pac = pacStart;
    pacDir = Dir::NONE;
    frightenedTicks = 0;
    ghostCombo = 0;
    for (auto& g : ghosts) {
        g.pos = g.spawn;
        g.dir = Dir::NONE;
        g.frightened = false;
        g.inHouse = true;
        g.releaseTick = tick + g.releaseDelay;
    }
}