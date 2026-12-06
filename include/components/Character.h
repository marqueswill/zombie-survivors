#ifndef CHARACTER_H
#define CHARACTER_H

#include <memory>
#include <queue>
#include <string>

#include "GameObject.h"
#include "Sound.h"
#include "Timer.h"
#include "Vec2.h"
#include "components/Component.h"

// Limites do mapa: retângulo 1280x1536 começando em (640, 512)
#define MAP_MIN_X 640.0f
#define MAP_MIN_Y 512.0f
#define MAP_MAX_X (MAP_MIN_X + 1280.0f)
#define MAP_MAX_Y (MAP_MIN_Y + 1536.0f)

// Personagem do jogo. Não lê input diretamente: recebe comandos (Command)
// por Issue, que são executados no Update na ordem em que chegaram.
class Character : public Component {
   public:
    // Ação que pode ser dada ao personagem
    class Command {
       public:
        enum CommandType { MOVE,
                           SHOOT,
                           AIM };

        Command(CommandType type, float x, float y);

        CommandType type;
        Vec2 pos;  // MOVE: direção do movimento. SHOOT: alvo no mundo.
    };

    Character(GameObject& associated, std::string sprite);
    ~Character();

    void Start();
    void Update(float dt);
    void Render();
    void NotifyCollision(GameObject& other);
    Vec2 GetPosition();  // Centro do personagem no mundo

    void Issue(Command task);

    // Ponteiro para o personagem do jogador, para os outros objetos o encontrarem
    static Character* player;

   private:
    void TakeDamage(int damage);

    std::weak_ptr<GameObject> gun;
    std::queue<Command> taskQueue;
    Vec2 speed;
    float linearSpeed;
    int hp;
    Timer deathTimer;
    Timer damageCooldown;  // Evita tomar dano de Zombie todo frame
    Sound hitSound;
    Sound deathSound;
    bool facingLeft;
};

#endif