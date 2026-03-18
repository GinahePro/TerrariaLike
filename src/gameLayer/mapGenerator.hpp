#include <map.hpp>
#include <random>

// Function to check the point
int checkpoint(int fx, int fy, int a, int b, int c, int x, int y)
{

    float left = pow(a * x + b * y + c, 2) / (pow(a, 2) + pow(b, 2));
    float right = pow(x - fx, 2) + pow(y - fy, 2);

    // checking the equation of
    // parabola with the given point

    return left - right;
}

void generateMap(Map &map, int width, int height, int seed = 123)
{
    std::mt19937_64 rd{0};
    std::uniform_real_distribution uid{-0.3f, 0.3f};

    map.create(width, height);

    int a = -1;
    int b = 1;
    int c = -height / 2 - 40;

    // TODO : Cleanup
    // WHAT IS THIS : Some experimentation for first biome design
    // int maxHeight = height / 2;
    // for (int x = 0; x < map.width; ++x)
    // {

    //     if (x > 200)
    //     {
    //         maxHeight = height / 2 - 60;
    //     }

    //     for (int y = maxHeight; y < map.height; ++y)
    //     {
    //         if (checkpoint(60, 200 + 10, a, b, c, x, y) < 0)
    //         {
    //             map.getBlockUnsafe(x, y).type = Block::stone;
    //         }
    //     }
    // }

    float maxHeight = height / 2;
    float steepness = 0.f;
    for (int x = 0; x < map.width; ++x)
    {
        steepness += uid(rd);
        steepness = Clamp(steepness, -2, 2);
        steepness -= 0.1 * steepness;
        maxHeight += steepness;
        maxHeight = Clamp(maxHeight, 0, map.height - 1);
        map.getBlockUnsafe(x, (int)maxHeight).type = Block::grassBlock;
        for (int y = (int)maxHeight + 1; y < map.height; ++y)
        {
            map.getBlockUnsafe(x, y).type = Block::dirt;
        }
    }
};