#include "Game.h"

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#define INCLUDE_SDL_TTF

#include <cstdlib>
#include <ctime>

#include "Resources.h"
#include "SDL_include.h"
// Inicialização variáveis estáticas
Game* Game::instance = nullptr;

// Métodos

Game::Game(std::string title, int width, int height) {
    if (instance != nullptr) {  // Garante que só exista um objeto dessa classe
        return;
    }

    instance = this;

    // Semente para os números aleatórios (posição de spawn dos inimigos)
    srand(time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0) {
        std::cerr << "Erro ao inicializar SDL: " << SDL_GetError() << std::endl;
    }

    int imgFlags = IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_TIF;
    if ((IMG_Init(imgFlags) & imgFlags) == 0) {
        std::cerr << "Erro ao inicializar SDL_image: " << IMG_GetError() << std::endl;
    }

    int mixFlags = MIX_INIT_FLAC | MIX_INIT_MP3 | MIX_INIT_OGG;
    if ((Mix_Init(mixFlags) & mixFlags) == 0) {
        std::cerr << "Erro ao inicializar SDL_mixer: " << Mix_GetError() << std::endl;
    }

    if (TTF_Init() != 0) {
        std::cerr << "Erro ao inicializar SDL_ttf: " << TTF_GetError() << std::endl;
    }

    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) != 0) {
        std::cerr << "Erro ao abrir áudio: " << Mix_GetError() << std::endl;
    }

    Mix_AllocateChannels(32);

    window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
    if (window == nullptr) {
        std::cerr << "Erro ao criar janela: " << SDL_GetError() << std::endl;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cerr << "Erro ao criar renderizador: " << SDL_GetError() << std::endl;
    }

    storedState = nullptr;
    input = &InputManager::GetInstance();
    frameStart = SDL_GetTicks();
    dt = 0.0f;
}

Game::~Game() {
    if (storedState != nullptr) {
        delete storedState;
        storedState = nullptr;
    }

    // Os estados precisam ser destruídos antes de liberar os recursos
    while (!stateStack.empty()) {
        stateStack.pop();
    }

    Resources::ClearImages();
    Resources::ClearMusics();
    Resources::ClearSounds();
    Resources::ClearFonts();

    if (renderer != nullptr) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if (window != nullptr) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    /* Fecha todas (em ordem inversa de inicialização)*/
    Mix_CloseAudio();
    TTF_Quit();
    Mix_Quit();
    IMG_Quit();
    SDL_Quit();

    instance = nullptr;
}

// Guarda o estado para ser empilhado no começo do próximo frame.
// A maioria dos Push acontece no meio do Update do estado atual.
void Game::Push(State* state) {
    storedState = state;
}

// Main game loop com a pilha de estados. Só o estado do topo é
// atualizado e renderizado.
void Game::Run() {
    // Estado inicial, dado pela main
    if (storedState == nullptr) {
        return;
    }

    stateStack.emplace(storedState);
    storedState = nullptr;
    stateStack.top()->Start();

    while (!stateStack.empty() && !stateStack.top()->QuitRequested()) {
        // Primeiro desempilha, depois empilha: as duas coisas podem
        // acontecer no mesmo frame (ex.: StageState -> EndState)
        if (stateStack.top()->PopRequested()) {
            stateStack.pop();

            if (!stateStack.empty()) {
                stateStack.top()->Resume();
            }
        }

        if (storedState != nullptr) {
            if (!stateStack.empty()) {
                stateStack.top()->Pause();
            }

            // Empilha antes do Start: objetos que chamam GetCurrentState()
            // no Start (ex.: Character criando a Gun) precisam achar o novo estado
            stateStack.emplace(storedState);
            storedState = nullptr;
            stateStack.top()->Start();
        }

        if (stateStack.empty()) {
            break;
        }

        CalculateDeltaTime();

        input->Update();
        stateStack.top()->Update(dt);

        SDL_RenderClear(renderer);
        stateStack.top()->Render();
        SDL_RenderPresent(renderer);

        SDL_Delay(33);
    }

    // Se saiu por quit, ainda há estados na pilha
    while (!stateStack.empty()) {
        stateStack.pop();
    }

    Resources::ClearImages();
    Resources::ClearMusics();
    Resources::ClearSounds();
    Resources::ClearFonts();
}

// Retorna o membro renderer.
SDL_Renderer* Game::GetRenderer() {
    return renderer;
}

// Retorna o estado do topo da pilha
State& Game::GetCurrentState() {
    return *stateStack.top();
}

// Força o padrão singleton para classe Game
Game& Game::GetInstance() {
    if (instance == nullptr) {  // se não foi instanciado
        instance = new Game("221020940", 1200, 900);
    }

    return *instance;
}

float Game::GetDeltaTime() {
    return dt;
}

void Game::CalculateDeltaTime() {
    Uint32 currentFrame = SDL_GetTicks();
    dt = (currentFrame - frameStart) / 1000.0f;
    frameStart = currentFrame;
}
