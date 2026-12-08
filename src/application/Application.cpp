
#include "Application.hpp"

#include <iostream>

Application::Application()
{
    std::cout << "Initializing application..." << '\n';
}

Application::~Application()
{
    if (m_renderer != nullptr)
    {
        SDL_DestroyRenderer(m_renderer);
    }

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
        return false;
    }

    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (m_renderer == nullptr)
    {
        std::cerr << "Renderer creation failed: "
                  << SDL_GetError() << '\n';
        return false;
    }

    return true;
}

void Application::process_events()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_EVENT_QUIT:
                m_is_running = false;
                break;

            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                if (event.window.windowID == SDL_GetWindowID(m_window))
                {
                    m_is_running = false;
                }
                break;

            default:
                break;
        }
    }
}

bool Application::render()
{
    // Set the background color
    if (!SDL_SetRenderDrawColor(m_renderer, 24, 28, 38, 255))
    {
        std::cerr << "Setting render color failed: "
                  << SDL_GetError() << '\n';
        return false;
    }

    // Clear the previous frame
    if (!SDL_RenderClear(m_renderer))
    {
        std::cerr << "Rendering clear failed: "
                  << SDL_GetError() << '\n';
        return false;
    }

    // Display the new frame
    if (!SDL_RenderPresent(m_renderer))
    {
        std::cerr << "Rendering presentation failed: "
                  << SDL_GetError() << '\n';
        return false;
    }

    return true;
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

        if (!m_is_running)
        {
            break;
        }

        if (!render())
        {
            m_is_running = false;
        }

        SDL_Delay(16);
    }
}
