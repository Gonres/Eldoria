#ifndef LOOT_ENEMY_H
#define LOOT_ENEMY_H

#include "../command.h"
#include "../../domain/entities/enemy.h"
#include "../../domain/entities/player.h"

class LootEnemy final : public Command {
public:
    LootEnemy(Enemy *enemy, Player &player);

private:
    Enemy *enemy;
    Player* player;

    void execute() override;
};

#endif //LOOT_ENEMY_H
