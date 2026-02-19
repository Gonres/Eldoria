#ifndef GAME_H
#define GAME_H
#include <memory>

#include "domain/entities/player.h"
#include "map/levels.h"
#include "ui/menu.h"

class Game {
public:
    Game();

    Game(const Game &) = delete;

    Game &operator=(const Game &) = delete;

    Game(Game &&) noexcept = delete;

    Game &operator=(Game &&) noexcept = delete;

    ~Game();

    void render();

    void handleInputs() const;

private:
    Menu *menu;
    Levels *levels;
    std::unique_ptr<Player> player;

    void displayGUI() const;

    void displayHelp() const;

    void displayPlayerProperties() const;

    std::unique_ptr<Player> initPlayer() const;
};

#endif //GAME_H
