#include "Force.h"
#include <algorithm>

namespace Force
{
Vec2 GenerateDragForce(const Body& body, float k)
{
    auto squareMag{body.velocity.MagnitudeSquared()};
    if (squareMag <= 0)
    {
        return Vec2{};
    }

    return -body.velocity.UnitVector() * k * squareMag;
}

Vec2 GenerateFrictionForce(const Body& body, float k)
{
    return -body.velocity.UnitVector() * k;
}

Vec2 GenerateGravitationalForce(const Body& bodyA, const Body& bodyB, float G, float minDistance, float maxDistance)
{
    Vec2 d{bodyB.position - bodyA.position};

    // clamping for the purpose of displaying gravitation pull in small bodys
    float clampedDistanceSquared{d.MagnitudeSquared()};
    if (maxDistance >= minDistance && minDistance > 0.0f)
    {
        clampedDistanceSquared = std::clamp(clampedDistanceSquared, minDistance, maxDistance);
    }

    return G * (bodyA.mass * bodyB.mass / clampedDistanceSquared) * d.UnitVector();
}

Vec2 GenerateSpringForce(const Body& body, Vec2 anchor, float restLength, float k)
{
    Vec2 d{body.position - anchor};
    float displacement{d.Magnitude() - restLength};

    return -k * displacement * d.UnitVector();
}

Vec2 GenerateSpringForce(const Body& bodyA, const Body& bodyB, float restLength, float k)
{
    return GenerateSpringForce(bodyA, bodyB.position, restLength, k);
}
} // namespace Force