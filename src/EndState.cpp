#include "EndState.h"

#include "Camera.h"
#include "Game.h"
#include "GameData.h"
#include "InputManager.h"
#include "TitleState.h"
#include "components/SpriteRenderer.h"
#include "Text.h"

EndState::EndState() {
    GameObject* bg = new GameObject();
    if (GameData::playerVictory) {
        bg->AddComponent(new SpriteRenderer(*bg, "assets/img/Win.png"));
    } else {
        bg->AddComponent(new SpriteRenderer(*bg, "assets/img/Lose.png"));
    }
    AddObject(bg);

    GameObject* instruction = new GameObject();
    Text* text = new Text(*instruction, "assets/font/neodgm.ttf", 32, Text::BLENDED,
                          "ESC para sair, ESPAÇO para jogar de novo", {255, 255, 255, 255});
    text->SetBlink(0.8f, 0.4f);
    instruction->AddComponent(text);
    instruction->box.x = 600 - instruction->box.w / 2;
    instruction->box.y = 820 - instruction->box.h / 2;
    AddObject(instruction);

    if (GameData::playerVictory) {
        backgroundMusic.Open("assets/audio/endStateWin.ogg");
    } else {
        backgroundMusic.Open("assets/audio/endStateLose.ogg");
    }
}

EndState::~EndState() {
}

void EndState::LoadAssets() {
}

void EndState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
        return;
    }

    // Joga de novo, a partir da tela de título
    if (input.KeyPress(SPACE_KEY)) {
        popRequested = true;
        Game::GetInstance().Push(new TitleState());
        return;
    }

    UpdateArray(dt);
}

void EndState::Render() {
    RenderArray();
}

// A música só começa aqui: se tocasse no construtor, o StageState
// (desempilhado depois) pararia ela ao destruir a própria Music
void EndState::Start() {
    LoadAssets();
    StartArray();

    Camera::pos = Vec2(0, 0);
    backgroundMusic.Play(-1);
}

void EndState::Pause() {
}

void EndState::Resume() {
}
