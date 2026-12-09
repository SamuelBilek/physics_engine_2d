#pragma once

#include "./Graphics.h"
#include "Physics/Body.h"
#include <memory>
#include <vector>

class Application
{
  private:
    bool m_debug{false};
    bool m_running{false};
    std::vector<std::unique_ptr<Body>> m_bodies{};
    Vec2 m_pushForce{};

  public:
    bool IsRunning();
    void Setup();
    void Input();
    void Update();
    void Render();
    void Destroy();
};