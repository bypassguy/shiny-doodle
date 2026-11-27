#pragma once
#include <string>
#include <vector>
#include <functional>
namespace gtm {
struct Vec2 { float x = 0, y = 0; };
struct Vec3 { float x = 0, y = 0, z = 0; };
enum class Hand { Left, Right };
struct Color { float r, g, b, a; };

// One thing the menu wants drawn this frame, in left-hand-local metres.
struct DrawCmd {
    enum Type { Quad, Text } type;
    float x, y, w, h;
    Color color;
    std::string text;
};
}
