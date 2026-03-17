#include "map.hpp"

void Map::create(int w, int h)
{
    *this = {};
    width = w;
    height = h;
    mapData.resize(width * height);

    for (auto &element : mapData)
    {
        element = {};
    }
}

Block &Map::getBlockUnsafe(int x, int y)
{
    return mapData[x + y * width];
}

Block *Map::getBlockSafe(int x, int y)
{
    if (x < 0 || width < x || y < 0 || height < y)
    {
        return nullptr;
    }
    return &mapData[x + y * width];
}