#include "player_provider.h"

#include <cassert>

static Player *playerInstance = nullptr;

void PlayerProvider::setPlayer(Player &player) {
    assert(!playerInstance);
    playerInstance = &player;
}

Player &PlayerProvider::getPlayer() {
    assert(playerInstance);
    return *playerInstance;
}


