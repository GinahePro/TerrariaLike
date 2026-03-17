#include <gameMain.hpp>
#include <raylib.h>
#include <assetManager.hpp>
#include <map.hpp>
#include <raymath.h>
#include <helper.hpp>

struct GameData
{
    Map map;
    Camera2D camera;

} gameData;

AssetManager assetManager{};

bool initGame()
{
    assetManager.LoadAll();
    gameData.map.create(800, 200);

    for (int x = 0; x < gameData.map.width; ++x)
    {
        for (int y = 0; y < gameData.map.height; ++y)
        {
            gameData.map.getBlockUnsafe(x, y).type = x % Block::BLOCKS_COUNT;
        }
    }

    gameData.camera.target = {0, 0};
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
        gameData.camera.target.x -= 10.f * deltaTime;
    if (IsKeyDown(KEY_D))
        gameData.camera.target.x += 10.f * deltaTime;
    if (IsKeyDown(KEY_W))
        gameData.camera.target.y -= 10.f * deltaTime;
    if (IsKeyDown(KEY_S))
        gameData.camera.target.y += 10.f * deltaTime;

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

            DrawTexturePro(assetManager.T_textures, getTextureAtlas(x, 0, 32, 32), {(float)x, (float)y, 1, 1}, {}, 0, WHITE);
        }
    }

    EndMode2D();

    DrawFPS(10, 10);
    return true;
}

void closeGame()
{
}