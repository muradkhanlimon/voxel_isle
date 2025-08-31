#include "../src/Game.h"

int main(int argc, char** argv) {
    // Create the single Game instance
    Game voxelIsleGame;

    // Run the game. This will initialize GLUT and enter the main loop.
    voxelIsleGame.run(argc, argv);

    return 0;
}
