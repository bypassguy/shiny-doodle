#include "menu.h"
#include "game_bridge.h"
#include "il2cpp_helper.h"
#include "game_config.h"
#include <memory>
#include <thread>
#include <chrono>
#ifdef HAVE_DOBBY
#include <dobby.h>   // https://github.com/jmpews/Dobby (add it to the project and link it)
#endif
static std::unique_ptr<gtm::Features> g_features;
static std::unique_ptr<gtm::Menu> g_menu;
static void (*g_orig)(void*, void*) = nullptr;

static float DeltaTime() {
    static void* m;
    if (!m) m = il2::Method(il2::Class("UnityEngine.CoreModule", "UnityEngine", "Time"), "get_deltaTime", 0);
    void* b = il2::Invoke(m, nullptr, nullptr);
    return b ? *(float*)il2::Unbox(b) : 0.014f;
}
extern "C" __attribute__((visibility("default"))) void gtmenu_tick(float dt) {
    g_features->Update(dt);
    g_menu->Update(dt);
}
static void HookedUpdate(void* self, void* mi) {
    if (g_orig) g_orig(self, mi);
    gtmenu_tick(DeltaTime());
}
static void Loader() {
    while (!il2::Init()) std::this_thread::sleep_for(std::chrono::seconds(1));
    void* m = nullptr;
    while (!m) {  // wait until the game's assemblies are loaded
        std::this_thread::sleep_for(std::chrono::seconds(1));
        m = il2::Method(il2::Class(TARGET_ASSEMBLY, TARGET_NAMESPACE, TARGET_CLASS), TARGET_METHOD, 0);
    }
#ifdef HAVE_DOBBY
    DobbyHook(il2::MethodPtr(m), (void*)HookedUpdate, (void**)&g_orig);
    gtm::Bridge::Log("hooked update");
#else
    gtm::Bridge::Log("no hook library: build with -DHAVE_DOBBY=ON");
#endif
}
extern "C" __attribute__((constructor)) static void gtmenu_load() {
    g_features = std::make_unique<gtm::Features>();
    g_menu = std::make_unique<gtm::Menu>(*g_features);
    std::thread(Loader).detach();
}
