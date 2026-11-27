#include "CollisionDetection.h"
#include <cmath>

namespace CollisionDetection
{
bool IsColliding(Body& a, Body& b, Contact& contact)
{
    bool aIsCircle{a.shape->GetType() == ShapeType::CIRCLE};
    bool bIsCircle{b.shape->GetType() == ShapeType::CIRCLE};

    if (aIsCircle && bIsCircle)
    {
        return IsCollidingCircleCircle(a, b, contact);
    }
    return false;
}

bool IsCollidingCircleCircle(Body& a, Body& b, Contact& contact)
{
    CircleShape& aCircleShape{dynamic_cast<CircleShape&>(*a.shape)};
    CircleShape& bCircleShape{dynamic_cast<CircleShape&>(*b.shape)};

    const Vec2 dist{b.position - a.position};
    const float radiusSum{aCircleShape.radius + bCircleShape.radius};

    bool isColliding{dist.MagnitudeSquared() <= radiusSum * radiusSum};
    if (!isColliding)
    {
        return false;
    }

    contact.a = &a;
    contact.b = &b;

    contact.normal = dist;
    contact.normal.Normalize();

    contact.start = b.position - contact.normal * bCircleShape.radius;
    contact.end = a.position + contact.normal * aCircleShape.radius;

    contact.depth = (contact.end - contact.start).Magnitude();

    return true;
}
} // namespace CollisionDetection