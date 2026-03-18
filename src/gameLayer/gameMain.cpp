#include <gameMain.hpp>
#include <raylib.h>
#include <assetManager.hpp>
#include <map.hpp>
#include <raymath.h>
#include <helper.hpp>
#include <mapGenerator.hpp>
#include <imgui.h>

struct GameData
{
    Map map;
    Camera2D camera;
    float cameraSpeed = 7.f;

} gameData;

AssetManager assetManager{};

bool initGame()
{
    assetManager.LoadAll();

    generateMap(gameData.map, 800, 400);

    gameData.camera.target = {50, 200};
    gameData.camera.rotation = 0;
    gameData.camera.zoom = 32.0f;
    return true;
}

bool updateGame(float deltaTime)
{

    ClearBackground(GRAY);
    gameData.camera.offset.x = GetScreenWidth() / 2.0f;
    gameData.camera.offset.y = GetScreenHeight() / 2.0f;

    if (IsKeyDown(KEY_A))
        gameData.camera.target.x -= gameData.cameraSpeed * deltaTime;
    if (IsKeyDown(KEY_D))
        gameData.camera.target.x += gameData.cameraSpeed * deltaTime;
    if (IsKeyDown(KEY_W))
        gameData.camera.target.y -= gameData.cameraSpeed * deltaTime;
    if (IsKeyDown(KEY_S))
        gameData.camera.target.y += gameData.cameraSpeed * deltaTime;

    BeginMode2D(gameData.camera);

    Vector2 topLeftView = GetScreenToWorld2D({0, 0}, gameData.camera);
    Vector2 bottomRightView = GetScreenToWorld2D({(float)GetScreenWidth(), (float)GetScreenHeight()}, gameData.camera);

    int startXView = (int)floorf(topLeftView.x - 1);
    int endXView = (int)floorf(bottomRightView.x + 1);
    int startYView = (int)floorf(topLeftView.y - 1);
    int endYView = (int)floorf(bottomRightView.y + 1);

    startXView = Clamp(startXView, 0, gameData.map.width - 1);
    endXView = Clamp(endXView, 0, gameData.map.width);
    startYView = Clamp(startYView, 0, gameData.map.height - 1);
    endYView = Clamp(endYView, 0, gameData.map.height);

    for (int x = startXView; x < endXView; ++x)
    {
        for (int y = startYView; y < endYView; ++y)
        {
            auto &block = gameData.map.getBlockUnsafe(x, y);
            if (block.type == Block::air)
                continue;

            DrawTexturePro(assetManager.T_textures, getTextureAtlas(block.type, 0, 32, 32), {(float)x, (float)y, 1, 1}, {}, 0, WHITE);
        }
    }

    EndMode2D();

    DrawFPS(10, 10);

    ImGui::Begin("Game controll");

    ImGui::SliderFloat("Camera zoom:", &gameData.camera.zoom, 5, 150);
    ImGui::SliderFloat("Camera speed:", &gameData.cameraSpeed, 5, 30);

    ImGui::End();

    return true;
}

void closeGame()
{
}