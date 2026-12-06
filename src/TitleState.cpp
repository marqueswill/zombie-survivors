#include "TitleState.h"

#include "Camera.h"
#include "Game.h"
#include "InputManager.h"
#include "StageState.h"
#include "components/SpriteRenderer.h"

TitleState::TitleState() {
    GameObject* bg = new GameObject();
    bg->AddComponent(new SpriteRenderer(*bg, "assets/img/Title.png"));
    AddObject(bg);
}

TitleState::~TitleState() {
}

void TitleState::LoadAssets() {
}

void TitleState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
        return;
    }

    if (input.KeyPress(SPACE_KEY)) {
        Game::GetInstance().Push(new StageState());
    }

    UpdateArray(dt);
}

void TitleState::Render() {
    RenderArray();
}

void TitleState::Start() {
    LoadAssets();
    StartArray();

    // A tela de título não usa câmera
    Camera::pos = Vec2(0, 0);
}

void TitleState::Pause() {
}

// Ao voltar do jogo, a câmera ainda está onde o player estava
void TitleState::Resume() {
    Camera::pos = Vec2(0, 0);
}
