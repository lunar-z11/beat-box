#include <raylib.h>

// ALL OF THE GAME OBJECTS REST HERE!!!! PART ONE OF MY TERRIBLE CODE ORGANIZATION

/*
Believe it or not, this is the class for the player. Wow.

Sincerely,
Graeme
*/

class Player {
    public:
        float speed_x = 0;
        float speed_y = 0;
        float position_x = 0;
        float position_y = 0;
        float size = 20;
        Color color = WHITE;
        Rectangle hitbox = {position_x, position_y, size-2, size-2};
        Rectangle object_hitbox = {position_x, position_y, size, size};
};

/*
Really?

With love,
Also Graeme
*/

// The copious amount of comments is definitely not in place to make the actual codebase bigger than the fucking Makefile...
// Obviously not.