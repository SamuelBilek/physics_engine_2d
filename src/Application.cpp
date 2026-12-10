#include "Application.h"
#include "Physics/CollisionDetection.h"
#include "Physics/Constants.h"
#include "Physics/Contact.h"
#include "Physics/Force.h"

bool Application::IsRunning()
{
    return m_running;
}

///////////////////////////////////////////////////////////////////////////////
// Setup function (executed once in the beginning of the simulation)
///////////////////////////////////////////////////////////////////////////////
void Application::Setup()
{
    m_running = Graphics::OpenWindow();

    auto floor{std::make_unique<Body>(
        BoxShape{Graphics::Width() - 50.0f, 50.0f}, Graphics::Width() / 2, Graphics::Height() - 50, 0.0)};
    floor->restitution = 0.5f;
    m_bodies.push_back(std::move(floor));

    auto leftWall{
        std::make_unique<Body>(BoxShape{50.0f, Graphics::Height() - 100.0f}, 50, Graphics::Height() / 2.0 - 25, 0.0)};
    leftWall->restitution = 0.2f;
    m_bodies.push_back(std::move(leftWall));

    auto rightWall{std::make_unique<Body>(
        BoxShape{50.0f, Graphics::Height() - 100.0f}, Graphics::Width() - 50, Graphics::Height() / 2.0 - 25, 0.0)};
    rightWall->restitution = 0.2f;
    m_bodies.push_back(std::move(rightWall));

    auto bigBox{std::make_unique<Body>(BoxShape{200, 200}, Graphics::Width() / 2, Graphics::Height() / 2, 0.0)};
    bigBox->SetTexture("assets/crate.png");
    bigBox->rotation = 1.4f;
    bigBox->restitution = 0.7;
    m_bodies.push_back(std::move(bigBox));
}

///////////////////////////////////////////////////////////////////////////////
// Input processing
///////////////////////////////////////////////////////////////////////////////
void Application::Input()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            m_running = false;
            break;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE)
                m_running = false;
            if (event.key.keysym.sym == SDLK_F1)
                m_debug = !m_debug;
            if (event.key.keysym.sym == SDLK_UP)
                m_pushForce.y = -50 * Constants::PIXELS_PER_METER;
            if (event.key.keysym.sym == SDLK_RIGHT)
                m_pushForce.x = 50 * Constants::PIXELS_PER_METER;
            if (event.key.keysym.sym == SDLK_DOWN)
                m_pushForce.y = 50 * Constants::PIXELS_PER_METER;
            if (event.key.keysym.sym == SDLK_LEFT)
                m_pushForce.x = -50 * Constants::PIXELS_PER_METER;
            break;
        case SDL_MOUSEBUTTONDOWN:
            int x{};
            int y{};
            SDL_GetMouseState(&x, &y);
            if (event.button.button == SDL_BUTTON_LEFT)
            {
                auto circle{std::make_unique<Body>(CircleShape{30}, x, y, 1.0)};
                circle->SetTexture("assets/basketball.png");
                circle->restitution = 0.5f;
                m_bodies.push_back(std::move(circle));
            }
            if (event.button.button == SDL_BUTTON_RIGHT)
            {
                auto box{std::make_unique<Body>(BoxShape{60, 60}, x, y, 1.0)};
                box->SetTexture("assets/crate.png");
                box->restitution = 0.2f;
                m_bodies.push_back(std::move(box));
            }
            if (event.button.button == SDL_BUTTON_MIDDLE)
            {
                static std::vector<Vec2> vertices{{30, 30}, {-30, 30}, {-30, -30}, {80, -100}, {100, -80}};
                auto polygon{std::make_unique<Body>(PolygonShape{vertices}, x, y, 1.0)};
                polygon->restitution = 0.1f;
                polygon->friction = 0.7f;
                m_bodies.push_back(std::move(polygon));
            }
            break;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// Update function (called several times per second to update objects)
///////////////////////////////////////////////////////////////////////////////
void Application::Update()
{
    Graphics::ClearScreen(0xFF0F0721);
    static Uint32 timePrevFrame{};
    Uint32 ticks{SDL_GetTicks()};
    int timeToWait{Constants::MILISECS_PER_FRAME - static_cast<int>((ticks - timePrevFrame))};
    if (timeToWait > 0)
    {
        SDL_Delay(timeToWait);
    }

    float deltaTime{(ticks - timePrevFrame) / 1000.0f};
    if (deltaTime > Constants::MILISECS_PER_FRAME / 1000.0f)
    {
        deltaTime = Constants::MILISECS_PER_FRAME / 1000.0f;
    }

    timePrevFrame = ticks;

    for (auto& body : m_bodies)
    {
        // body->AddForce(m_pushForce);

        Vec2 weightForce{0.0f, body->mass * 9.8f * static_cast<float>(Constants::PIXELS_PER_METER)};
        body->AddForce(weightForce);

        // Vec2 windForce{20.0f * Constants::PIXELS_PER_METER, 0.0f};
        // body->AddForce(windForce);
    }

    for (auto& body : m_bodies)
    {
        body->Update(deltaTime);
        body->isColliding = false;
    }

    for (std::size_t i{0}; i <= m_bodies.size() - 1; ++i)
    {
        for (std::size_t j{i + 1}; j < m_bodies.size(); ++j)
        {
            auto& bodyA{*m_bodies[i]};
            auto& bodyB{*m_bodies[j]};
            Contact contact{};
            if (CollisionDetection::IsColliding(bodyA, bodyB, contact))
            {
                contact.ResolveCollision();

                if (m_debug)
                {
                    Graphics::DrawFillCircle(contact.start.x, contact.start.y, 3, 0xFFFF00FF);
                    Graphics::DrawFillCircle(contact.end.x, contact.end.y, 3, 0xFFFF00FF);
                    Graphics::DrawLine(contact.start.x,
                                       contact.start.y,
                                       contact.start.x + contact.normal.x * 15,
                                       contact.start.y + contact.normal.y * 15,
                                       0xFFFF00FF);
                    bodyA.isColliding = true;
                    bodyB.isColliding = true;
                }
            }
        }
    }

    m_pushForce.x = 0;
    m_pushForce.y = 0;
}

///////////////////////////////////////////////////////////////////////////////
// Render function (called several times per second to draw objects)
///////////////////////////////////////////////////////////////////////////////
void Application::Render()
{
    for (const auto& body : m_bodies)
    {
        if (body->shape->GetType() == ShapeType::CIRCLE)
        {
            CircleShape& circleShape{dynamic_cast<CircleShape&>(*body->shape)};
            if (body->texture)
            {
                Graphics::DrawTexture(body->position.x,
                                      body->position.y,
                                      circleShape.radius * 2,
                                      circleShape.radius * 2,
                                      body->rotation,
                                      body->texture);
            }
            if (m_debug)
            {
                Graphics::DrawCircle(
                    body->position.x, body->position.y, circleShape.radius, body->rotation, 0xFF00FF00);
            }
        }
        if (body->shape->GetType() == ShapeType::BOX)
        {
            BoxShape& boxShape{dynamic_cast<BoxShape&>(*body->shape)};
            if (body->texture)
            {
                Graphics::DrawTexture(
                    body->position.x, body->position.y, boxShape.width, boxShape.height, body->rotation, body->texture);
            }
            if (m_debug)
            {
                Graphics::DrawPolygon(body->position.x, body->position.y, boxShape.worldVertices, 0xFF00FF00);
            }
        }
        if (body->shape->GetType() == ShapeType::POLYGON)
        {
            PolygonShape& polygonShape{dynamic_cast<PolygonShape&>(*body->shape)};
            Graphics::DrawFillPolygon(body->position.x, body->position.y, polygonShape.worldVertices, 0xFFFFFFFF);
            if (m_debug)
            {
                Graphics::DrawPolygon(body->position.x, body->position.y, polygonShape.worldVertices, 0xFF00FF00);
            }
        }
    }

    Graphics::RenderFrame();
}

///////////////////////////////////////////////////////////////////////////////
// Destroy function to delete objects and close the window
///////////////////////////////////////////////////////////////////////////////
void Application::Destroy()
{
    // TODO: destroy all objects in the scene

    Graphics::CloseWindow();
}