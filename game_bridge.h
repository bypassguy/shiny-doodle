#pragma once
#include "common.h"
// Everything game-specific lives behind this interface. Each function has a
// TODO in game_bridge.cpp: implement it for the one fan game/version you target
// (resolve the game's methods via its Il2Cpp metadata or your mod loader's hook API).
namespace gtm::Bridge {
Vec2 Stick(Hand h);
bool Trigger(Hand h);
bool Grip(Hand h);
bool LeftMenuButton();               // e.g. left Y / menu button
Vec3 HeadForward();
Vec3 HandPos(Hand h);
Vec3 RightFingerInLeftHandSpace();   // index fingertip relative to left hand
void AddVelocity(const Vec3& v);
void SetGravityScale(float s);
void SetBodyCollision(bool on);
void SetSpeedMultiplier(float m);
void SetPlayerScale(float s);
void SetInvisible(bool on);
void SetPlayerColor(float r, float g, float b);
void SetNeonArms(bool on);
void SetTracers(bool on);
void TurnPlayer(float degrees);
int  SpawnPlatform(Hand h, bool invisible, bool sticky);
void DespawnPlatform(int handle);
void LeaveRoom();
void SkipSplash();
void RenderPanel(const std::vector<DrawCmd>& cmds);  // attach to left hand
void Log(const char* msg);
}
