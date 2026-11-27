#pragma once

#include "Body.h"
#include "Vec2.h"

namespace Force
{
Vec2 GenerateDragForce(const Body& body, float k);

Vec2 GenerateFrictionForce(const Body& body, float k);

Vec2 GenerateGravitationalForce(const Body& bodyA, const Body& bodyB, float G, float minDistance, float maxDistance);

Vec2 GenerateSpringForce(const Body& body, Vec2 anchor, float restLength, float k);

Vec2 GenerateSpringForce(const Body& bodyA, const Body& bodyB, float restLength, float k);
} // namespace Force