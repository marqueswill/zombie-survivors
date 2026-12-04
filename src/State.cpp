#include "State.h"

State::State() : popRequested(false), quitRequested(false), started(false) {
}

State::~State() {
    objectArray.clear();
}

// Adiciona o objeto ao vetor e retorna um weak_ptr para ele.
// Se o State já foi iniciado, inicia o objeto imediatamente.
std::weak_ptr<GameObject> State::AddObject(GameObject* object) {
    std::shared_ptr<GameObject> ptr(object);
    objectArray.push_back(ptr);

    if (started) {
        object->Start();
    }

    return std::weak_ptr<GameObject>(ptr);
}

// Procura no vetor o shared_ptr que guarda o endereço object e retorna um
// weak_ptr para ele. Retorna um weak_ptr vazio se não encontrar.
std::weak_ptr<GameObject> State::GetObjectPtr(GameObject* object) {
    for (size_t i = 0; i < objectArray.size(); i++) {
        if (objectArray[i].get() == object) {
            return std::weak_ptr<GameObject>(objectArray[i]);
        }
    }

    return std::weak_ptr<GameObject>();
}

// Usada por Game para saber se o estado quer ser desempilhado
bool State::PopRequested() {
    return popRequested;
}

// Usada por Game para saber se o jogo deve ser encerrado
bool State::QuitRequested() {
    return quitRequested;
}

// Inicia todos os objetos que já estão no vetor.
// Loop por índice: objetos podem adicionar outros objetos no Start
void State::StartArray() {
    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Start();
    }

    started = true;
}

void State::UpdateArray(float dt) {
    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Update(dt);
    }
}

void State::RenderArray() {
    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Render();
    }
}