#include "Contact.h"
#include <algorithm>
#include <cmath>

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

    a->shape->UpdateVertices(a->rotation, a->position);
    b->shape->UpdateVertices(b->rotation, b->position);
}

void Contact::ResolveCollision()
{
    if (!a || !b)
    {
        return;
    }
    ResolvePenetration();

    float minElasticity{std::min(a->restitution, b->restitution)};
    float minFriction{std::min(a->friction, b->friction)};

    Vec2 ra{end - a->position};
    Vec2 rb{start - b->position};

    static const auto SimplifiedCrossProd{
        [](const Vec2& r, float angularVelocity) { return Vec2{-angularVelocity * r.y, angularVelocity * r.x}; }};

    static const auto GetImpulse{
        [](const Body* a, const Body* b, const Vec2& ra, const Vec2& rb, const Vec2& direction, float elasticity) {
            Vec2 va{a->velocity + SimplifiedCrossProd(ra, a->angularVelocity)};
            Vec2 vb{b->velocity + SimplifiedCrossProd(rb, b->angularVelocity)};
            const Vec2 relVelocity{va - vb};
            const float impulseMagnitude{-(1 + elasticity) * relVelocity.Dot(direction) /
                                         (a->invMass + b->invMass +
                                          std::powf((ra.Cross(direction)), 2.0f) * a->invMomentOfInertia +
                                          std::powf((rb.Cross(direction)), 2.0f) * b->invMomentOfInertia)};
            return impulseMagnitude * direction;
        }};

    const Vec2 normalImpulse{GetImpulse(a, b, ra, rb, normal, minElasticity)};
    const Vec2 tangentImpulse{minFriction * GetImpulse(a, b, ra, rb, normal.Normal(), minElasticity)};

    Vec2 totalImpulse{normalImpulse + tangentImpulse};

    a->ApplyImpulse(totalImpulse, ra);
    b->ApplyImpulse(-totalImpulse, rb);
}