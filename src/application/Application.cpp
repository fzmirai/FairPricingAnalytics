
#include "Application.hpp"

#include <iostream>

Application::Application()
{
    std::cout << "Initializing application..." << '\n';
}

Application::~Application()
{
    if (m_window != nullptr)
    {
        SDL_DestroyWindow(m_window);
    }

    SDL_Quit();
}

bool Application::initialize()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL initialization failed: "
                  << SDL_GetError() << '\n';

        return false;
    }

    m_window = SDL_CreateWindow(
        "FairPricingAnalytics",
        1280,
        720,
        SDL_WINDOW_RESIZABLE
    );

    if (m_window == nullptr)
    {
        std::cerr << "Window creation failed: "
                  << SDL_GetError() << '\n';

        SDL_Quit();
        return false;
    }

    return true;
}

void Application::process_events()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            m_is_running = false;
        }
    }
}

void Application::run()
{
    if (!initialize())
    {
        return;
    }

    m_is_running = true;

    while (m_is_running)
    {
        process_events();
    }
}
