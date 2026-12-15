#include <raylib.h>
#include <vector>
#include <typeinfo>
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
    float PLAYER_SPEED = 5000;
    float DECEL_FACTOR = 25; // Number of frames it takes to decelerate

    // Init Player
    Player ball;
    ball.position.x = WINDOW_X/2;
    ball.position.y = WINDOW_Y/2;
    Texture2D verity = LoadTexture("assets/they-call-me-lord-verity-master-of-humanity-i-said-lord-verity-call-me-master-master.png");
    ball.hitbox_offset.height = verity.height * 0.3;
    ball.hitbox_offset.width = verity.width * 0.3;
    ball.obj_hitbox_offset.height = verity.height * 0.3;
    ball.obj_hitbox_offset.width = verity.width * 0.3;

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

        // Collisions, apply speed to objects, etc.
        // Move along X once, then resolve X overlaps against every object
        ball.position.x += (ball.speed.x/ball.mass) * frame_time;
        for (int obj = 0; obj < static_cast<int>(objects.size()); obj++) {
            Rectangle pl_box = ball.GetHitbox();
            Rectangle obj_hitbox = objects[obj].GetHitbox();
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
        for (int obj = 0; obj < static_cast<int>(objects.size()); obj++) {
            Rectangle pl_box = ball.GetHitbox();
            Rectangle obj_hitbox = objects[obj].GetHitbox();
            if (CheckCollisionRecs(pl_box, obj_hitbox)) {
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
            ClearBackground(BACKGROUND_COLOR);
            DrawTextureEx(verity, Vector2(ball.position.x, ball.position.y), 0, 0.3, Color{255, 255, 255, 255});
            for (int obj = 0; obj < static_cast<int>(objects.size()); obj++) {
                if (typeid(objects[obj]).name() ) {
                    RectangleObject rect = objects[obj];
                    DrawRectangle(rect.position.x, rect.position.y, rect.size.x, rect.size.y, rect.color);
                }
            }
        EndDrawing();
    }

    // Exit
    UnloadTexture(verity);
    CloseWindow();
    return 0;
}
