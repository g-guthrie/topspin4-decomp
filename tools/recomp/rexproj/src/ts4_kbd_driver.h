// ts4_kbd_driver.h - keyboard-first input for the native Top Spin 4 port (ReXGlue host side).
//
// A ReXGlue InputDriver that presents the keyboard as a virtual Xbox 360 pad on guest user 0,
// using the portable mapper in ts4_keymap.h. It replaces ReXGlue's own MnK driver.
//
// Latency rules (docs/port/input-and-latency.md):
//   - key events update a key-state array on the UI thread as soon as SDL delivers them;
//   - the pad state is computed inside GetDeviceState, i.e. on the guest thread at the moment the
//     game calls XamInputGetState: nothing is cached per frame and nothing is queued;
//   - no smoothing, debounce or ramp; the packet number changes only when the state changes;
//   - a button tapped and released between two polls is reported by the next poll (once), and
//     keystroke events (XamInputGetKeystrokeEx) are queued at key time, so no press is lost.
//
// Environment:
//   TS4_KEYS=file            bindings (format in ts4_keymap.h; default ts4_keys.txt next to the
//                            executable, else the built-in defaults)
//   TS4_KBD_ALWAYS_ACTIVE=1  ignore window focus (headless tests; set by TS4_KEY_SCRIPT)
//   TS4_INPUT_LOG=file.csv   one row per key event and per guest poll (t_us, swap, thread, ...)
//   TS4_KEY_SCRIPT=file      inject key presses through the UI thread (pad-script grammar of
//                            ts4_script.h, with keys written k:<Name>, e.g. "+30 k:W+k:J")
//   TS4_KEY_SCRIPT_DELAY_US  inject this many microseconds after the VdSwap that makes a line due

#pragma once

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <fstream>
#include <functional>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>

#include <sys/syscall.h>
#include <unistd.h>

#include <rex/import_trace.h>
#include <rex/input/device_assignment.h>
#include <rex/input/input.h>
#include <rex/input/input_driver.h>
#include <rex/input/input_system.h>
#include <rex/input/nop/nop_input_driver.h>
#include <rex/input/sdl/sdl_input_driver.h>
#include <rex/logging.h>
#include <rex/ui/ui_event.h>
#include <rex/ui/window.h>
#include <rex/ui/window_listener.h>
#include <rex/ui/windowed_app_context.h>

#include "ts4_keymap.h"

namespace ts4 {
using namespace rex;

inline int64_t NowUs() {
  using namespace std::chrono;
  static const auto t0 = steady_clock::now();
  return duration_cast<microseconds>(steady_clock::now() - t0).count();
}

inline uint64_t SwapCount() { return rex::trace::GetImportCount("__imp__VdSwap"); }

class KeyboardDriver final : public rex::input::InputDriver,
                             public rex::ui::WindowInputListener,
                             public rex::ui::WindowListener {
 public:
  KeyboardDriver(ts4kb::Config cfg, bool always_active)
      : InputDriver(nullptr, 0), mapper_(std::move(cfg)), always_active_(always_active) {
    if (const char* p = std::getenv("TS4_INPUT_LOG")) {
      log_ = std::fopen(p, "w");
      if (log_) std::fprintf(log_, "t_us,swap,thread,kind,detail,buttons,lt,rt,lx,ly,rx,ry\n");
    }
  }
  ~KeyboardDriver() override {
    Detach();
    if (log_) std::fclose(log_);
  }

  X_STATUS Setup() override { return X_STATUS_SUCCESS; }

  void EnumerateDevices(std::vector<rex::input::DeviceInfo>& out) override {
    rex::input::DeviceInfo info;
    info.id = kDevice;
    info.name = "TS4 keyboard pad";
    info.synthetic = true;  // routed to guest user 0 by SlotAssignment
    out.push_back(info);
  }

  X_RESULT GetDeviceState(rex::input::DeviceId id, rex::input::X_INPUT_STATE* out) override {
    if (id != kDevice) return X_ERROR_DEVICE_NOT_CONNECTED;
    bool active = always_active_ || is_active();
    std::lock_guard lock(mutex_);
    ts4kb::Pad p = active ? mapper_.Compute() : ts4kb::Pad{};
    if (active) {
      // A tap that went down and up since the previous poll is shown once, so no press is lost
      // between two polls (a real pad would drop it). It adds no delay: a held key is read as is.
      p.buttons |= tap_buttons_;
      if (tap_lt_) p.lt = 255;
      if (tap_rt_) p.rt = 255;
    }
    tap_buttons_ = 0, tap_lt_ = tap_rt_ = false;
    if (on_poll) {
      // Before the packet number, so an edit counts as a state change. Menus read XInput
      // keystrokes, so an edited button state is also queued as keystroke events.
      ts4kb::Pad before = p;
      on_poll(p);
      bool edited = p != before;
      if (edited || hook_edited_) QueueKeystrokes(p);  // the press, then its release
      hook_edited_ = edited;
    }
    if (p != last_) last_ = p, packet_++;
    if (log_) Log("poll", active ? "" : "inactive", p);
    if (out) {
      std::memset(out, 0, sizeof(*out));
      out->packet_number = packet_;
      out->gamepad.buttons = p.buttons;
      out->gamepad.left_trigger = p.lt;
      out->gamepad.right_trigger = p.rt;
      out->gamepad.thumb_lx = p.lx;
      out->gamepad.thumb_ly = p.ly;
      out->gamepad.thumb_rx = p.rx;
      out->gamepad.thumb_ry = p.ry;
    }
    return X_ERROR_SUCCESS;
  }

  X_RESULT GetDeviceCapabilities(rex::input::DeviceId id, uint32_t,
                                 rex::input::X_INPUT_CAPABILITIES* caps) override {
    if (id != kDevice) return X_ERROR_DEVICE_NOT_CONNECTED;
    if (caps) {
      std::memset(caps, 0, sizeof(*caps));
      caps->type = 0x01;      // XINPUT_DEVTYPE_GAMEPAD
      caps->sub_type = 0x01;  // XINPUT_DEVSUBTYPE_GAMEPAD
      caps->gamepad.buttons = 0xFFFF;
      caps->gamepad.left_trigger = 0xFF;
      caps->gamepad.right_trigger = 0xFF;
      caps->gamepad.thumb_lx = int16_t(0x7FFF);
      caps->gamepad.thumb_ly = int16_t(0x7FFF);
      caps->gamepad.thumb_rx = int16_t(0x7FFF);
      caps->gamepad.thumb_ry = int16_t(0x7FFF);
    }
    return X_ERROR_SUCCESS;
  }

  X_RESULT SetDeviceVibration(rex::input::DeviceId id, rex::input::X_INPUT_VIBRATION*) override {
    return id == kDevice ? X_ERROR_SUCCESS : X_ERROR_DEVICE_NOT_CONNECTED;
  }

  // XAM keystrokes are events: they are queued when the key state changes (UI thread, see Key())
  // and handed out here in order, so a tap shorter than the game's keystroke poll still arrives.
  X_RESULT GetDeviceKeystroke(rex::input::DeviceId id, uint32_t,
                              rex::input::X_INPUT_KEYSTROKE* out) override {
    if (id != kDevice) return X_ERROR_DEVICE_NOT_CONNECTED;
    std::lock_guard lock(mutex_);
    if (keys_.empty()) return X_ERROR_EMPTY;
    auto [vk, flags] = keys_.front();
    keys_.pop_front();
    if (out) {
      std::memset(out, 0, sizeof(*out));
      out->virtual_key = vk;
      out->flags = flags;
    }
    return X_ERROR_SUCCESS;
  }

  void OnWindowAvailable(rex::ui::Window* window) override {
    if (!window) return;
    window_ = window;
    window->AddInputListener(this, window_z_order());
    window->AddListener(this);
  }

  // WindowInputListener (UI thread)
  void OnKeyDown(rex::ui::KeyEvent& e) override { Key(uint16_t(e.virtual_key()), true, "key"); }
  void OnKeyUp(rex::ui::KeyEvent& e) override { Key(uint16_t(e.virtual_key()), false, "key"); }

  // WindowListener (UI thread)
  void OnLostFocus(rex::ui::UISetupEvent&) override {
    std::lock_guard lock(mutex_);
    mapper_.ReleaseAll();  // no stuck keys after alt-tab
    QueueKeystrokes(mapper_.Compute());
    if (log_) Log("focus", "lost", mapper_.Compute());
  }
  void OnClosing(rex::ui::UIEvent&) override { Detach(); }

  // Test hook: deliver a key event through the UI thread, like an SDL key event would be.
  void InjectKey(uint8_t vk, bool down) {
    int64_t t = NowUs();
    if (window_)
      window_->app_context().CallInUIThread([this, vk, down, t] { Key(vk, down, "inject", t); });
    else
      Key(vk, down, "inject", t);
  }

  const ts4kb::Config& config() const { return mapper_.config(); }

  // Called on the guest thread inside every poll (after the state is computed), e.g. to log guest
  // memory at the exact moment the game reads the pad (TS4_POLL_WATCH in ts4_app.h).
  std::function<void(ts4kb::Pad&)> on_poll;  // may edit the state the game sees

 private:
  static constexpr auto kDevice = static_cast<rex::input::DeviceId>(0x54534B00);  // 'TSK'

  bool hook_edited_ = false;

  void Key(uint16_t vk, bool down, const char* kind, int64_t queued_us = -1) {
    if (vk > 255) return;
    std::lock_guard lock(mutex_);
    bool changed = down ? mapper_.KeyDown(uint8_t(vk)) : mapper_.KeyUp(uint8_t(vk));
    if (!changed) return;
    ts4kb::Pad p = mapper_.Compute();
    QueueKeystrokes(p);
    // Remember presses until the next poll (see GetDeviceState).
    tap_buttons_ |= p.buttons & ~last_.buttons;
    tap_lt_ |= p.lt && !last_.lt;
    tap_rt_ |= p.rt && !last_.rt;
    if (log_) {
      char d[48];
      std::snprintf(d, sizeof(d), "%s %s q%lld", ts4kb::NameFromVk(uint8_t(vk)), down ? "down" : "up",
                    (long long)(queued_us < 0 ? 0 : NowUs() - queued_us));
      Log(kind, d, p);
    }
  }

  void QueueKeystrokes(const ts4kb::Pad& p) {
    auto push = [this](uint16_t vk, uint16_t flags) {
      if (keys_.size() >= 64) keys_.pop_front();
      keys_.push_back({vk, flags});  // flags: 1 = key down, 2 = key up
    };
    uint16_t changed = p.buttons ^ key_pad_.buttons;
    for (auto& k : ts4kb::kPadVks)
      if (changed & k.mask) push(k.vk, (p.buttons & k.mask) ? 1 : 2);
    if (bool(p.lt) != bool(key_pad_.lt)) push(0x5806, p.lt ? 1 : 2);
    if (bool(p.rt) != bool(key_pad_.rt)) push(0x5807, p.rt ? 1 : 2);
    for (uint16_t base : {uint16_t(0x5820), uint16_t(0x5830)}) {
      bool left = base == 0x5820;
      uint16_t was = left ? ts4kb::ThumbVk(key_pad_.lx, key_pad_.ly, base)
                          : ts4kb::ThumbVk(key_pad_.rx, key_pad_.ry, base);
      uint16_t now = left ? ts4kb::ThumbVk(p.lx, p.ly, base) : ts4kb::ThumbVk(p.rx, p.ry, base);
      if (was == now) continue;
      if (was) push(was, 2);
      if (now) push(now, 1);
    }
    key_pad_ = p;
  }

  void Log(const char* kind, const char* detail, const ts4kb::Pad& p) {
    std::fprintf(log_, "%lld,%llu,%ld,%s,%s,0x%04X,%u,%u,%d,%d,%d,%d\n", (long long)NowUs(),
                 (unsigned long long)SwapCount(), (long)syscall(SYS_gettid), kind, detail,
                 p.buttons, p.lt, p.rt, p.lx, p.ly, p.rx, p.ry);
    if (++log_rows_ % 64 == 0) std::fflush(log_);
  }

  void Detach() {
    rex::ui::Window* w = window_;
    if (!w) return;
    window_ = nullptr;
    w->RemoveInputListener(this);
    w->RemoveListener(this);
  }

  ts4kb::Mapper mapper_;
  bool always_active_;
  std::mutex mutex_;
  ts4kb::Pad last_, key_pad_;
  uint16_t tap_buttons_ = 0;
  bool tap_lt_ = false, tap_rt_ = false;
  uint32_t packet_ = 1;
  std::deque<std::pair<uint16_t, uint16_t>> keys_;
  rex::ui::Window* window_ = nullptr;
  FILE* log_ = nullptr;
  uint64_t log_rows_ = 0;
};

inline KeyboardDriver*& ActiveKeyboard() {
  static KeyboardDriver* k = nullptr;
  return k;
}

inline ts4kb::Config LoadKeyConfig() {
  ts4kb::Config cfg = ts4kb::Config::Defaults();
  std::string path;
  if (const char* p = std::getenv("TS4_KEYS")) path = p;
  else path = "ts4_keys.txt";
  std::ifstream in(path);
  if (!in) {
    REXLOG_INFO("[ts4] keyboard: no bindings file '{}', using built-in defaults", path);
    return cfg;
  }
  std::stringstream ss;
  ss << in.rdbuf();
  std::string err;
  if (!cfg.Parse(ss.str(), &err)) REXLOG_WARN("[ts4] keyboard: {}: {}", path, err);
  REXLOG_INFO("[ts4] keyboard bindings from {}", path);
  return cfg;
}

// Real pads through SDL, plus the keyboard pad, plus the NOP stand-in; all feed guest user 0
// first (SlotAssignment: pads by connection order, synthetic devices on user 0).
inline std::unique_ptr<rex::input::InputSystem> CreateKeyboardFirstInputSystem(bool always_active) {
  auto input = std::make_unique<rex::input::InputSystem>(nullptr);
  auto sdl = std::make_unique<rex::input::sdl::SDLInputDriver>(nullptr, 0);
  if (sdl->Setup() == X_STATUS_SUCCESS) input->AddDriver(std::move(sdl));
  ts4kb::Config cfg = LoadKeyConfig();
  REXLOG_INFO("[ts4] keyboard bindings:\n{}", cfg.Describe());
  auto kbd = std::make_unique<KeyboardDriver>(std::move(cfg), always_active);
  ActiveKeyboard() = kbd.get();
  input->AddDriver(std::move(kbd));
  input->AddDriver(std::make_unique<rex::input::nop::NopInputDriver>(nullptr, 1));
  input->SetDeviceAssignment(std::make_unique<rex::input::SlotAssignment>());
  return input;
}

}  // namespace ts4
