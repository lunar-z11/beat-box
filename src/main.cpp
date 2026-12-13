#include <raylib.h>
#include <iostream>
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
    float PLAYER_SPEED = 2500 * (GetMonitorRefreshRate(0)/60);
    float DECEL_FACTOR = 50;

    // Init Player
    Player ball;
    ball.position.x = WINDOW_X/2;
    ball.position.y = WINDOW_Y/2;
    Texture2D verity = LoadTexture("assets/they-call-me-lord-verity-master-of-humanity-i-said-lord-verity-call-me-master-master.png");
    ball.hitbox.height = verity.height * 0.3;
    ball.hitbox.width = verity.width * 0.3;
    ball.object_hitbox.height = verity.height * 0.3;
    ball.object_hitbox.width = verity.width * 0.3;

    // Create Objects
    RectangleObject test;

    // Core loop
    while (!WindowShouldClose())
    {
        // Update hitbox
        ball.hitbox.x = ball.position.x;
        ball.hitbox.y = ball.position.y;

        // Take in user input
        if (IsKeyDown(KEY_D) or IsKeyDown(KEY_RIGHT)) {
            ball.speed.x = PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_A) or IsKeyDown(KEY_LEFT)) {
            ball.speed.x = -PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_S) or IsKeyDown(KEY_DOWN)) {
            ball.speed.y = PLAYER_SPEED;
        } 
        if (IsKeyDown(KEY_W) or IsKeyDown(KEY_UP)) {
            ball.speed.y = -PLAYER_SPEED;
        }

        // Decelerate
        if ((IsKeyUp(KEY_D) and IsKeyUp(KEY_RIGHT)) and ball.speed.x > 0.01) {
            ball.speed.x -= PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_A) and IsKeyUp(KEY_LEFT)) and ball.speed.x < -0.01) {
            ball.speed.x += PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_S) and IsKeyUp(KEY_DOWN)) and ball.speed.y > 0.01) {
            ball.speed.y -= PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_W) and IsKeyUp(KEY_UP)) and ball.speed.y < -0.01) {
            ball.speed.y += PLAYER_SPEED/DECEL_FACTOR;
        }

        // Calculate position change
        ball.position.x += (ball.speed.x/ball.mass) * GetFrameTime();
        ball.position.y += (ball.speed.y/ball.mass) * GetFrameTime();

        // Draw the screen
        BeginDrawing();
            ClearBackground(BACKGROUND_COLOR);
            DrawRectangle(ball.hitbox.x, ball.hitbox.y, ball.hitbox.width, ball.hitbox.height, WHITE);
            DrawTextureEx(verity, Vector2(ball.position.x, ball.position.y), 0, 0.3, Color{255, 255, 255, 255});
            DrawRectangle(test.position.x, test.position.y, test.size.x, test.size.y, test.color);
        EndDrawing();
    }

    // Exit
    UnloadTexture(verity);
    CloseWindow();
    return 0;
}
