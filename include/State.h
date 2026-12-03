#ifndef STATE_H
#define STATE_H

#include <memory>
#include <vector>

#include "GameObject.h"

// State é um "estado da tela de jogo": tela de título, a fase em si,
// tela de fim de jogo, etc. Agora é uma interface: cada tela herda dela
// e implementa a própria lógica. Game guarda uma pilha de States.
class State {
   public:
    State();
    virtual ~State();

    virtual void LoadAssets() = 0;
    virtual void Update(float dt) = 0;
    virtual void Render() = 0;

    virtual void Start() = 0;   // Quando o estado é empilhado
    virtual void Pause() = 0;   // Quando outro estado é empilhado por cima dele
    virtual void Resume() = 0;  // Quando o estado de cima é desempilhado

    virtual std::weak_ptr<GameObject> AddObject(GameObject* object);
    virtual std::weak_ptr<GameObject> GetObjectPtr(GameObject* object);

    bool PopRequested();
    bool QuitRequested();

   protected:
    void StartArray();
    virtual void UpdateArray(float dt);
    virtual void RenderArray();

    bool popRequested;
    bool quitRequested;
    bool started;

    std::vector<std::shared_ptr<GameObject>> objectArray;
};

#endif