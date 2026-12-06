#include "components/WaveSpawner.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "Camera.h"
#include "Game.h"
#include "GameObjectFactory.h"
#include "components/AIController.h"
#include "components/Zombie.h"
#include "components/Character.h"

// Distância do centro da tela onde os inimigos nascem.
// A janela é 1200x900, então metade da diagonal é 750.
#define SPAWN_DISTANCE 800.0f

// Ponto em uma direção aleatória, longe o bastante do centro da tela
// para o inimigo não aparecer na frente do jogador
Vec2 WaveSpawner::RandomSpawnPosition() {
    Vec2 screenCenter = Camera::pos + Vec2(600, 450);
    float angle = (rand() / (float)RAND_MAX) * 2 * M_PI;

    return screenCenter + Vec2(SPAWN_DISTANCE, 0).rotate(angle);
}

WaveSpawner::WaveSpawner(GameObject& associated)
    : Component(associated), zombieCounter(0), currentWave(0) {
    waves.push_back(Wave(5, 1.5f));
    waves.push_back(Wave(8, 1.0f));
    waves.push_back(Wave(12, 0.7f, 2));
    waves.push_back(Wave(20, 0.4f, 3));
}

void WaveSpawner::Update(float dt) {
    if (Character::player == nullptr) {
        return;
    }

    zombieCooldownTimer.Update(dt);

    Wave& wave = waves[currentWave];

    State& state = Game::GetInstance().GetCurrentState();

    if (zombieCounter < wave.zombies) {
        if (zombieCooldownTimer.Get() >= wave.cooldown) {
            // NPCs da wave chegam junto com o primeiro zumbi
            if (zombieCounter == 0) {
                for (int i = 0; i < wave.npcs; i++) {
                    Vec2 pos = RandomSpawnPosition();

                    // NPCs são Characters e ficam presos no mapa: se nascessem
                    // fora, pulariam para a borda no primeiro movimento
                    pos.x = std::max(MAP_MIN_X, std::min(pos.x, MAP_MAX_X));
                    pos.y = std::max(MAP_MIN_Y, std::min(pos.y, MAP_MAX_Y));

                    state.AddObject(GameObjectFactory::CreateNPC(pos.x, pos.y));
                }
            }

            Vec2 pos = RandomSpawnPosition();
            state.AddObject(GameObjectFactory::CreateZombie(pos.x, pos.y));

            zombieCounter++;
            zombieCooldownTimer.Restart();
        }
        return;
    }

    // Todos os zumbis da wave já nasceram: espera não sobrar inimigo
    if (Zombie::zombieCount > 0 || AIController::npcCounter > 0) {
        return;
    }

    currentWave++;
    zombieCounter = 0;
    zombieCooldownTimer.Restart();

    if (currentWave >= (int)waves.size()) {
        associated.RequestDelete();
    }
}

void WaveSpawner::Render() {
}
