#include <raylib.h>

// ALL OF THE GAME OBJECTS REST HERE!!!! PART ONE OF MY TERRIBLE CODE ORGANIZATION

/*
Believe it or not, this is the class for the player. Wow.

Sincerely,
Graeme
*/

class Player {
    public:
        Vector2 speed = Vector2(0, 0);
        Vector2 position = Vector2(0, 0);
        float size = 20;
        float mass = 10;
        Color color = WHITE;
        Rectangle hitbox = {position.x, position.y, size-2, size-2};
        Rectangle object_hitbox = {position.x, position.y, size, size};
        bool gravity = false;
};

/*
Really?

With love,
Also Graeme
*/

// Layout for rectangle shapes

class RectangleObject {
    public:
        Vector2 position = Vector2(0, 0);
        Vector2 speed = Vector2(0, 0);
        Vector2 size = Vector2(10, 10);
        bool gravity = false;
        Color color = WHITE;
        Rectangle hitbox = {position.x, position.y, size.x, size.y};
};

// The copious amount of comments is definitely not in place to make the actual codebase bigger than the fucking Makefile...
// Obviously not.