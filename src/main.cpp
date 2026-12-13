#include <raylib.h>
#include "objects.cpp"

int main(void) {
    // Init Window
    float WINDOW_X = 1280;
    float WINDOW_Y = 720;
    Color BACKGROUND_COLOR = {20, 120, 120, 255};
    InitWindow(WINDOW_X, WINDOW_Y, "Hole in the Wall v0.1");
    SetTargetFPS(GetMonitorRefreshRate(0));
    SetExitKey(KEY_E);

    // Constants
    float PLAYER_SPEED = 250 * (GetMonitorRefreshRate(0)/60);
    float DECEL_FACTOR = 25;

    // Init Player
    Player ball;
    ball.position_x = WINDOW_X/2;
    ball.position_y = WINDOW_Y/2;
    Texture2D verity = LoadTexture("assets/verity_png__by_dantyxsrc_dmfcmo0-fullview.png");

    // Core loop
    while (!WindowShouldClose())
    {
        // Take in user input
        if (IsKeyDown(KEY_D) or IsKeyDown(KEY_RIGHT)) {
            ball.speed_x = PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_A) or IsKeyDown(KEY_LEFT)) {
            ball.speed_x = -PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_S) or IsKeyDown(KEY_DOWN)) {
            ball.speed_y = PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_W) or IsKeyDown(KEY_UP)) {
            ball.speed_y = -PLAYER_SPEED;
        }

        // Decelerate
        if ((IsKeyUp(KEY_D) and IsKeyUp(KEY_RIGHT)) and ball.speed_x > 0.01) {
            ball.speed_x -= PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_A) and IsKeyUp(KEY_LEFT)) and ball.speed_x < -0.01) {
            ball.speed_x += PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_S) and IsKeyUp(KEY_DOWN)) and ball.speed_y > 0.01) {
            ball.speed_y -= PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_W) and IsKeyUp(KEY_UP)) and ball.speed_y < -0.01) {
            ball.speed_y += PLAYER_SPEED/DECEL_FACTOR;
        }

        // Calculate position change
        ball.position_x += ball.speed_x * GetFrameTime();
        ball.position_y += ball.speed_y * GetFrameTime();

        // Draw the screen
        BeginDrawing();
            DrawText(TextFormat("Press E to exit"), 5, 5, 20, WHITE);
            ClearBackground(BACKGROUND_COLOR);
            DrawTextureEx(verity, Vector2(ball.position_x, ball.position_y), 0, 0.3, Color{255, 255, 255, 255});
        EndDrawing();
    }

    // Exit
    UnloadTexture(verity);
    CloseWindow();
    return 0;
}
