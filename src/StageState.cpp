#include "StageState.h"

#include <cmath>

#include "Camera.h"
#include "Collision.h"
#include "EndState.h"
#include "Game.h"
#include "GameData.h"
#include "GameObjectFactory.h"
#include "InputManager.h"
#include "components/Character.h"
#include "components/Collider.h"

StageState::StageState() {
    AddObject(GameObjectFactory::CreateBackground());

// Borda dos tiles só aparece em build debug, junto com os Colliders
#ifdef DEBUG
    AddObject(GameObjectFactory::CreateTileMap(true));
#else
    AddObject(GameObjectFactory::CreateTileMap(false));
#endif

    // Personagem no centro do mapa, com a câmera seguindo ele
    GameObject* player = GameObjectFactory::CreatePlayer(1280, 1280);
    AddObject(player);
    Camera::Follow(player);

    waveSpawner = AddObject(GameObjectFactory::CreateWaveSpawner());
}

StageState::~StageState() {
    // O player é destruído junto com o estado
    Camera::Unfollow();
}

// Pré-carrega os assets do estado, para não carregar no meio do jogo
void StageState::LoadAssets() {
    backgroundMusic.Open("assets/audio/BGM.wav");
}

// Executado quando o estado é empilhado
void StageState::Start() {
    LoadAssets();
    StartArray();

    backgroundMusic.Play(-1);
}

void StageState::Pause() {
}

void StageState::Resume() {
}

// Trata da atualização do estado das entidades, testes de
// colisões e a checagem relativa ao encerramento da fase
void StageState::Update(float dt) {
    UpdateArray(dt);

    // Testa colisão entre cada par de objetos com Collider, uma vez por par
    for (size_t i = 0; i < objectArray.size(); i++) {
        for (size_t j = i + 1; j < objectArray.size(); j++) {
            // um objeto pode remover o próprio Collider ao colidir
            Collider* colliderA = objectArray[i]->GetComponent<Collider>();
            Collider* colliderB = objectArray[j]->GetComponent<Collider>();

            if (colliderA == nullptr || colliderB == nullptr) {
                continue;
            }

            float angleA = objectArray[i]->angleDeg * M_PI / 180;
            float angleB = objectArray[j]->angleDeg * M_PI / 180;

            if (Collision::IsColliding(colliderA->box, colliderB->box, angleA, angleB)) {
                objectArray[i]->NotifyCollision(*objectArray[j]);
                objectArray[j]->NotifyCollision(*objectArray[i]);
            }
        }
    }

    // Se um objeto foi morto, eu removo ele do array
    for (size_t i = 0; i < objectArray.size();) {
        if (objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
        } else {
            i++;
        }
    }

    // Fechar a janela encerra o jogo; ESC volta para a tela de título
    InputManager& input = InputManager::GetInstance();
    if (input.QuitRequested()) {
        quitRequested = true;
        return;
    }
    if (input.KeyPress(ESCAPE_KEY)) {
        popRequested = true;
        return;
    }

    Camera::Update(dt);

    // Derrota: o player morreu (e já foi removido depois da animação de morte)
    // Vitória: o WaveSpawner se deletou porque as waves acabaram
    if (Character::player == nullptr || waveSpawner.expired()) {
        GameData::playerVictory = (Character::player != nullptr);
        popRequested = true;
        Game::GetInstance().Push(new EndState());
    }
}

void StageState::Render() {
    RenderArray();
}
