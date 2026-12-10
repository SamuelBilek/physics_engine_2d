#include "Shape.h"
#include <limits>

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

void CircleShape::UpdateVertices(float angle, const Vec2& position)
{
    return; // Circles do not have vertices to be updated
}

PolygonShape::PolygonShape(const std::vector<Vec2>& vertices) : localVertices{vertices}, worldVertices{vertices}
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
    return 5000.0f; // TODO: Remove magic number
}

Vec2 PolygonShape::EdgeAt(int index) const
{
    int currVertex{index};
    int nextVertex{(index + 1) % static_cast<int>(worldVertices.size())};
    return worldVertices[nextVertex] - worldVertices[currVertex];
}

float PolygonShape::FindMinSeparation(const PolygonShape& other, Vec2& axis, Vec2& point) const
{
    float separation{std::numeric_limits<float>::lowest()};

    for (size_t i{0}; i < worldVertices.size(); ++i)
    {
        const Vec2& v{worldVertices[i]};
        Vec2 normal{EdgeAt(i).Normal()};

        float minSep{std::numeric_limits<float>::max()};
        Vec2 minVertex{};

        for (size_t j{0}; j < other.worldVertices.size(); ++j)
        {
            const Vec2& vOther{other.worldVertices[j]};
            float proj{(vOther - v).Dot(normal)};
            if (proj < minSep)
            {
                minSep = proj;
                minVertex = vOther;
            }
        }
        if (minSep > separation)
        {
            separation = minSep;
            axis = EdgeAt(i);
            point = minVertex;
        }
    }
    return separation;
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