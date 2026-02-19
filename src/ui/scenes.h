//
// Created by Lukyn on 06.12.2024.
//

#ifndef SCENES_H
#define SCENES_H
#include "../domain/entities/player.h"
#include "../domain/value_objects/items/armor.h"
#include "../domain/value_objects/items/potion.h"
#include "../domain/value_objects/items/weapon.h"

class Scenes {
    int m_currentScene;

public:
    Scenes();

    void printScenes() const;

    void printEndGame() const;

    void setCurrentScene(int currentScene);

    void incrementCurrentScene();

    int getCurrentScene() const;

    //Scene text
    void continueHint() const;

    void prologText1() const;

    void prologText2() const;

    void prologText3() const;

    void prologText4() const;

    //Scene arts
    void prologArt1() const;

    void prologArt2() const;

    void prologArt3() const;

    void prologArt4() const;

    //Whole cutscenes
    void sceneProlog1() const;

    void sceneProlog2() const;

    void sceneProlog3() const;

    void sceneProlog4() const;

    //END of GAME scenes
    void sceneDeathScreen() const;

    void sceneBossDefeat() const;

    void sceneTheEnd() const;

    void sceneCredits() const;

    //Menu scenes
    void sceneHeaderMenu() const;

    void sceneSmallHeaderMenu() const;

    void sceneMainSelectedPlay() const;

    void sceneMainSelectedCredits() const;

    void sceneMainSelectedHTP() const;

    void sceneMainSelectedExit() const;

    void sceneCreditsMenu() const;

    void sceneHTPMenu() const;

    void sceneRoleSelectedWarrior() const;

    void sceneRoleSelectedArcher() const;

    void sceneRoleSelectedMage() const;
};

#endif //SCENES_H
