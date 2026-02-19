#include "loot_enemy.h"

#include "../../queries/player_provider.h"
#include "../../tools/global_settings.h"

LootEnemy::LootEnemy(Enemy *enemy, Player &player) : player(&player) {
    this->enemy = enemy;
}

void LootEnemy::execute() {
    player->addXp(enemy->getXpReward());
    player->addCoins(enemy->getCoinReward());
    if (GlobalSettings::getRandomNumber(100) <= enemy->getPotionDropChance()) {
        player->addPotion(new Potion());
    }
}
