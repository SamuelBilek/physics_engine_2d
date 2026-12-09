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

    auto boxA{std::make_unique<Body>(BoxShape{200, 200}, Graphics::Width() / 2, Graphics::Height() / 2, 1.0)};
    boxA->angularVelocity = 0.4f;
    m_bodies.push_back(std::move(boxA));

    auto boxB{std::make_unique<Body>(BoxShape{200, 200}, Graphics::Width() / 2, Graphics::Height() / 2, 1.0)};
    boxB->angularVelocity = 0.1f;
    m_bodies.push_back(std::move(boxB));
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
            if (event.key.keysym.sym == SDLK_UP)
                m_pushForce.y = -50 * Constants::PIXELS_PER_METER;
            if (event.key.keysym.sym == SDLK_RIGHT)
                m_pushForce.x = 50 * Constants::PIXELS_PER_METER;
            if (event.key.keysym.sym == SDLK_DOWN)
                m_pushForce.y = 50 * Constants::PIXELS_PER_METER;
            if (event.key.keysym.sym == SDLK_LEFT)
                m_pushForce.x = -50 * Constants::PIXELS_PER_METER;
            break;
        case SDL_MOUSEMOTION:
            int x{};
            int y{};
            SDL_GetMouseState(&x, &y);
            m_bodies[0]->position.x = x;
            m_bodies[0]->position.y = y;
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

        // Vec2 weightForce{0.0f, body->mass * 9.8f * static_cast<float>(Constants::PIXELS_PER_METER)};
        // body->AddForce(weightForce);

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
                // contact.ResolveCollision();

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

    for (auto& body : m_bodies)
    {
        if (body->shape->GetType() == ShapeType::CIRCLE)
        {
            CircleShape& circleShape{dynamic_cast<CircleShape&>(*body->shape)};
            if (body->position.x + circleShape.radius > Graphics::Width())
            {
                body->position.x = Graphics::Width() - circleShape.radius;
                body->velocity.x *= -0.9f;
            }
            if (body->position.x - circleShape.radius < 0)
            {
                body->position.x = circleShape.radius;
                body->velocity.x *= -0.9f;
            }

            if (body->position.y + circleShape.radius > Graphics::Height())
            {
                body->position.y = Graphics::Height() - circleShape.radius;
                body->velocity.y *= -0.9f;
            }
            if (body->position.y - circleShape.radius < 0)
            {
                body->position.y = circleShape.radius;
                body->velocity.y *= -0.9f;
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
        Uint32 color = body->isColliding ? 0xFF0000FF : 0xFFFFFFFF;

        if (body->shape->GetType() == ShapeType::CIRCLE)
        {
            CircleShape& circleShape{dynamic_cast<CircleShape&>(*body->shape)};
            Graphics::DrawFillCircle(body->position.x, body->position.y, circleShape.radius, color);
        }
        if (body->shape->GetType() == ShapeType::BOX)
        {
            BoxShape& boxShape{dynamic_cast<BoxShape&>(*body->shape)};
            Graphics::DrawPolygon(body->position.x, body->position.y, boxShape.worldVertices, color);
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