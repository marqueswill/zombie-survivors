#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "GameObject.h"
#include "Sound.h"
#include "Timer.h"
#include "components/Component.h"

class Zombie : public Component {
   public:
    Zombie(GameObject& associated);
    ~Zombie();

    void Start();
    void Damage(int damage);
    void Update(float dt);
    void Render();
    void NotifyCollision(GameObject& other);

    // Quantidade de zumbis existentes, para o WaveSpawner saber quando a wave acabou
    static int zombieCount;

   private:
    int hitpoints;
    Sound deathSound;
    Sound hit0Sound;
    bool dead = false;
    bool hit = false;
    Timer hitTimer;
    Timer deathTimer;
    bool facingLeft = false;
};

#endif