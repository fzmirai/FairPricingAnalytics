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

    if (!initialize_database())
        return false;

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
    const ImGuiViewport* viewport = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    ImGuiWindowFlags window_flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoSavedSettings;

    ImGui::Begin(
        "FairPricingAnalytics",
        nullptr,
        window_flags
    );

    ImGui::Text("Evolution des prix des prestations");

    ImGui::Separator();
    ImGui::Spacing();

    if (m_services.empty())
    {
        ImGui::Text("Aucune prestation disponible.");
    }
    else
    {
        // Create an array of C-style strings for ImGui.
        std::vector<const char*> service_items;

        for (const std::string& name : m_service_names)
        {
            service_items.push_back(name.c_str());
        }

        // Make sure the selected index is valid.
        if (m_selected_service >= static_cast<int>(service_items.size()))
        {
            m_selected_service = 0;
        }

        ImGui::Combo(
            "Prestation",
            &m_selected_service,
            service_items.data(),
            static_cast<int>(service_items.size())
        );

        ImGui::Spacing();

        const PriceHistory& service =
            m_services[m_selected_service];

        if (ImPlot::BeginPlot(
                "Evolution des prix",
                ImGui::GetContentRegionAvail()))
        {
            ImPlot::SetupAxes(
                "Annee",
                "Prix (EUR)",
                ImPlotAxisFlags_AutoFit,
                ImPlotAxisFlags_AutoFit
            );

            if (!service.years.empty())
            {
                ImPlot::PlotLine(
                    service.service_name.c_str(),
                    service.years.data(),
                    service.prices.data(),
                    static_cast<int>(service.years.size())
                );
            }

            ImPlot::EndPlot();
        }
    }

    ImGui::End();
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

bool Application::initialize_database()
{
    if (!m_database.open("data/pricing.db"))
        return false;

    if (!m_database.initializeSchema())
        return false;

    if (!m_database.insertDemoData())
        return false;

    m_service_names = m_database.getServiceNames();

    m_services.clear();

    for (const std::string& name : m_service_names)
    {
        m_services.push_back(
            m_database.getPriceHistory(name)
        );
    }

    std::cout << "Database loaded successfully.\n";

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

        render();

        SDL_Delay(16);
    }
}
