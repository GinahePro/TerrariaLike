#pragma once
#include <raylib.h>

struct AssetManager
{
    Texture2D T_dirt;
    Texture2D T_textures = {};

    bool LoadAll();
};
