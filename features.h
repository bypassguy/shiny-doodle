#pragma once
#include "common.h"
namespace gtm {
enum class Tab { Home, Player, Cosmetics, Fun, Games, Utilities, Credits };
inline const char* TabName(Tab t) {
    static const char* n[] = {"Home","Player","Cosmetics","Fun","Games","Utilities","Credits"};
    return n[(int)t];
}
struct Item {
    enum Kind { Toggle, Slider, Button } kind;
    Tab tab; std::string name;
    bool on = false;
    float value = 0, min = 0, max = 1;
    std::function<void()> action;  // Button
};
class Features {
public:
    Features();
    std::vector<Item>& items() { return items_; }
    void Update(float dt);
    Item* Find(const std::string& name);
private:
    std::vector<Item> items_;
    int platL_ = -1, platR_ = -1;
    bool gripL_ = false, gripR_ = false;
    float hue_ = 0;
    bool appliedOnce_ = false;
};
}
