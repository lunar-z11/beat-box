#include <raylib.h>
#include <vector>
#include <typeinfo>
#include "objects.cpp"

int main() {
    // Init Window
    constexpr int WINDOW_X = 1280;
    constexpr int WINDOW_Y = 720;
    InitWindow(WINDOW_X, WINDOW_Y, "Hole in the Wall v0.1");
    SetTargetFPS(GetMonitorRefreshRate(0));
    SetExitKey(KEY_E);

    // Init Player
    Player ball;
    ball.position.x = static_cast<float>(WINDOW_X)/2.0f;
    ball.position.y = static_cast<float>(WINDOW_Y)/2.0f;
    Texture2D verity = LoadTexture("assets/they-call-me-lord-verity-master-of-humanity-i-said-lord-verity-call-me-master-master.png");
    constexpr float SPRITE_SCALE = 0.3f;
    ball.hitbox_offset.height = static_cast<float>(verity.height) * SPRITE_SCALE;
    ball.hitbox_offset.width = static_cast<float>(verity.width) * SPRITE_SCALE;
    ball.obj_hitbox_offset.height = static_cast<float>(verity.height) * SPRITE_SCALE;
    ball.obj_hitbox_offset.width = static_cast<float>(verity.width) * SPRITE_SCALE;

    // Create Non-Player Objects
    std::vector<RectangleObject> objects = {};
    RectangleObject test;
    RectangleObject test2;
    test2.position = Vector2(1000, 100);
    objects.push_back(test);
    objects.push_back(test2);

    // Core loop
    while (!WindowShouldClose())
    {
        // Speed stats
        float PLAYER_SPEED = 5000;
        float DECEL_FACTOR = 25; // Number of frames it takes to decelerate

        // Get frame time
        float frame_time = GetFrameTime();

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
        if ((IsKeyUp(KEY_D) and IsKeyUp(KEY_RIGHT)) and ball.speed.x > 0.01f) {
            ball.speed.x -= PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_A) and IsKeyUp(KEY_LEFT)) and ball.speed.x < -0.01f) {
            ball.speed.x += PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_S) and IsKeyUp(KEY_DOWN)) and ball.speed.y > 0.01f) {
            ball.speed.y -= PLAYER_SPEED/DECEL_FACTOR;
        }
        if ((IsKeyUp(KEY_W) and IsKeyUp(KEY_UP)) and ball.speed.y < -0.01f) {
            ball.speed.y += PLAYER_SPEED/DECEL_FACTOR;
        }

        // Collisions, apply speed to objects, etc.
        // Move along X once, then resolve X overlaps against every object
        ball.position.x += (ball.speed.x/ball.mass) * frame_time;
        for (const auto & object : objects) {
            Rectangle pl_box = ball.GetHitbox();
            Rectangle obj_hitbox = object.GetHitbox();
            if (CheckCollisionRecs(pl_box, obj_hitbox)) {
                if (ball.speed.x > 0) {
                    ball.position.x = obj_hitbox.x - pl_box.width - ball.hitbox_offset.x;
                } else if (ball.speed.x < 0) {
                    ball.position.x = obj_hitbox.x + obj_hitbox.width - ball.hitbox_offset.x;
                }
                ball.speed.x = 0;
            }
        }

        // Move along Y once, then resolve Y overlaps against every object
        ball.position.y += (ball.speed.y/ball.mass) * frame_time;
        for (const auto & object : objects) {
            Rectangle pl_box = ball.GetHitbox();
            if (Rectangle obj_hitbox = object.GetHitbox(); CheckCollisionRecs(pl_box, obj_hitbox)) {
                if (ball.speed.y > 0) {
                    ball.position.y = obj_hitbox.y - pl_box.height - ball.hitbox_offset.y;
                } else if (ball.speed.y < 0) {
                    ball.position.y = obj_hitbox.y + obj_hitbox.height - ball.hitbox_offset.y;
                }
                ball.speed.y = 0;
            }
        }

        // Draw the screen
        BeginDrawing();
            ClearBackground({.r = 20, .g = 120, .b = 120, .a = 255});
            DrawTextureEx(verity,
                Vector2(ball.position.x, ball.position.y),
                0,
                SPRITE_SCALE,
                Color{.r = 255, .g = 255, .b = 255, .a = 255});
            for (auto & object : objects) {
                if (typeid(object) == typeid(RectangleObject)) {
                    RectangleObject rect = object;
                    DrawRectangleV(Vector2(rect.position.x, rect.position.y),
                        Vector2(rect.size.x, rect.size.y),
                        rect.color);
                }
            }
        EndDrawing();
    }

    // Exit
    UnloadTexture(verity);
    CloseWindow();
    return 0;
}
