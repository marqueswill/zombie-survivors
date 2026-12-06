#include "TitleState.h"

#include "Camera.h"
#include "Game.h"
#include "InputManager.h"
#include "StageState.h"
#include "components/SpriteRenderer.h"
#include "Text.h"

TitleState::TitleState() {
    GameObject* bg = new GameObject();
    bg->AddComponent(new SpriteRenderer(*bg, "assets/img/Title.png"));
    AddObject(bg);

    // Instrução centralizada na parte de baixo da tela, piscando
    GameObject* instruction = new GameObject();
    Text* text = new Text(*instruction, "assets/font/neodgm.ttf", 40, Text::BLENDED,
                          "Pressione ESPAÇO para começar", {255, 255, 255, 255});
    text->SetBlink(0.8f, 0.4f);
    instruction->AddComponent(text);

    // box.w e box.h só existem depois que o Text cria a textura
    instruction->box.x = 600 - instruction->box.w / 2;
    instruction->box.y = 750 - instruction->box.h / 2;
    AddObject(instruction);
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
