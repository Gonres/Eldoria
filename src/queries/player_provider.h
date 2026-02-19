#ifndef PLAYER_PROVIDER_H
#define PLAYER_PROVIDER_H

#include "../domain/entities/player.h"

class PlayerProvider {
public:
    static void setPlayer(Player &player);

    static Player &getPlayer();
};

#endif //PLAYER_PROVIDER_H
