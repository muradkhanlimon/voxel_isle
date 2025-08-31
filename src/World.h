#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <map>
#include <string>
#include "GameObject.h"
#include "VoxelModel.h"

// Particle struct for our firefly system
struct Particle {
    Vector3 position;
    Vector3 velocity;
    Vector3 color;
    float lifetime;
};

class World {
public:
    World();
    void init();
    void update(float deltaTime);
    void render() const;

    const std::vector<GameObject>& getGameObjects() const;
    std::vector<GameObject>& getGameObjects();

private:
    void createModels();
    void drawGroundPlane() const;
    // void drawWater() const; // REMOVED

    // Particle system methods
    void initParticles();
    void updateParticles(float deltaTime);
    void renderParticles() const;
    void spawnParticle(Particle& particle);

    std::map<std::string, VoxelModel> m_models;
    std::vector<GameObject> m_gameObjects;

    std::vector<Particle> m_particles;
};

#endif // WORLD_H
