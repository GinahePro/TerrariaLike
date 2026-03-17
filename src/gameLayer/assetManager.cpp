#include "assetManager.hpp"

bool AssetManager::LoadAll()
{
    T_dirt = LoadTexture(RESSOURCES_PATH "dirt.png");
    T_textures = LoadTexture(RESSOURCES_PATH "textures.png");
    return true;
}