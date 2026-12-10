#pragma once

#include "../database/Database.hpp"
#include "../domain/PriceHistory.hpp"

#include <SDL3/SDL.h>

class Application
{
private:
    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;

    bool m_is_running = false;

public:
    Application();
    ~Application();

    void run();

private:
    bool initialize();
    void process_events();
    void render();

    // Handle ImGui
    bool initialize_imgui();
    void initialize_imgui_style();
    void shutdown_imgui();
    void render_ui();

    bool m_imgui_context_created = false;
    bool m_implot_context_created = false;

    bool m_imgui_sdl_backend_initialized = false;
    bool m_imgui_renderer_backend_initialized = false;

    enum class Section
    {
        Dashboard,
        Products,
        Companies,
        Pricing,
        Analytics
    };

    Section m_current_section = Section::Dashboard;

    void draw_stat_card(const char* title, const char* value,
        const char* description);

    Database m_database;
    std::vector<std::string> m_service_names;
    std::vector<PriceHistory> m_services;
    int m_selected_service = 0;

    bool initialize_database();
};
