#include "features.h"
#include "game_bridge.h"
#include <cmath>
namespace gtm {
static Item T(Tab t, const char* n) { Item i; i.kind = Item::Toggle; i.tab = t; i.name = n; return i; }
static Item S(Tab t, const char* n, float v, float lo, float hi) {
    Item i; i.kind = Item::Slider; i.tab = t; i.name = n; i.value = v; i.min = lo; i.max = hi; return i;
}
static void HsvToRgb(float h, float& r, float& g, float& b) {
    float f = h * 6; int i = (int)f; float q = f - i;
    switch (i % 6) { case 0: r=1;g=q;b=0;break; case 1: r=1-q;g=1;b=0;break; case 2: r=0;g=1;b=q;break;
                     case 3: r=0;g=1-q;b=1;break; case 4: r=q;g=0;b=1;break; default: r=1;g=0;b=1-q; }
}
Features::Features() {
    // Home / Player
    items_.push_back(T(Tab::Player, "Fly"));
    items_.push_back(T(Tab::Player, "Joystick Fly"));
    items_.push_back(T(Tab::Player, "No Clip"));
    items_.push_back(T(Tab::Player, "Speed Boost"));
    items_.push_back(S(Tab::Player, "Speed Multiplier", 1.3f, 1.0f, 3.0f));
    items_.push_back(S(Tab::Player, "Fly Speed", 6.0f, 2.0f, 20.0f));
    items_.push_back(T(Tab::Player, "Low Gravity"));
    items_.push_back(T(Tab::Player, "Big Monke"));
    items_.push_back(T(Tab::Player, "Small Monke"));
    items_.push_back(T(Tab::Player, "Invisible"));
    items_.push_back(T(Tab::Player, "Smooth Turn"));
    items_.push_back(S(Tab::Player, "Turn Speed", 120.f, 30.f, 300.f));
    // Cosmetics
    items_.push_back(T(Tab::Cosmetics, "RGB Monke"));
    items_.push_back(T(Tab::Cosmetics, "Neon Arms"));
    items_.push_back(T(Tab::Cosmetics, "Tracer Trails"));
    // Fun: platforms
    items_.push_back(T(Tab::Fun, "Platforms"));
    items_.push_back(T(Tab::Fun, "Invisible Platforms"));
    items_.push_back(T(Tab::Fun, "Sticky Platforms"));
    // Utilities
    items_.push_back(T(Tab::Utilities, "Disable Splash"));
    Item leave; leave.kind = Item::Button; leave.tab = Tab::Utilities; leave.name = "Leave Room";
    leave.action = [] { Bridge::LeaveRoom(); };
    items_.push_back(leave);
}
Item* Features::Find(const std::string& n) {
    for (auto& i : items_) if (i.name == n) return &i;
    return nullptr;
}
void Features::Update(float dt) {
    auto on = [&](const char* n) { auto* i = Find(n); return i && i->on; };
    auto val = [&](const char* n) { auto* i = Find(n); return i ? i->value : 0.f; };

    Bridge::SetGravityScale(on("Low Gravity") ? 0.35f : 1.f);
    Bridge::SetBodyCollision(!on("No Clip"));
    Bridge::SetSpeedMultiplier(on("Speed Boost") ? val("Speed Multiplier") : 1.f);
    Bridge::SetPlayerScale(on("Big Monke") ? 2.f : on("Small Monke") ? 0.5f : 1.f);
    Bridge::SetInvisible(on("Invisible"));
    Bridge::SetNeonArms(on("Neon Arms"));
    Bridge::SetTracers(on("Tracer Trails"));
    if (on("Disable Splash")) Bridge::SkipSplash();

    // Fly: hold right trigger to move where you look
    if (on("Fly") && Bridge::Trigger(Hand::Right)) {
        Vec3 f = Bridge::HeadForward(); float s = val("Fly Speed") * dt;
        Bridge::AddVelocity({f.x * s, f.y * s, f.z * s});
    }
    // Joystick fly: left stick moves relative to head direction
    if (on("Joystick Fly")) {
        Vec2 st = Bridge::Stick(Hand::Left); Vec3 f = Bridge::HeadForward();
        float s = val("Fly Speed") * dt;
        Bridge::AddVelocity({f.x * st.y * s, f.y * st.y * s, f.z * st.y * s});
    }
    // Smooth turn: right stick X
    if (on("Smooth Turn")) {
        float x = Bridge::Stick(Hand::Right).x;
        if (std::fabs(x) > 0.2f) Bridge::TurnPlayer(x * val("Turn Speed") * dt);
    }
    // RGB monke
    if (on("RGB Monke")) {
        hue_ = std::fmod(hue_ + dt * 0.25f, 1.f);
        float r, g, b; HsvToRgb(hue_, r, g, b); Bridge::SetPlayerColor(r, g, b);
    }
    // Platforms: hold grip to spawn under that hand, release to remove
    if (on("Platforms")) {
        bool inv = on("Invisible Platforms"), sticky = on("Sticky Platforms");
        auto handle = [&](Hand h, bool& was, int& id) {
            bool g = Bridge::Grip(h);
            if (g && !was) id = Bridge::SpawnPlatform(h, inv, sticky);
            if (!g && was && id >= 0) { Bridge::DespawnPlatform(id); id = -1; }
            was = g;
        };
        handle(Hand::Left, gripL_, platL_);
        handle(Hand::Right, gripR_, platR_);
    }
}
}
