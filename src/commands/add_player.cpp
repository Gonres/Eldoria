#include "add_player.h"

#include "../domain/entities/player.h"
#include "../queries/player_provider.h"

AddPlayer::AddPlayer(Map *map, const Role role) {
    this->map = map;
    this->role = role;
}

void AddPlayer::execute() {
    // Player warrior = Player(Role::warrior, 100, 10, 3, 1);
    // Player archer = Player(Role::archer, 100, 6, 2, 2);
    // Player mage = Player(Role::mage, 100, 2, 1, 2);
    //
    // switch (role) {
    //     case Role::warrior:
    //         PlayerProvider::setPlayer(warrior);
    //     case Role::archer:
    //         PlayerProvider::setPlayer(archer);
    //     case Role::mage:
    //         PlayerProvider::setPlayer(mage);
    // }
}
