#include <raylib.h>

int main(void) {
    // Initialization
    float WINDOW_X = 1280;
    float WINDOW_Y = 720;
    InitWindow(WINDOW_X, WINDOW_Y, "Hole in the Wall");
    SetTargetFPS(GetMonitorRefreshRate(0));
    SetExitKey(KEY_E);

    // Constants
    float SPEED = 250 * (GetMonitorRefreshRate(0)/60);
    float DECEL_FACTOR = 50;

    // Variables
    float ball_x = WINDOW_X/2;
    float ball_y = WINDOW_Y/2;
    float speed_x = 0;
    float speed_y = 0;
    Color green = {20, 120, 120, 255};

    // Core loop
    while (!WindowShouldClose())
    {
        // Take in user input
        if (IsKeyDown(KEY_D)) {
            speed_x = SPEED;
        } 
        if (IsKeyDown(KEY_A)) {
            speed_x = -SPEED;
        } 
        if (IsKeyDown(KEY_S)) {
            speed_y = SPEED;
        } 
        if (IsKeyDown(KEY_W)) {
            speed_y = -SPEED;
        }

        // Decelerate
        if (IsKeyUp(KEY_D) and speed_x > 0.01) {
            speed_x -= SPEED/DECEL_FACTOR;
        }
        if (IsKeyUp(KEY_A) and speed_x < -0.01) {
            speed_x += SPEED/DECEL_FACTOR;
        }
        if (IsKeyUp(KEY_S) and speed_y > 0.01) {
            speed_y -= SPEED/DECEL_FACTOR;
        }
        if (IsKeyUp(KEY_W) and speed_y < -0.01) {
            speed_y += SPEED/DECEL_FACTOR;
        }

        // Calculate position change
        ball_x += speed_x * GetFrameTime();
        ball_y += speed_y * GetFrameTime();

        // Draw the screen
        BeginDrawing();
            DrawText(TextFormat("Press E to exit"), 5, 5, 20, WHITE);
            ClearBackground(green);
            DrawCircle(ball_x, ball_y, 20, WHITE);
        EndDrawing();
    }

    // Exit
    CloseWindow();
    return 0;
}
