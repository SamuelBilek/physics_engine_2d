#include "World.h"
#include "../Graphics.h"
#include "Body.h"
#include "CollisionDetection.h"
#include "Constants.h"
#include "Contact.h"

#include <memory>
#include <vector>

World::World(float gravity) : m_G{gravity}
{
}

void World::AddBody(std::unique_ptr<Body> body)
{
    m_bodies.push_back(std::move(body));
}
std::vector<std::unique_ptr<Body>>& World::GetBodies()
{
    return m_bodies;
}
void World::AddForce(const Vec2& force)
{
    m_forces.push_back(force);
}
void World::AddTorque(float torque)
{
    m_torques.push_back(torque);
}

void World::Update(float dt)
{
    for (auto& body : m_bodies)
    {
        Vec2 weightForce{0.0f, body->mass * m_G * static_cast<float>(Constants::PIXELS_PER_METER)};
        body->AddForce(weightForce);

        for (auto& force : m_forces)
        {
            body->AddForce(force);
        }

        for (auto& torque : m_torques)
        {
            body->AddTorque(torque);
        }
    }

    for (auto& body : m_bodies)
    {
        body->Update(dt);
    }

    CheckCollisions();
}

void World::CheckCollisions()
{
    for (std::size_t i{0}; i <= m_bodies.size() - 1; ++i)
    {
        for (std::size_t j{i + 1}; j < m_bodies.size(); ++j)
        {
            auto& bodyA{*m_bodies[i]};
            auto& bodyB{*m_bodies[j]};
            Contact contact{};
            if (CollisionDetection::IsColliding(bodyA, bodyB, contact))
            {
                contact.ResolveCollision();
            }
        }
    }
}