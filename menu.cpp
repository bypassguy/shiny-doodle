#include "menu.h"
#include "game_bridge.h"
#include <cmath>
namespace gtm {
static const Color BG{0.05f,0.03f,0.10f,0.92f}, ACC{0.45f,0.20f,1.0f,1.f},
                   DIM{0.18f,0.12f,0.30f,1.f}, TXT{0.9f,0.85f,1.f,1.f};
static bool In(float px, float py, float x, float y, float w, float h) {
    return px >= x && px <= x + w && py >= y && py <= y + h;
}
void Menu::Update(float) {
    bool btn = Bridge::LeftMenuButton();
    if (btn && !prevBtn_) open_ = !open_;       // toggle handheld menu
    prevBtn_ = btn;
    cmds_.clear();
    if (!open_) { Bridge::RenderPanel(cmds_); return; }

    Vec3 fp = Bridge::RightFingerInLeftHandSpace();
    bool touching = std::fabs(fp.z) < 0.02f;
    bool tap = touching && !prevTouch_;
    prevTouch_ = touching;

    // Panel: 0.30 x 0.20 m, origin at bottom-left
    cmds_.push_back({DrawCmd::Quad, 0, 0, 0.30f, 0.20f, BG, ""});
    cmds_.push_back({DrawCmd::Text, 0.10f, 0.18f, 0, 0, ACC, "GORILLA MOD MENU"});

    // Sidebar tabs
    for (int i = 0; i < 7; ++i) {
        float y = 0.15f - i * 0.021f;
        bool sel = (int)tab_ == i;
        cmds_.push_back({DrawCmd::Quad, 0.005f, y, 0.06f, 0.019f, sel ? ACC : DIM, ""});
        cmds_.push_back({DrawCmd::Text, 0.01f, y + 0.004f, 0, 0, TXT, TabName((Tab)i)});
        if (tap && In(fp.x, fp.y, 0.005f, y, 0.06f, 0.019f)) tab_ = (Tab)i;
    }
    // Rows for the selected tab
    float y = 0.15f;
    for (auto& it : f_.items()) {
        if (it.tab != tab_) continue;
        const float x = 0.075f, w = 0.215f, h = 0.019f;
        bool hit = tap && In(fp.x, fp.y, x, y, w, h);
        cmds_.push_back({DrawCmd::Quad, x, y, w, h, DIM, ""});
        cmds_.push_back({DrawCmd::Text, x + 0.005f, y + 0.004f, 0, 0, TXT, it.name});
        if (it.kind == Item::Toggle) {
            if (hit) it.on = !it.on;
            cmds_.push_back({DrawCmd::Quad, x + w - 0.03f, y + 0.003f, 0.025f, 0.013f, it.on ? ACC : BG, ""});
        } else if (it.kind == Item::Slider) {
            float step = (it.max - it.min) * 0.1f;
            if (hit) it.value = fp.x < x + w / 2 ? std::fmax(it.min, it.value - step)
                                                  : std::fmin(it.max, it.value + step);
            cmds_.push_back({DrawCmd::Text, x + w - 0.05f, y + 0.004f, 0, 0, ACC, std::to_string((int)(it.value * 10) / 10.0f)});
        } else if (hit && it.action) it.action();
        y -= 0.021f;
    }
    Bridge::RenderPanel(cmds_);
}
}
