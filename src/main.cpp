#include <raylib.h>
#include "objects.cpp"

int main(void) {
    // Init Window
    float WINDOW_X = 1280;
    float WINDOW_Y = 720;
    Color BACKGROUND_COLOR = {80, 200, 80, 20};
    InitWindow(WINDOW_X, WINDOW_Y, "Hole in the Wall v0.1");
    SetTargetFPS(GetMonitorRefreshRate(0));
    SetExitKey(KEY_E);

    // Constants
    float PLAYER_SPEED = 250 * (GetMonitorRefreshRate(0)/60);
    float DECEL_FACTOR = 50;

    // Init Player
    Player ball;
    ball.position_x = WINDOW_X/2;
    ball.position_y = WINDOW_Y/2;

    // Core loop
    while (!WindowShouldClose())
    {
        // Take in user input
        if (IsKeyDown(KEY_D)) {
            ball.speed_x = PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_A)) {
            ball.speed_x = -PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_S)) {
            ball.speed_y = PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_W)) {
            ball.speed_y = -PLAYER_SPEED;
        }

        // Decelerate
        if (IsKeyUp(KEY_D) and ball.speed_x > 0.01) {
            ball.speed_x -= PLAYER_SPEED/DECEL_FACTOR;
        }
        if (IsKeyUp(KEY_A) and ball.speed_x < -0.01) {
            ball.speed_x += PLAYER_SPEED/DECEL_FACTOR;
        }
        if (IsKeyUp(KEY_S) and ball.speed_y > 0.01) {
            ball.speed_y -= PLAYER_SPEED/DECEL_FACTOR;
        }
        if (IsKeyUp(KEY_W) and ball.speed_y < -0.01) {
            ball.speed_y += PLAYER_SPEED/DECEL_FACTOR;
        }

        // Calculate position change
        ball.position_x += ball.speed_x * GetFrameTime();
        ball.position_y += ball.speed_y * GetFrameTime();

        // Draw the screen
        BeginDrawing();
            DrawText(TextFormat("Press E to exit"), 5, 5, 20, WHITE);
            ClearBackground(BACKGROUND_COLOR);
            DrawCircle(ball.position_x, ball.position_y, ball.size, ball.color);
        EndDrawing();
    }

    // Exit
    CloseWindow();
    return 0;
}
