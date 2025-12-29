#pragma once

namespace Engine::Graphics
{
    class Renderer;
}

namespace Engine::Core
{
    class Window;
    class InputManager;

    class Application
    {
    public:
        Application();
        virtual ~Application();
        void run();

    protected:
        virtual void onStart() = 0;
        virtual void onUpdate(double dt) = 0;
        virtual void onShutdown() = 0;

    private:
        void loop();

    protected:
        Engine::Graphics::Renderer *renderer = nullptr;
        InputManager *inputManager = nullptr;
        Window *window = nullptr;
    };
}