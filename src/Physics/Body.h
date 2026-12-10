#pragma once

#include "Shape.h"
#include "Vec2.h"
#include <SDL.h>
#include <SDL_image.h>
#include <memory>

struct Body
{
    std::unique_ptr<Shape> shape{nullptr};

    // Linear motion
    Vec2 position{};
    Vec2 velocity{};
    Vec2 acceleration{};

    // Angular motion
    float rotation{};
    float angularVelocity{};
    float angularAcceleration{};

    // Forces and torque
    Vec2 sumForces{};
    float sumTorque{};

    // Mass and Moment of Inertia
    float mass{1.0f};
    float invMass{1.0f};
    float momentOfInertia{};
    float invMomentOfInertia{};

    // Coefficient of restitution (elasticity)
    float restitution{1.0f};

    float friction{0.7};
    uint32_t color{0xFFFFFFFF};

    SDL_Texture* texture{nullptr};

    Body(const Shape& shape, float x, float y, float mass);
    ~Body();
    void SetTexture(const char* fileName);

    bool IsStatic() const;

    void AddForce(const Vec2& force);
    void AddTorque(float torque);

    void ClearForces();
    void ClearTorque();

    void ApplyImpulse(const Vec2& impulse);
    void ApplyImpulse(const Vec2& impulse, const Vec2& r);

    void IntegrateLinear(float deltaTime);
    void IntegrateAngular(float deltaTime);

    void Update(float deltaTime);
};