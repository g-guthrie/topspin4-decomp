// Boot straight into a match, for automated testing (no menus).
//
//   TS4_QUICK_MATCH=SCENE[,SCENE...]  as soon as the RUI scene name equals one of these (checked on
//                                     the guest thread at every pad poll), ask the game to switch
//                                     to Part InGame exactly as Lua's ChangePart("InGame") does.
//                                     "1" means the default list: S4PG_InGame,S4MainMenu.
//                                     Until then it pulses START itself (6 of every 60 swaps), which
//                                     gets through the Loader intro, its "Press START" screen and
//                                     Swing's start screen with no key script. A jump from
//                                     S4StartScreen crashes (null write at 0x8: profile and practice
//                                     ground not set up yet), so the earliest safe point is the
//                                     practice ground.
//   TS4_QUICK_MATCH_DELAY=N           swaps the trigger scene must stay up first (default 300). A call
//                                     12 swaps after S4PG_InGame appeared crashed the module manager
//                                     (fn_886345E0 at 0x886355AC stores through manager+0x1C, still
//                                     null while the previous part change is finishing).
//   TS4_QUICK_MATCH_LOG=file.csv      swap, scene and result of every attempt.
//
// How (frontend-map.md section 3B): Lua ChangePart (handler 0x88794188) calls fn_887915F0(&hash),
// which sets XData ModuleManager/@NextModule = hash and engine+0x274 = 1. It returns 0 once queued
// and 1 while the script engine is busy (then we retry at the next poll). InGame = 0x1DCA7285.
// Match settings are left at the GameDB defaults. The call runs through ExecuteTrap, which saves and
// restores the whole guest register state, so it is safe inside the game's own XamInputGetState call.
// Needs the keyboard-first input driver (the default), since that is where the poll hook lives.
#pragma once

#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

#include <rex/logging.h>
#include <rex/import_trace.h>
#include <rex/memory/utils.h>
#include <rex/system/function_dispatcher.h>
#include <rex/system/xmemory.h>
#include <rex/system/xthread.h>

#include "ts4_keymap.h"
#include "ts4_script.h"

namespace ts4 {

class QuickMatch {
 public:
  static constexpr uint32_t kChangePartFn = 0x887915F0;
  static constexpr uint32_t kPartInGame = 0x1DCA7285;
  static constexpr const char* kSceneExpr = "[[[[[0x88D45A60]+0x1B0]+0x6C]+0x50]+0x60]";

  bool Init(rex::memory::Memory* mem, rex::runtime::FunctionDispatcher* fd) {
    const char* v = std::getenv("TS4_QUICK_MATCH");
    if (!v || !*v || std::string(v) == "0") return false;
    std::string list = std::string(v) == "1" ? "S4PG_InGame,S4MainMenu" : v;
    std::stringstream ss(list);
    for (std::string s; std::getline(ss, s, ',');)
      if (!s.empty()) triggers_.push_back(s);
    if (const char* d = std::getenv("TS4_QUICK_MATCH_DELAY")) delay_ = std::strtoull(d, nullptr, 10);
    mem_ = mem;
    fd_ = fd;
    arg_ = mem->SystemHeapAlloc(16);
    if (!arg_) return false;
    rex::memory::store_and_swap<uint32_t>(mem->TranslateVirtual<uint8_t*>(arg_), kPartInGame);
    if (const char* lp = std::getenv("TS4_QUICK_MATCH_LOG")) {
      log_ = std::fopen(lp, "w");
      if (log_) std::fprintf(log_, "swap,scene,result\n");
    }
    REXLOG_INFO("[ts4] quick match: ChangePart(InGame) at scene {}", list);
    return true;
  }

  // Guest thread, inside XamInputGetState. May edit the pad state the game is about to see.
  void OnPoll(ts4kb::Pad& pad) {
    if (done_ || !mem_) return;
    uint64_t now = SwapCount();
    std::string scene;
    bool have = ReadString(kSceneExpr, mem_, scene);
    bool on_trigger = false;
    for (auto& t : triggers_) on_trigger |= have && scene == t;
    // START opens the main menu from the practice ground, so stop pressing on a trigger scene.
    if (!on_trigger && now % 60 < 6) pad.buttons |= 0x0010;  // XINPUT_GAMEPAD_START
    if (!have) return;
    if (scene != last_scene_) last_scene_ = scene, scene_since_ = now;
    if (!pending_ && !(on_trigger && now >= scene_since_ + delay_)) return;
    auto* thread = rex::system::XThread::GetCurrentThread();
    if (!thread) return;
    uint64_t args[] = {arg_};
    uint64_t r = fd_->ExecuteTrap(thread->thread_state(), kChangePartFn, args, 1);
    uint64_t swap = now;
    if (log_) {
      std::fprintf(log_, "%llu,%s,%llu\n", (unsigned long long)swap, scene.c_str(), (unsigned long long)r);
      std::fflush(log_);
    }
    pending_ = (uint32_t)r != 0;  // busy: retry next poll
    if (!pending_) {
      done_ = true;
      REXLOG_INFO("[ts4] quick match: ChangePart(InGame) queued at swap {} on scene {}", swap, scene);
    }
  }

 private:
  static uint64_t SwapCount() { return rex::trace::GetImportCount("__imp__VdSwap"); }

  std::vector<std::string> triggers_;
  rex::memory::Memory* mem_ = nullptr;
  rex::runtime::FunctionDispatcher* fd_ = nullptr;
  uint32_t arg_ = 0;
  FILE* log_ = nullptr;
  std::string last_scene_;
  uint64_t scene_since_ = 0;
  uint64_t delay_ = 300;
  bool pending_ = false;
  bool done_ = false;
};

}  // namespace ts4
