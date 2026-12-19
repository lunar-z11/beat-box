#include <raylib.h>

// ALL OF THE GAME OBJECTS REST HERE!!!! PART ONE OF MY TERRIBLE CODE ORGANIZATION

namespace {
    // Struct for player instances
    struct Player {
    public:
        Vector2 speed = Vector2(0, 0);
        Vector2 position = Vector2(0, 0);
        float size = 20;
        float mass = 10;
        Color color = WHITE;
        bool gravity = false;

        Rectangle hitbox_offset = {0, 0, size, size};
        [[nodiscard]] Rectangle GetHitbox() const {
            return Rectangle {
                position.x + hitbox_offset.x,
                position.y + hitbox_offset.y,
                hitbox_offset.width,
                hitbox_offset.height
            };
        }

        Rectangle obj_hitbox_offset = {0, 0, size, size};
        [[nodiscard]] Rectangle GetObjHitbox() const {
            return Rectangle {
                position.x + obj_hitbox_offset.x,
                position.y + obj_hitbox_offset.y,
                obj_hitbox_offset.width,
                obj_hitbox_offset.height
            };
        }
    };

    // Layout for rectangle shapes
    class RectangleObject {
    public:
        Vector2 position = Vector2(500, 500);
        Vector2 speed = Vector2(0, 0);
        Vector2 size = Vector2(100, 100);
        bool gravity = false;
        Color color = WHITE;
        Rectangle hitbox_offset = {0, 0, size.x, size.y};

        [[nodiscard]] Rectangle GetHitbox() const {
            return Rectangle {
                position.x + hitbox_offset.x,
                position.y + hitbox_offset.y,
                hitbox_offset.width,
                hitbox_offset.height
            };
        }
    };
}
