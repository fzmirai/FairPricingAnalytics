
#pragma once

#include <SDL3/SDL.h>

class Application
{
private:
    SDL_Window* m_window = nullptr;

    bool m_is_running = false;

public:
    Application();

    ~Application();

    void run();

private:
    bool initialize();

    void process_events();
};
