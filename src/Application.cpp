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
    floor->color = Color::DARK_GRAY;
    floor->restitution = 0.5f;
    m_world->AddBody(std::move(floor));

    auto leftWall{
        std::make_unique<Body>(BoxShape{50.0f, Graphics::Height() - 100.0f}, 50, Graphics::Height() / 2.0 - 25, 0.0)};
    leftWall->color = Color::DARK_GRAY;
    leftWall->restitution = 0.5f;
    m_world->AddBody(std::move(leftWall));

    auto rightWall{std::make_unique<Body>(
        BoxShape{50.0f, Graphics::Height() - 100.0f}, Graphics::Width() - 50, Graphics::Height() / 2.0 - 25, 0.0)};
    rightWall->color = Color::DARK_GRAY;
    rightWall->restitution = 0.5f;
    m_world->AddBody(std::move(rightWall));

    auto bigBoxA{std::make_unique<Body>(BoxShape{200, 200}, Graphics::Width() / 2, Graphics::Height() / 2, 0.0)};
    bigBoxA->SetTexture("assets/crate.png");
    bigBoxA->rotation = 1.4f;
    bigBoxA->restitution = 0.7;
    m_world->AddBody(std::move(bigBoxA));

    auto bigBoxB{std::make_unique<Body>(BoxShape{200, 200}, Graphics::Width() / 4, Graphics::Height() / 3, 0.0)};
    bigBoxB->SetTexture("assets/crate.png");
    bigBoxB->rotation = 0.8f;
    bigBoxB->restitution = 0.7;
    m_world->AddBody(std::move(bigBoxB));

    auto bigBoxC{
        std::make_unique<Body>(BoxShape{200, 200}, Graphics::Width() * 2 / 3, Graphics::Height() * 2 / 3, 0.0)};
    bigBoxC->SetTexture("assets/crate.png");
    bigBoxC->rotation = -0.6f;
    bigBoxC->restitution = 0.7;
    m_world->AddBody(std::move(bigBoxC));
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
            {
                m_debug = !m_debug;
            }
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
                circle->restitution = 0.7f;
                circle->friction = 0.4f;
                m_world->AddBody(std::move(circle));
            }
            if (event.button.button == SDL_BUTTON_RIGHT)
            {
                auto box{std::make_unique<Body>(BoxShape{60, 60}, x, y, 1.0)};
                box->SetTexture("assets/crate.png");
                box->restitution = 0.2f;
                m_world->AddBody(std::move(box));
            }
            if (event.button.button == SDL_BUTTON_MIDDLE)
            {
                static std::vector<Vec2> vertices{{30, 50}, {-40, 30}, {-70, -20}, {50, -60}, {80, 10}};
                auto polygon{std::make_unique<Body>(PolygonShape{vertices}, x, y, 1.0)};
                polygon->restitution = 0.1f;
                polygon->friction = 0.8f;
                polygon->color = Color::STONE_GRAY;
                m_world->AddBody(std::move(polygon));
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
    Graphics::ClearScreen(Color::SKY_BLUE);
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

    // m_world->AddForce(m_pushForce);
    //  Vec2 windForce{20.0f * Constants::PIXELS_PER_METER, 0.0f};
    //  m_world->AddForce(windForce);

    m_world->Update(deltaTime);

    m_pushForce.x = 0;
    m_pushForce.y = 0;
}

///////////////////////////////////////////////////////////////////////////////
// Render function (called several times per second to draw objects)
///////////////////////////////////////////////////////////////////////////////
void Application::Render()
{
    for (const auto& body : m_world->GetBodies())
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
            else
            {
                Graphics::DrawFillCircle(body->position.x, body->position.y, circleShape.radius, body->color);
            }
            if (m_debug)
            {
                Graphics::DrawCircle(
                    body->position.x, body->position.y, circleShape.radius, body->rotation, Color::DEBUG_GREEN);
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
            else
            {
                Graphics::DrawFillPolygon(body->position.x, body->position.y, boxShape.worldVertices, body->color);
            }
            if (m_debug)
            {
                Graphics::DrawPolygon(body->position.x, body->position.y, boxShape.worldVertices, Color::DEBUG_GREEN);
            }
        }
        if (body->shape->GetType() == ShapeType::POLYGON)
        {
            PolygonShape& polygonShape{dynamic_cast<PolygonShape&>(*body->shape)};
            Graphics::DrawFillPolygon(body->position.x, body->position.y, polygonShape.worldVertices, body->color);
            if (m_debug)
            {
                Graphics::DrawPolygon(
                    body->position.x, body->position.y, polygonShape.worldVertices, Color::DEBUG_GREEN);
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