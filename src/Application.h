#pragma once

#include "./Graphics.h"
#include "Physics/Body.h"
#include "Physics/World.h"
#include <memory>
#include <vector>

class Application
{
  private:
    std::unique_ptr<World> m_world{std::make_unique<World>(9.8f)};
    bool m_debug{false};
    bool m_running{false};

    Vec2 m_pushForce{};

  public:
    bool IsRunning();
    void Setup();
    void Input();
    void Update();
    void Render();
    void Destroy();
};