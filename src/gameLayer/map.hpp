#pragma once
#include <block.hpp>
#include <vector>

struct Map
{
    std::vector<Block> mapData;

    int width;
    int height;

    void create(int w, int h);
    void draw();

    Block &getBlockUnsafe(int x, int y);
    Block *getBlockSafe(int x, int y);
};
