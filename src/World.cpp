#include "World.h"
#include <GL/freeglut.h>
#include <cstdlib>

World::World() {}

void World::init() {
    createModels();
    initParticles();

    m_gameObjects.clear();

    m_gameObjects.emplace_back(&m_models["hut"], Vector3(2, 0, 0));
    m_gameObjects.emplace_back(&m_models["tree_style1"], Vector3(-5, 0, -8));
    m_gameObjects.emplace_back(&m_models["tree_style2"], Vector3(10, 0, -12));
    m_gameObjects.emplace_back(&m_models["tree_style1"], Vector3(12, 0, 4));
    m_gameObjects.emplace_back(&m_models["tree_style2"], Vector3(-8, 0, 15));
    m_gameObjects.emplace_back(&m_models["bush"], Vector3(4, 0, 8));
    m_gameObjects.emplace_back(&m_models["rock"], Vector3(7, 0, 7));
    m_gameObjects.emplace_back(&m_models["bush"], Vector3(-6, 0, -4));
    m_gameObjects.emplace_back(&m_models["rock"], Vector3(-8, 0, -7));
    m_gameObjects.emplace_back(&m_models["rock"], Vector3(11, 0, 10));

    m_gameObjects.emplace_back(&m_models["platform_rock"], Vector3(20, 0, 20));
    m_gameObjects.emplace_back(&m_models["platform_rock"], Vector3(23, 0, 20));
    m_gameObjects.emplace_back(&m_models["platform_rock"], Vector3(20, 0, 23));
    m_gameObjects.emplace_back(&m_models["lighthouse_base"], Vector3(20, 1, 20));
    m_gameObjects.emplace_back(&m_models["platform"], Vector3(20, 3.5, 23));
    m_gameObjects.emplace_back(&m_models["platform"], Vector3(17, 6, 23));
    m_gameObjects.emplace_back(&m_models["lighthouse_top"], Vector3(20, 8.5, 20));
    m_gameObjects.emplace_back(&m_models["switch_off"], &m_models["switch_on"], Vector3(20, 10.5, 20), ObjectType::SWITCH);

    m_gameObjects.emplace_back(&m_models["lighthouse_base"], Vector3(0, 0, -30));
    m_gameObjects.emplace_back(&m_models["platform"], Vector3(3, 2.0, -30));
    m_gameObjects.emplace_back(&m_models["platform"], Vector3(0, 4.0, -33));
    m_gameObjects.emplace_back(&m_models["lighthouse_top"], Vector3(0, 6.0, -30));
    m_gameObjects.emplace_back(&m_models["switch_off"], &m_models["switch_on"], Vector3(0, 8, -30), ObjectType::SWITCH);

    m_gameObjects.emplace_back(&m_models["lighthouse_base"], Vector3(-30, 0, 0));
    m_gameObjects.emplace_back(&m_models["platform"], Vector3(-33, 3, 0));
    m_gameObjects.emplace_back(&m_models["platform"], Vector3(-30, 6, 3));
    m_gameObjects.emplace_back(&m_models["lighthouse_top"], Vector3(-30, 9, 0));
    m_gameObjects.emplace_back(&m_models["switch_off"], &m_models["switch_on"], Vector3(-30, 11, 0), ObjectType::SWITCH);
}

void World::createModels() {
    m_models.clear();
    VoxelModel tree1;
    tree1.addVoxel(Voxel({0, 2.0f, 0}, {1, 4, 1}, {0.4f, 0.25f, 0.15f}), {{-0.5f,0,-0.5f},{0.5f,4,0.5f}});
    tree1.addVoxel(Voxel({0, 5.0f, 0}, {4, 3, 4}, {0.1f, 0.5f, 0.1f}), {{-2,4,-2},{2,7,2}});
    tree1.addVoxel(Voxel({0, 6.0f, 0}, {3, 2, 3}, {0.2f, 0.6f, 0.2f}), {{-1.5,5.5,-1.5},{1.5,7.5,1.5}});
    tree1.finalize();
    m_models["tree_style1"] = tree1;
    VoxelModel tree2;
    tree2.addVoxel(Voxel({0, 3.0f, 0}, {1, 6, 1}, {0.3f, 0.2f, 0.1f}), {{-0.5f,0,-0.5f},{0.5f,6,0.5f}});
    tree2.addVoxel(Voxel({0, 4.0f, 0}, {4, 2, 4}, {0.1f, 0.4f, 0.1f}), {{-2,3,-2},{2,5,2}});
    tree2.addVoxel(Voxel({0, 6.0f, 0}, {3, 2, 3}, {0.1f, 0.45f, 0.1f}), {{-1.5,5,-1.5},{1.5,7,1.5}});
    tree2.addVoxel(Voxel({0, 8.0f, 0}, {2, 2, 2}, {0.15f, 0.5f, 0.15f}), {{-1,7,-1},{1,9,1}});
    tree2.finalize();
    m_models["tree_style2"] = tree2;
    VoxelModel hut;
    hut.addVoxel(Voxel({0, 0.5f, 0}, {6, 1, 5}, {0.3f, 0.2f, 0.1f}), {{-3,0,-2.5},{3,1,2.5}});
    hut.addVoxel(Voxel({-2.5f, 2.5f, 0}, {1, 3, 5}, {0.5f, 0.35f, 0.2f}), {{-3,1,-2.5},{-2,4,2.5}});
    hut.addVoxel(Voxel({2.5f, 2.5f, 0}, {1, 3, 5}, {0.5f, 0.35f, 0.2f}), {{2,1,-2.5},{3,4,2.5}});
    hut.addVoxel(Voxel({0, 2.5f, -2.0f}, {6, 3, 1}, {0.5f, 0.35f, 0.2f}), {{-3,1,-2.5},{3,4,-1.5}});
    hut.addVoxel(Voxel({0, 3.0f, 2.0f}, {6, 2, 1}, {0.5f, 0.35f, 0.2f}), {{-3,2,1.5},{3,4,2.5}});
    hut.addVoxel(Voxel({-1.5f, 1.5f, 2.0f}, {3, 1, 1}, {0.5f, 0.35f, 0.2f}), {{-3,1,1.5},{0,2,2.5}});
    hut.addVoxel(Voxel({1.5f, 1.5f, 2.0f}, {3, 1, 1}, {0.5f, 0.35f, 0.2f}), {{0,1,1.5},{3,2,2.5}});
    hut.addVoxel(Voxel({0, 4.5f, 0}, {7, 1, 6}, {0.25f, 0.15f, 0.05f}), {{-3.5,4,-3},{3.5,5,3}});
    hut.finalize();
    m_models["hut"] = hut;
    VoxelModel bush;
    bush.addVoxel(Voxel({0, 0.5f, 0}, {2, 1, 2}, {0.1f, 0.3f, 0.1f}), {{-1,0,-1},{1,1,1}});
    bush.addVoxel(Voxel({0.5, 1.0f, 0.5}, {1, 1, 1}, {0.15f, 0.4f, 0.15f}), {{0,0.5,0},{1,1.5,1}});
    bush.finalize();
    m_models["bush"] = bush;
    VoxelModel rock;
    rock.addVoxel(Voxel({0, 0.4f, 0}, {1.5, 0.8, 1.2}, {0.4f, 0.4f, 0.4f}), {{-0.75f,0,-0.6f},{0.75f,0.8,0.6f}});
    rock.addVoxel(Voxel({-0.4, 0.25f, 0.4}, {0.8, 0.5, 0.8}, {0.35f, 0.35f, 0.35f}), {{-0.8f,0,0},{0,0.5,0.8f}});
    rock.finalize();
    m_models["rock"] = rock;
    VoxelModel lighthouseBase;
    lighthouseBase.addVoxel(Voxel({0, 0.5f, 0}, {2, 1, 2}, {0.6f, 0.6f, 0.6f}), {{ -1.f, 0, -1.f }, { 1.f, 1, 1.f }});
    lighthouseBase.finalize();
    m_models["lighthouse_base"] = lighthouseBase;
    VoxelModel lighthouseTop;
    lighthouseTop.addVoxel(Voxel({0, 0.5f, 0}, {1.5, 1, 1.5}, {0.5f, 0.5f, 0.5f}), {{ -0.75f, 0, -0.75f }, { 0.75f, 1, 0.75f }});
    lighthouseTop.finalize();
    m_models["lighthouse_top"] = lighthouseTop;
    VoxelModel platform;
    platform.addVoxel(Voxel({0, 0.125f, 0}, {2.5, 0.25, 2.5}, {0.7f, 0.7f, 0.7f}), {{ -1.25f, 0, -1.25f }, { 1.25f, 0.25, 1.25f }});
    platform.finalize();
    m_models["platform"] = platform;
    VoxelModel rockPlatform;
    rockPlatform.addVoxel(Voxel({0, 0.5f, 0}, {4, 1, 4}, {0.5f, 0.5f, 0.45f}), {{ -2.f, 0, -2.f }, { 2.f, 1, 2.f }});
    rockPlatform.finalize();
    m_models["platform_rock"] = rockPlatform;
    VoxelModel switchOff;
    switchOff.addVoxel(Voxel({0, 0.25f, 0}, {0.5, 0.5, 0.5}, {0.3f, 0.1f, 0.1f}), {{ -0.25f, 0, -0.25f }, { 0.25f, 0.5f, 0.25f }});
    switchOff.finalize();
    m_models["switch_off"] = switchOff;
    VoxelModel switchOn;
    switchOn.addVoxel(Voxel({0, 0.25f, 0}, {0.5, 0.5, 0.5}, {0.8f, 0.5f, 0.2f}), {{ -0.25f, 0, -0.25f }, { 0.25f, 0.5f, 0.25f }});
    switchOn.addVoxel(Voxel({0, 0.6f, 0}, {0.2f, 0.2, 0.2f}, {1.0f, 0.6f, 0.0f}), {{ -0.1f, 0.5f, -0.1f }, { 0.1f, 0.7f, 0.1f }});
    switchOn.addVoxel(Voxel({0, 0.8f, 0}, {0.2f, 0.2, 0.2f}, {1.0f, 1.0f, 0.5f}), {{ -0.1f, 0.7f, -0.1f }, { 0.1f, 0.9f, 0.1f }});
    switchOn.finalize();
    m_models["switch_on"] = switchOn;
}

void World::update(float deltaTime) {
    updateParticles(deltaTime);
}

const std::vector<GameObject>& World::getGameObjects() const {
    return m_gameObjects;
}

std::vector<GameObject>& World::getGameObjects() {
    return m_gameObjects;
}

void World::render() const {
    drawGroundPlane();
    // drawWater(); // REMOVED
    for (const auto& obj : m_gameObjects) {
        obj.render();
    }
    renderParticles();
}

void World::drawGroundPlane() const {
    const float size = 50.0f;
    const int divisions = 50;
    const float step = size * 2.0f / divisions;
    const float start = -size;

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);

    for (int z = 0; z < divisions; ++z) {
        for (int x = 0; x < divisions; ++x) {
            float noise = (float)(((x * 199) ^ (z * 313)) % 100) / 1000.0f;
            float r = 0.2f + noise * 1.5f;
            float g = 0.5f + noise;
            float b = 0.2f + noise * 1.5f;
            glColor3f(r, g, b);

            float x_pos = start + x * step;
            float z_pos = start + z * step;
            glVertex3f(x_pos, 0.0f, z_pos);
            glVertex3f(x_pos + step, 0.0f, z_pos);
            glVertex3f(x_pos + step, 0.0f, z_pos + step);
            glVertex3f(x_pos, 0.0f, z_pos + step);
        }
    }
    glEnd();
}

// --- REMOVED: drawWater() function is no longer needed ---

void World::initParticles() {
    m_particles.resize(100);
    for (auto& p : m_particles) {
        spawnParticle(p);
    }
}

void World::updateParticles(float deltaTime) {
    for (auto& p : m_particles) {
        p.lifetime -= deltaTime;
        if (p.lifetime <= 0) {
            spawnParticle(p);
        }
        p.position = p.position + (p.velocity * deltaTime);
        p.velocity.y += std::sin(p.lifetime * 5.0f) * 0.01f;
    }
}

void World::renderParticles() const {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDisable(GL_DEPTH_TEST);

    glPointSize(4.0f);
    glBegin(GL_POINTS);
    for (const auto& p : m_particles) {
        float alpha = p.lifetime / 5.0f;
        glColor4f(p.color.x, p.color.y, p.color.z, alpha);
        glVertex3f(p.position.x, p.position.y, p.position.z);
    }
    glEnd();

    glEnable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LIGHTING);
}

void World::spawnParticle(Particle& particle) {
    particle.position.x = (rand() % 1000 / 1000.0f) * 60.0f - 30.0f;
    particle.position.z = (rand() % 1000 / 1000.0f) * 60.0f - 30.0f;
    particle.position.y = (rand() % 1000 / 1000.0f) * 4.0f + 1.0f;

    particle.velocity.x = (rand() % 1000 / 1000.0f - 0.5f) * 0.5f;
    particle.velocity.y = (rand() % 1000 / 1000.0f - 0.5f) * 0.5f;
    particle.velocity.z = (rand() % 1000 / 1000.0f - 0.5f) * 0.5f;

    particle.color = {0.8f, 1.0f, 0.6f};
    particle.lifetime = (rand() % 1000 / 1000.0f) * 5.0f;
}
