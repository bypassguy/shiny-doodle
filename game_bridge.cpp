// TODO: implement each function for YOUR target game + version.
// Until you do, these are safe no-ops so the library builds and loads.
#include "game_bridge.h"
#include <android/log.h>
#include "il2cpp_helper.h"
namespace gtm::Bridge {
void Log(const char* m) { __android_log_print(ANDROID_LOG_INFO, "gtmenu", "%s", m); }
Vec2 Stick(Hand) { return {}; }                 // TODO: read XR thumbstick
bool Trigger(Hand) { return false; }            // TODO
bool Grip(Hand) { return false; }               // TODO
bool LeftMenuButton() { return false; }         // TODO
Vec3 HeadForward() {                            // Unity Camera.main.transform.forward
    static void *camMain, *getT, *getF;
    if (!camMain) {
        void* cam = il2::Class("UnityEngine.CoreModule", "UnityEngine", "Camera");
        void* comp = il2::Class("UnityEngine.CoreModule", "UnityEngine", "Component");
        void* tr = il2::Class("UnityEngine.CoreModule", "UnityEngine", "Transform");
        camMain = il2::Method(cam, "get_main", 0); getT = il2::Method(comp, "get_transform", 0);
        getF = il2::Method(tr, "get_forward", 0);
    }
    void* c = il2::Invoke(camMain, nullptr, nullptr);
    void* t = c ? il2::Invoke(getT, c, nullptr) : nullptr;
    void* f = t ? il2::Invoke(getF, t, nullptr) : nullptr;
    if (f) return *(Vec3*)il2::Unbox(f);
    return {0, 0, 1};
}
Vec3 HandPos(Hand) { return {}; }               // TODO
Vec3 RightFingerInLeftHandSpace() { return {0, 0, 1}; } // TODO
void AddVelocity(const Vec3&) {}                // TODO: player rigidbody
void SetGravityScale(float s) {                 // Unity Physics.gravity (works if the game uses Rigidbody gravity)
    static void* m;
    if (!m) m = il2::Method(il2::Class("UnityEngine.PhysicsModule", "UnityEngine", "Physics"), "set_gravity", 1);
    Vec3 g{0, -9.81f * s, 0}; void* a[1] = {&g}; il2::Invoke(m, nullptr, a);
}
// TODO (original note)
void SetBodyCollision(bool) {}                  // TODO: body collider enable
void SetSpeedMultiplier(float) {}               // TODO: game's jump/speed multiplier
void SetPlayerScale(float) {}                   // TODO
void SetInvisible(bool) {}                      // TODO (local rig renderers)
void SetPlayerColor(float, float, float) {}     // TODO: game's color setter
void SetNeonArms(bool) {}                       // TODO
void SetTracers(bool) {}                        // TODO: TrailRenderer on hands
void TurnPlayer(float) {}                       // TODO: rotate rig around head
int  SpawnPlatform(Hand, bool, bool) { return -1; } // TODO: cube collider; sticky = high friction
void DespawnPlatform(int) {}                    // TODO
void LeaveRoom() {}                             // TODO: game's disconnect call
void SkipSplash() {}                            // TODO
void RenderPanel(const std::vector<DrawCmd>&) {} // TODO: draw quads/text parented to left hand
}
