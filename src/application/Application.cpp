#include "imgui.h"
#include "implot.h"

#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlrenderer3.h"

#include "Application.hpp"

#include <iostream>

Application::Application()
{
    std::cout << "Initializing application..." << '\n';
}

Application::~Application()
{
    shutdown_imgui();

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

    if (!initialize_imgui())
    {
        return false;
    }

    return true;
}

void Application::process_events()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        ImGui_ImplSDL3_ProcessEvent(&event);

        if (event.type == SDL_EVENT_QUIT)
        {
            m_is_running = false;
        }
    }
}

void Application::render()
{
    // Start a new ImGui frame
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    // Build the interface
    render_ui();

    // Finalize the ImGui frame
    ImGui::Render();

    // Clear the SDL renderer
    SDL_SetRenderDrawColor(m_renderer, 30, 30, 30, 255);
    SDL_RenderClear(m_renderer);

    // Render ImGui
    ImGui_ImplSDLRenderer3_RenderDrawData(
        ImGui::GetDrawData(),
        m_renderer
    );

    // Present the new frame
    SDL_RenderPresent(m_renderer);
}

bool Application::initialize_imgui()
{
    IMGUI_CHECKVERSION();

    // Create the Dear ImGui context
    ImGui::CreateContext();
    m_imgui_context_created = true;

    // Create the ImPlot context
    ImPlot::CreateContext();
    m_implot_context_created = true;

    // Set the default visual style
    initialize_imgui_style();

    // Initialize the SDL3 platform backend
    if (!ImGui_ImplSDL3_InitForSDLRenderer(m_window, m_renderer))
    {
        shutdown_imgui();
        return false;
    }

    m_imgui_sdl_backend_initialized = true;

    // Initialize the SDL3 renderer backend
    if (!ImGui_ImplSDLRenderer3_Init(m_renderer))
    {
        shutdown_imgui();
        return false;
    }

    m_imgui_renderer_backend_initialized = true;

    return true;
}

void Application::initialize_imgui_style()
{
    ImGui::StyleColorsDark();
    ImGui::GetIO().FontGlobalScale = 2.f;

    ImGuiStyle& style = ImGui::GetStyle();

    // Rounded corners
    style.WindowRounding = 8.0f;
    style.ChildRounding = 8.0f;
    style.FrameRounding = 5.0f;
    style.PopupRounding = 5.0f;
    style.ScrollbarRounding = 8.0f;

    // Spacing
    style.WindowPadding = ImVec2(20.0f, 20.0f);
    style.FramePadding = ImVec2(12.0f, 9.0f);
    style.ItemSpacing = ImVec2(12.0f, 12.0f);

    // Colors
    ImVec4* colors = style.Colors;

    colors[ImGuiCol_WindowBg] =
        ImVec4(0.075f, 0.085f, 0.11f, 1.0f);

    colors[ImGuiCol_ChildBg] =
        ImVec4(0.095f, 0.105f, 0.13f, 1.0f);

    colors[ImGuiCol_Header] =
        ImVec4(0.18f, 0.30f, 0.48f, 1.0f);

    colors[ImGuiCol_HeaderHovered] =
        ImVec4(0.23f, 0.38f, 0.58f, 1.0f);

    colors[ImGuiCol_HeaderActive] =
        ImVec4(0.25f, 0.42f, 0.65f, 1.0f);

    colors[ImGuiCol_Button] =
        ImVec4(0.18f, 0.30f, 0.48f, 1.0f);

    colors[ImGuiCol_ButtonHovered] =
        ImVec4(0.23f, 0.38f, 0.58f, 1.0f);

    colors[ImGuiCol_ButtonActive] =
        ImVec4(0.25f, 0.42f, 0.65f, 1.0f);
}

void Application::shutdown_imgui()
{
    if (m_imgui_renderer_backend_initialized)
    {
        ImGui_ImplSDLRenderer3_Shutdown();
        m_imgui_renderer_backend_initialized = false;
    }

    if (m_imgui_sdl_backend_initialized)
    {
        ImGui_ImplSDL3_Shutdown();
        m_imgui_sdl_backend_initialized = false;
    }

    if (m_implot_context_created)
    {
        ImPlot::DestroyContext();
        m_implot_context_created = false;
    }

    if (m_imgui_context_created)
    {
        ImGui::DestroyContext();
        m_imgui_context_created = false;
    }
}


void Application::render_ui()
{
    // Get the main application viewport
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    // Make the main window occupy the entire viewport
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    constexpr ImGuiWindowFlags window_flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoSavedSettings;

    ImGui::Begin("FairPricingAnalyticsMain", nullptr, window_flags);

    // --------------------------------------------------
    // Top bar
    // --------------------------------------------------

    ImGui::BeginChild(
        "TopBar",
        ImVec2(0.0f, 55.0f),
        ImGuiChildFlags_Borders
    );
    ImGui::SetCursorPosY(18.0f);
    ImGui::Text("FairPricingAnalytics");
    ImGui::SameLine();
    ImGui::TextDisabled("| Pricing analytics workspace");
    ImGui::EndChild();

    // --------------------------------------------------
    // Main body
    // --------------------------------------------------

    ImGui::BeginChild(
        "MainBody",
        ImVec2(0.0f, 0.0f),
        ImGuiChildFlags_None
    );

    // --------------------------------------------------
    // Sidebar
    // --------------------------------------------------

    ImGui::BeginChild(
        "Sidebar",
        ImVec2(210.0f, 0.0f),
        ImGuiChildFlags_Borders
    );

    ImGui::Text("WORKSPACE");
    ImGui::Separator();

    // Navigation items
    auto navigation_item = [this](const char* label, Section section)
    {
        if (ImGui::Selectable(label, m_current_section == section))
        {
            m_current_section = section;
        }
    };

    navigation_item("Dashboard", Section::Dashboard);
    navigation_item("Products", Section::Products);
    navigation_item("Companies", Section::Companies);
    navigation_item("Pricing", Section::Pricing);
    navigation_item("Analytics", Section::Analytics);

    ImGui::EndChild();

    // Put the content area next to the sidebar
    ImGui::SameLine();

    // --------------------------------------------------
    // Content area
    // --------------------------------------------------

    ImGui::BeginChild(
        "Content",
        ImVec2(0.0f, 0.0f),
        ImGuiChildFlags_Borders
    );

    switch (m_current_section)
    {
        case Section::Dashboard:
        {
            ImGui::Text("Dashboard");
            ImGui::TextDisabled(
                "Overview of your pricing activity"
            );
            ImGui::Separator();
            ImGui::Spacing();
            if (ImGui::BeginTable(
                "Statistics",
                3,
                ImGuiTableFlags_SizingStretchSame
            ))
            {
                ImGui::TableNextColumn();

                draw_stat_card(
                    "Revenue",
                    "12 500 EUR",
                    "Total revenue"
                );

                ImGui::TableNextColumn();

                draw_stat_card(
                    "Sales",
                    "84",
                    "Total items sold"
                );

                ImGui::TableNextColumn();

                draw_stat_card(
                    "Costs",
                    "7 200 EUR",
                    "Total expenses"
                );

                ImGui::EndTable();
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::Text("Recent activity");
            ImGui::TextDisabled(
                "No activity recorded yet."
            );

            break;
        }

        case Section::Products:
        {
            ImGui::Text("Products");
            ImGui::Separator();

            ImGui::TextWrapped(
                "The product catalog will be implemented here."
            );

            break;
        }

        case Section::Companies:
        {
            ImGui::Text("Companies");
            ImGui::Separator();

            ImGui::TextWrapped(
                "Company information will be displayed here."
            );

            break;
        }

        case Section::Pricing:
        {
            ImGui::Text("Pricing");
            ImGui::Separator();

            ImGui::TextWrapped(
                "Pricing strategies and calculations will appear here."
            );

            break;
        }

        case Section::Analytics:
        {
            ImGui::Text("Analytics");
            ImGui::Separator();

            static const float days[] = {
                1.0f, 2.0f, 3.0f, 4.0f,
                5.0f, 6.0f, 7.0f
            };

            static const float revenue[] = {
                1200.0f, 1500.0f, 1350.0f, 1800.0f,
                2100.0f, 1950.0f, 2500.0f
            };

            if (ImPlot::BeginPlot(
                "Revenue over time",
                ImVec2(-1.0f, 350.0f)
            ))
            {
                ImPlot::SetupAxes(
                    "Day",
                    "Revenue (EUR)"
                );

                ImPlot::PlotLine(
                    "Revenue",
                    days,
                    revenue,
                    IM_ARRAYSIZE(days)
                );

                ImPlot::EndPlot();
            }

            break;
        }
    }

    ImGui::EndChild(); // Content
    ImGui::EndChild(); // MainBody

    ImGui::End(); // FairPricingAnalyticsMain
}

void Application::draw_stat_card(const char* title, const char* value,
    const char* description)
{
    ImGui::BeginChild(
        title,
        ImVec2(0.0f, 130.0f),
        ImGuiChildFlags_Borders
    );

    ImGui::TextDisabled("%s", title);
    ImGui::Spacing();
    ImGui::Text("%s", value);
    ImGui::Spacing();
    ImGui::TextDisabled("%s", description);

    ImGui::EndChild();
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

        render();

        SDL_Delay(16);
    }
}
