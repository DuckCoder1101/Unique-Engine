#pragma once

#include <memory>

#include <unique/core/window.h>
#include <unique/core/input.h>

#include <unique/graphics/renderer.h>

using namespace Unique::Graphics;

namespace Unique::Core
{
    class Application
    {
    public:
        void run(const char *title, int width, int height);

    protected:
        virtual void onStart() = 0;
        virtual void onUpdate(double dt) = 0;
        virtual void onShutdown() = 0;

    private:
        void loop();

    protected:
        std::unique_ptr<Renderer> renderer = nullptr;
        std::unique_ptr<InputManager> inputManager = nullptr;
        std::unique_ptr<Window> window = nullptr;
    };
}