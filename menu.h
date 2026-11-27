#pragma once
#include "features.h"
namespace gtm {
class Menu {
public:
    explicit Menu(Features& f) : f_(f) {}
    void Update(float dt);
private:
    Features& f_;
    bool open_ = false, prevBtn_ = false, prevTouch_ = false;
    Tab tab_ = Tab::Home;
    std::vector<DrawCmd> cmds_;
};
}
