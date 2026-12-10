#pragma once

#include "Body.h"
#include <memory>
#include <vector>

class World
{
  private:
    float m_G{};
    std::vector<std::unique_ptr<Body>> m_bodies{};
    std::vector<Vec2> m_forces{};
    std::vector<float> m_torques{};

    bool m_debug{false};

  public:
    World(float gravity);

    void AddBody(std::unique_ptr<Body> body);
    std::vector<std::unique_ptr<Body>>& GetBodies();
    void AddForce(const Vec2& force);
    void AddTorque(float torque);

    void Update(float dt);

    void CheckCollisions();
};