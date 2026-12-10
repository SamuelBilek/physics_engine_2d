#include "Body.h"
#include "../Graphics.h"
#include <cmath>

Body::Body(const Shape& shape, float x, float y, float mass) : shape{shape.Clone()}, position{x, y}, mass{mass}
{
    invMass = (mass != 0.0f) ? (1 / mass) : 0.0f;
    momentOfInertia = shape.GetMomentOfInertia() * mass;
    invMomentOfInertia = (momentOfInertia != 0.0f) ? (1 / momentOfInertia) : 0.0f;
}

Body::~Body()
{
    if (texture)
    {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void Body::SetTexture(const char* fileName)
{
    SDL_Surface* surface{IMG_Load(fileName)};
    if (surface)
    {
        texture = SDL_CreateTextureFromSurface(Graphics::renderer, surface);
        SDL_FreeSurface(surface);
    }
}

bool Body::IsStatic() const
{
    const static float epsilon = 0.005f;
    return std::fabs(invMass - 0.0f) < epsilon;
}

void Body::AddForce(const Vec2& force)
{
    sumForces += force;
}

void Body::AddTorque(float torque)
{
    sumTorque += torque;
}

void Body::ClearForces()
{
    sumForces.x = 0;
    sumForces.y = 0;
}

void Body::ClearTorque()
{
    sumTorque = 0;
}

void Body::ApplyImpulse(const Vec2& impulse)
{
    if (IsStatic())
    {
        return;
    }
    velocity += impulse * invMass;
}

void Body::ApplyImpulse(const Vec2& impulse, const Vec2& r)
{
    if (IsStatic())
    {
        return;
    }
    velocity += impulse * invMass;
    angularVelocity += r.Cross(impulse) * invMomentOfInertia;
}

void Body::IntegrateLinear(float deltaTime)
{
    if (IsStatic())
    {
        ClearForces();
        return;
    }
    acceleration = sumForces * invMass;

    velocity += acceleration * deltaTime;
    position += velocity * deltaTime;

    ClearForces();
}

void Body::IntegrateAngular(float deltaTime)
{
    if (IsStatic())
    {
        ClearTorque();
        return;
    }
    angularAcceleration = sumTorque * invMomentOfInertia;

    angularVelocity += angularAcceleration * deltaTime;
    rotation += angularVelocity * deltaTime;

    ClearTorque();
}

void Body::Update(float deltaTime)
{
    IntegrateLinear(deltaTime);
    IntegrateAngular(deltaTime);

    if (!shape)
    {
        return;
    }

    bool isPolygon{shape->GetType() == ShapeType::POLYGON || shape->GetType() == ShapeType::BOX};
    if (isPolygon)
    {
        PolygonShape& polygonShape{dynamic_cast<PolygonShape&>(*shape)};
        polygonShape.UpdateVertices(rotation, position);
    }
}