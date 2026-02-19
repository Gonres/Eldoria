#ifndef GAMERPG_ADD_PLAYER_H
#define GAMERPG_ADD_PLAYER_H
#include "command.h"
#include "../domain/value_objects/role.h"
#include "../map/map.h"

class AddPlayer final : public Command {
public:
    AddPlayer(Map *map, Role role);

private:
    Map *map;
    Role role;

    void execute() override;
};

#endif //GAMERPG_ADD_PLAYER_H
