#ifndef ENDSTATE_H
#define ENDSTATE_H

#include "Music.h"
#include "State.h"

// Tela de fim de jogo: vitória ou derrota, de acordo com GameData
class EndState : public State {
   public:
    EndState();
    ~EndState();

    void LoadAssets();
    void Update(float dt);
    void Render();

    void Start();
    void Pause();
    void Resume();

   private:
    Music backgroundMusic;
};

#endif