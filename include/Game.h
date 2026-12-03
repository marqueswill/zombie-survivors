#ifndef GAME_H
#define GAME_H

#define INCLUDE_SDL

#include <iostream>
#include <memory>
#include <stack>
#include <string>

#include "InputManager.h"
#include "SDL_include.h"
#include "State.h"

// Game é responsável por inicializar recursos, rodar o loop principal do
// jogo e liberar os recursos quando o jogo for encerrado.
//
// Agora Game guarda uma pilha de estados: só o estado do topo é
// atualizado e renderizado.
class Game {
   public:
    ~Game();

    static Game& GetInstance();
    SDL_Renderer* GetRenderer();
    State& GetCurrentState();

    void Push(State* state);
    void Run();

    float GetDeltaTime();

   private:
    Game(std::string title, int width, int height);
    void CalculateDeltaTime();

    Uint32 frameStart;
    float dt;

    static Game* instance;
    State* storedState;  // Estado esperando para ser empilhado no próximo frame
    SDL_Window* window;
    SDL_Renderer* renderer;
    InputManager* input;
    std::stack<std::unique_ptr<State>> stateStack;
};

#endif