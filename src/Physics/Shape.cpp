#include "Shape.h"

CircleShape::CircleShape(float radius) : radius{radius}
{
}

ShapeType CircleShape::GetType() const
{
    return ShapeType::CIRCLE;
}

std::unique_ptr<Shape> CircleShape::Clone() const
{
    return std::make_unique<CircleShape>(radius);
}

float CircleShape::GetMomentOfInertia() const
{
    return 0.5f * (radius * radius);
}

PolygonShape::PolygonShape(const std::vector<Vec2>& vertices) : localVertices{vertices}
{
}

ShapeType PolygonShape::GetType() const
{
    return ShapeType::POLYGON;
}

std::unique_ptr<Shape> PolygonShape::Clone() const
{
    return std::make_unique<PolygonShape>(localVertices);
}

float PolygonShape::GetMomentOfInertia() const
{
    // TODO
    return 0.0f;
}

void PolygonShape::UpdateVertices(float angle, const Vec2& position)
{
    for (std::size_t i{0}; i < localVertices.size(); ++i)
    {
        // Rotation first, then translation
        worldVertices[i] = localVertices[i].Rotate(angle);
        worldVertices[i] += position;
    }
}

BoxShape::BoxShape(float width, float height) : width{width}, height{height}
{
    localVertices.push_back(Vec2(-width / 2.0, -height / 2.0));
    localVertices.push_back(Vec2(width / 2.0, -height / 2.0));
    localVertices.push_back(Vec2(width / 2.0, height / 2.0));
    localVertices.push_back(Vec2(-width / 2.0, height / 2.0));

    // Deep copy
    worldVertices = localVertices;
}

ShapeType BoxShape::GetType() const
{
    return ShapeType::BOX;
}

std::unique_ptr<Shape> BoxShape::Clone() const
{
    return std::make_unique<BoxShape>(width, height);
}

float BoxShape::GetMomentOfInertia() const
{
    return (1 / 12.0f) * (width * width + height * height);
}