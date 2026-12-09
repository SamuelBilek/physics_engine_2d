#pragma once

#include "Body.h"
#include "Contact.h"

namespace CollisionDetection
{
bool IsColliding(Body& a, Body& b, Contact& contact);
bool IsCollidingCircleCircle(Body& a, Body& b, Contact& contact);
bool IsCollidingPolygonPolygon(Body& a, Body& b, Contact& contact);
// TODO
// bool IsCollidingPolygonCircle(Body& a, Body& b, Contact& contact);
} // namespace CollisionDetection