#include "CollisionDetection.h"
#include <cmath>

namespace CollisionDetection
{
bool IsColliding(Body& a, Body& b, Contact& contact)
{
    bool aIsCircle{a.shape->GetType() == ShapeType::CIRCLE};
    bool bIsCircle{b.shape->GetType() == ShapeType::CIRCLE};

    bool aIsPolygon(a.shape->GetType() == ShapeType::BOX);
    bool bIsPolygon(b.shape->GetType() == ShapeType::BOX);

    if (aIsCircle && bIsCircle)
    {
        return IsCollidingCircleCircle(a, b, contact);
    }

    if (aIsPolygon && bIsPolygon)
    {
        return IsCollidingPolygonPolygon(a, b, contact);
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

bool IsCollidingPolygonPolygon(Body& a, Body& b, Contact& contact)
{
    const PolygonShape& aPolygonShape{dynamic_cast<PolygonShape&>(*a.shape)};
    const PolygonShape& bPolygonShape{dynamic_cast<PolygonShape&>(*b.shape)};

    Vec2 aAxis{};
    Vec2 aPoint{};

    Vec2 bAxis{};
    Vec2 bPoint{};

    float abSeparation{aPolygonShape.FindMinSeparation(bPolygonShape, aAxis, aPoint)};
    float baSeparation{bPolygonShape.FindMinSeparation(aPolygonShape, bAxis, bPoint)};
    if (abSeparation >= 0 || baSeparation >= 0)
    {
        return false;
    }

    contact.a = &a;
    contact.b = &b;

    if (abSeparation > baSeparation)
    {
        contact.depth = -abSeparation;
        contact.normal = aAxis.Normal();
        contact.start = aPoint;
        contact.end = aPoint + contact.normal * contact.depth;
    }
    else
    {
        contact.depth = -baSeparation;
        contact.normal = -bAxis.Normal();
        contact.start = bPoint - contact.normal * contact.depth;
        contact.end = bPoint;
    }

    return true;
}
} // namespace CollisionDetection