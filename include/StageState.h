#ifndef STAGESTATE_H
#define STAGESTATE_H

#include <memory>

#include "Music.h"
#include "State.h"

// Estado da fase: o jogo em si (antigo State)
class StageState : public State {
   public:
    StageState();
    ~StageState();

    void LoadAssets();
    void Update(float dt);
    void Render();

    void Start();
    void Pause();
    void Resume();

   private:
    Music backgroundMusic;
    std::weak_ptr<GameObject> waveSpawner;  // Expira quando acabam as waves
};

#endif
