#include "CollisionDetection.h"
#include "../Graphics.h"
#include <cmath>
#include <iostream>
#include <limits>

namespace CollisionDetection
{
bool IsColliding(Body& a, Body& b, Contact& contact)
{
    bool aIsCircle{a.shape->GetType() == ShapeType::CIRCLE};
    bool bIsCircle{b.shape->GetType() == ShapeType::CIRCLE};

    bool aIsPolygon(a.shape->GetType() == ShapeType::BOX || a.shape->GetType() == ShapeType::POLYGON);
    bool bIsPolygon(b.shape->GetType() == ShapeType::BOX || b.shape->GetType() == ShapeType::POLYGON);

    if (aIsCircle && bIsCircle)
    {
        return IsCollidingCircleCircle(a, b, contact);
    }
    if (aIsPolygon && bIsPolygon)
    {
        return IsCollidingPolygonPolygon(a, b, contact);
    }
    if (aIsPolygon && bIsCircle)
    {
        return IsCollidingPolygonCircle(a, b, contact);
    }
    if (bIsPolygon && aIsCircle)
    {
        return IsCollidingPolygonCircle(b, a, contact);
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

bool IsCollidingPolygonCircle(Body& polygon, Body& circle, Contact& contact)
{
    const PolygonShape& polygonShape{dynamic_cast<PolygonShape&>(*polygon.shape)};
    const CircleShape& circleShape{dynamic_cast<CircleShape&>(*circle.shape)};

    Vec2 minCurrVertex{};
    Vec2 minNextVertex{};

    Vec2 closestEdge{};
    float distanceCircleEdge{std::numeric_limits<float>::lowest()};

    for (size_t i{0}; i < polygonShape.worldVertices.size(); ++i)
    {
        size_t currVertex{i};
        size_t nextVertex{(currVertex + 1) % polygonShape.worldVertices.size()};
        auto edge{polygonShape.EdgeAt(currVertex)};
        auto normal{edge.Normal()};

        Vec2 vertexToCircleCenter = {circle.position - polygonShape.worldVertices[currVertex]};
        float projection{vertexToCircleCenter.Dot(normal)};

        if (projection > distanceCircleEdge)
        {
            distanceCircleEdge = projection;
            closestEdge = edge;
            minCurrVertex = polygonShape.worldVertices[currVertex];
            minNextVertex = polygonShape.worldVertices[nextVertex];
        }
    }

    // Circle inside polygon check
    if (distanceCircleEdge <= 0)
    {
        contact.a = &polygon;
        contact.b = &circle;
        contact.depth = circleShape.radius - distanceCircleEdge;
        contact.normal = (minNextVertex - minCurrVertex).Normal();
        contact.start = circle.position - (contact.normal * circleShape.radius);
        contact.end = contact.start + (contact.normal * contact.depth);
        return true;
    }

    // Check for quadrants A, B, C
    // A | C | B
    // --c---n--
    //   |   |
    // --.---.--
    //   |   |

    // Quadrant A
    Vec2 currVecToCircle{circle.position - minCurrVertex};
    Vec2 edgeCurrToNext{minNextVertex - minCurrVertex};
    if (currVecToCircle.Dot(edgeCurrToNext) < 0)
    {
        if (currVecToCircle.Magnitude() > circleShape.radius)
        {
            return false;
        }
        contact.a = &polygon;
        contact.b = &circle;
        contact.depth = circleShape.radius - currVecToCircle.Magnitude();
        contact.normal = currVecToCircle.Normalize();
        contact.start = circle.position + (contact.normal * -circleShape.radius);
        contact.end = contact.start + (contact.normal * contact.depth);
        return true;
    }

    // Quadrant B
    Vec2 nextVecToCircle{circle.position - minNextVertex};
    Vec2 edgeNextToCurr{minCurrVertex - minNextVertex};
    if (nextVecToCircle.Dot(edgeNextToCurr) < 0)
    {
        if (nextVecToCircle.Magnitude() > circleShape.radius)
        {
            return false;
        }
        contact.a = &polygon;
        contact.b = &circle;
        contact.depth = circleShape.radius - nextVecToCircle.Magnitude();
        contact.normal = nextVecToCircle.Normalize();
        contact.start = circle.position + (contact.normal * -circleShape.radius);
        contact.end = contact.start + (contact.normal * contact.depth);
        return true;
    }

    // We are in quadrant C
    if (distanceCircleEdge > circleShape.radius)
    {
        return false;
    }

    contact.a = &polygon;
    contact.b = &circle;
    contact.depth = circleShape.radius - distanceCircleEdge;
    contact.normal = (minNextVertex - minCurrVertex).Normal();
    contact.start = circle.position - (contact.normal * circleShape.radius);
    contact.end = contact.start + (contact.normal * contact.depth);
    return true;
}
} // namespace CollisionDetection