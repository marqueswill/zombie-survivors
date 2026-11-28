#include "GameObject.h"

#include "components/Component.h"

GameObject::GameObject() : started(false), angleDeg(0), isDead(false) {
    box = Rect();
    components = {};
};

GameObject::~GameObject() {
    // Faz delete de trás pra frente
    for (auto it = components.rbegin(); it != components.rend(); ++it) {
        delete *it;
    }

    components.clear();
};

// Chama o Start de todos os componentes. Executado uma única vez.
void GameObject::Start() {
    for (size_t i = 0; i < components.size(); i++) {
        components[i]->Start();
    }

    started = true;
}

// Percorre o vetor de componentes chamando o Update(dt) dos mesmos.
void GameObject::Update(float dt) {
    for (size_t i = 0; i < components.size(); i++) {
        components[i]->Update(dt);
    }
}

// Percorre o vetor de componentes chamando o Render dos mesmos
void GameObject::Render() {
    for (auto& cpt : components) {
        cpt->Render();
    }
}

// Retorna isDead
bool GameObject::IsDead() {
    return isDead;
}

// Atribui verdadeiro a isDead
void GameObject::RequestDelete() {
    isDead = true;
}

// Avisa todos os componentes de que este objeto colidiu com other
void GameObject::NotifyCollision(GameObject& other) {
    for (size_t i = 0; i < components.size(); i++) {
        components[i]->NotifyCollision(other);
    }
}

// Adiciona o componente ao vetor de componentes
void GameObject::AddComponent(Component* cpt) {
    components.push_back(cpt);

    // Se o objeto já foi iniciado, o componente novo precisa ser iniciado agora
    if (started) {
        cpt->Start();
    }
}

// Remove o componente do vetor de componentes se ele estiver lá
void GameObject::RemoveComponent(Component* targetCpt) {
    components.erase(std::remove(components.begin(), components.end(), targetCpt), components.end());
}