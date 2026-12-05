#include "Game.h"
#include "StageState.h"

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    Game& game = Game::GetInstance();
    game.Push(new StageState());
    game.Run();

    return 0;
}