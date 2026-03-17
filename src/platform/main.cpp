#include <iostream>
#include <raylib.h>
#include <imgui.h>
#include <rlImGui.h>
#include <gameMain.hpp>

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 450, "TerrariaLike");
    SetExitKey(KEY_NULL);
    // SetTargetFPS(60);

    rlImGuiSetup(true);
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    if (!initGame())
    {
        return 0;
    }

    while (!WindowShouldClose())
    {
        BeginDrawing();
        rlImGuiBegin();

        float deltaTime = GetFrameTime();
        if (!updateGame(deltaTime))
        {
            CloseWindow();
        };

        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();
    closeGame();

    return 0;
}