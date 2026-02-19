#include "game.h"

#include <iostream>

#include "combat_system/combat.h"
#include "commands/enemy/loot_enemy.h"
#include "commands/interaction/healing_interaction.h"
#include "commands/interaction/merchant_interaction.h"
#include "commands/interaction/prisoner_interaction.h"
#include "commands/npc/add_prisoner.h"
#include "movement/enemy_movement.h"
#include "movement/player_movement.h"
#include "queries/player_provider.h"
#include "tools/color.h"

Game::Game() : menu(new Menu()), player(nullptr) {
    this->levels = new Levels();
}

Game::~Game() {
    delete menu;
    delete levels;
}

void Game::render() {
    switch (menu->getCurrentScreen()) {
        case Screen::mainMenu:
            menu->displayMainMenu();
            break;
        case Screen::roleMenu:
            menu->displayRoleMenu();
            player = initPlayer();
            // PlayerProvider::setPlayer(*player);
            break;
        case Screen::creditsMenu:
            menu->displayCreditsMenu();
            break;
        case Screen::howToPlayMenu:
            menu->displayHowToPlay();
            break;
        case Screen::cutscenes:
            menu->displayCutscenes();
            break;
        case Screen::game:
            player->checkStatus();
            if (!player->isAlive()) {
                menu->changeScreenNormal(Screen::death);
            }
            displayGUI();
            break;
        case Screen::death:
            menu->displayDeathScreen();
            break;
        case Screen::endScenes:
            menu->displayEndScenes();
            break;
    }
}

void Game::handleInputs() const {
    // Handle movement on a menu.
    menu->handleMenuInput();
    if (menu->getCurrentScreen() != Screen::game) {
        return;
    }
    // Handle player movement on the map.
    PlayerMovement(*player).movePlayer(levels->getMap(), [this] {
                                           levels->nextLevel(*player, [this] {
                                               menu->changeScreenNormal(Screen::endScenes);
                                           });
                                       },
                                       AddEnemy::getEnemies());
    // Handle movement for enemies.
    for (Enemy *enemy: AddEnemy::getEnemies()) {
        Combat(enemy, *player).handleCombat();
        if (!AddEnemy::getEnemies().empty() && enemy->isAlive()) {
            EnemyMovement(enemy).moveEnemy(levels->getMap(), *player);
            enemy->checkEnemyHp(
                levels->getMap(),
                [enemy, this] { Command::execute(LootEnemy(enemy, *player)); }
            );
        }
    }
    // Handle interaction with merchant
    // Command::execute(MerchantInteraction(AddMerchant::getMerchant(),
    //                                      [this] { menu->changeScreenNormal(Screen::shopMain); }, player));
    // Handle interaction with prisoner
    for (Prisoner *prisoner: AddPrisoner::getPrisoners()) {
        Command::execute(PrisonerInteraction(prisoner, levels->getMap(), *player));
    }
    // Handle interaction with the player's mechanic to heal himself
    Command::execute(HealingInteraction(*player));
}

void Game::displayGUI() const {
    menu->smallHeaderMenu();
    displayPlayerProperties();
    levels->loadAllLevels();
    levels->renderCurrentLevel();
    displayHelp();
}

void Game::displayHelp() const {
    std::cout << "\n[WASD] Move around" << "\n";
    // Set the color based on whether any enemy is in range.
    levels->isAnyEnemyInRange(*player)
        ? setColor(Colors::yellow)
        : setColor(Colors::white);
    std::cout << "[F] Fight" << "\n";
    setColor(Colors::white);
    levels->isAnyPrisonerInRange(*player) ||
    (AddMerchant::getMerchant() != nullptr && AddMerchant::getMerchant()->
     isAnyMerchantInRange(player->getPosition()))
        ? setColor(Colors::yellow)
        : setColor(Colors::white);
    std::cout << "[E] Interact" << "\n";
    setColor(Colors::white);
    std::cout << "[H] Use Heath Potion" << "\n";
    setColor(Colors::yellow);
    std::cout << "? = Prisoner, ! = Enemy, $ = Merchant" << "\n\n";
    setColor(Colors::white);
    std::cout << "_______________EVENT LOG_______________\n\n";
}

void Game::displayPlayerProperties() const {
    std::cout << "HP: ";
    setColor(Colors::red);
    std::cout << player->getHp();
    setColor(Colors::white);
    std::cout << " / " << player->getMaxHp() << "    \n";
    std::cout << "COINS: ";
    setColor(Colors::yellow);
    std::cout << player->getCoins() << "      \n";
    setColor(Colors::white);
    std::cout << "LVL: " << player->getLevel() << "      -     " << player->getXp() << "/100 XP   \n";
    std::cout << "HEALTH POTIONS: ";
    std::cout << player->getNumberOfPotions() << "  \n";
    std::cout << "CAVE: " << levels->getCurrentLevel() + 1 << " / " << levels->getMaps().size() << "   \n\n";
}

std::unique_ptr<Player> Game::initPlayer() const {
    switch (menu->chosenRole()) {
        case Role::warrior:
            return std::make_unique<Player>(Role::warrior, 100, 10, 3, 1);
        case Role::archer:
            return std::make_unique<Player>(Role::archer, 100, 6, 2, 2);
        case Role::mage:
            return std::make_unique<Player>(Role::mage, 100, 2, 1, 2);
        default:
            return std::make_unique<Player>(Role::warrior, 100, 10, 3, 1);
    }
}
