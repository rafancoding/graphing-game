#include "include/raylib-cpp.hpp"

constexpr int SCREEN_WIDTH = 800;
constexpr int SCREEN_HEIGHT = 450;

constexpr double SCALE = 50.0;
constexpr double ORIGIN_X = SCREEN_WIDTH / 2;
constexpr double ORIGIN_Y = SCREEN_HEIGHT / 2;

constexpr double START_X = -10.0;
constexpr double END_X = 10.0;
constexpr double STEP = 0.01;

int main()
{
    raylib::Window window = { SCREEN_WIDTH, SCREEN_HEIGHT, "Graph" };

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        auto toScreen = [&](double x, double y) -> Vector2
        {
            return { static_cast<float>(ORIGIN_X + x * SCALE), static_cast<float>(ORIGIN_Y - y * SCALE) };
        };

        DrawLine(0, ORIGIN_Y, SCREEN_WIDTH, ORIGIN_Y, GRAY);
        DrawLine(ORIGIN_X, 0, ORIGIN_X, SCREEN_HEIGHT, GRAY);

        for (double x = START_X; x < END_X; x += STEP)
        {
            double y1 = x * x;
            double nextX = x + STEP;
            double y2 = nextX * nextX;

            Vector2 p1 = toScreen(x, y1);
            Vector2 p2 = toScreen(nextX, y2);

            DrawLineV(p1, p2, BLUE);
        }

        EndDrawing();
    }

    return 0;
}