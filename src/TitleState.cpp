#include "TitleState.h"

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
}

void TitleState::Pause() {
}

void TitleState::Resume() {
}
