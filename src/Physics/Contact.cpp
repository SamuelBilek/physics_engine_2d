#include "Contact.h"
#include <algorithm>

void Contact::ResolvePenetration()
{
    if (!a || !b)
    {
        return;
    }

    if (a->IsStatic() && b->IsStatic())
    {
        return;
    }

    float da{depth / (a->invMass + b->invMass) * a->invMass};
    float db{depth / (a->invMass + b->invMass) * b->invMass};

    a->position -= normal * da;
    b->position += normal * db;
}

void Contact::ResolveCollision()
{
    if (!a || !b)
    {
        return;
    }
    ResolvePenetration();

    float minElasticity{std::min(a->restitution, b->restitution)};
    const Vec2 relVelocity{a->velocity - b->velocity};

    const Vec2& impulseDirection{normal};

    const float impulseMagnitude{-(1 + minElasticity) * relVelocity.Dot(impulseDirection) / (a->invMass + b->invMass)};
    Vec2 impulse{impulseMagnitude * impulseDirection};

    a->ApplyImpulse(impulse);
    b->ApplyImpulse(-impulse);
}