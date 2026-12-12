// ts4_keymap.h - keyboard -> virtual Xbox 360 pad mapping for the Top Spin 4 port.
//
// Portable core: C++17, standard library only, no ReXGlue or SDL types. The native host driver
// (ts4_kbd_driver.h) and the browser build use the same code; the browser layer only has to turn
// KeyboardEvent.code strings into key codes (VkFromName accepts the DOM names too) and call
// KeyDown/KeyUp from its event handlers, then call Compute() when the game polls the pad.
//
// Key codes are Windows virtual-key numbers (0..255), the numbering ReXGlue's VirtualKey uses.
//
// Design rules (docs/port/input-and-latency.md):
//   - no smoothing, no ramp, no debounce: Compute() is a pure function of the keys held *now*;
//   - the state is computed when the game polls (XamInputGetState), never cached per frame;
//   - 8-way digital -> analog: unit-circle directions (diagonal = 0.7071 per axis) so the stick
//     magnitude is the same in all 8 directions;
//   - the "walk" modifier scales the left stick so that the game, after its own 0.4 radial dead
//     zone ((m - 0.4) / 0.6, input_map.yaml), sees exactly walk_power;
//   - SOCD (both opposite keys held): last-pressed wins by default; "neutral" and "first" optional.
//
// Config text (one binding per line, '#' comments), see tools/recomp/rexproj/ts4_keys.txt:
//   a = J, Enter            # pad control = key, key, ...   ("none" or empty = unbound)
//   socd = last | neutral | first
//   walk_power = 0.5         # post-dead-zone stick power while the walk key is held (0..1)
//   dead_zone = 0.4          # the game's radial dead zone (compensated by walk_power)

#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace ts4kb {

// XINPUT_GAMEPAD button masks.
enum : uint16_t {
  kPadUp = 0x0001, kPadDown = 0x0002, kPadLeft = 0x0004, kPadRight = 0x0008,
  kPadStart = 0x0010, kPadBack = 0x0020, kPadLS = 0x0040, kPadRS = 0x0080,
  kPadLB = 0x0100, kPadRB = 0x0200, kPadA = 0x1000, kPadB = 0x2000, kPadX = 0x4000, kPadY = 0x8000,
};

// Bindable pad controls. Order is the config order.
enum Action : uint8_t {
  kA, kB, kX, kY, kLB, kRB, kLT, kRT, kStart, kBack, kLS, kRS,
  kDUp, kDDown, kDLeft, kDRight,
  kLUp, kLDown, kLLeft, kLRight,
  kRUp, kRDown, kRLeft, kRRight,
  kWalk,
  kActionCount
};

struct ActionInfo {
  const char* name;  // config key
  uint16_t mask;     // XINPUT button mask (0 for axes/triggers/modifier)
};
inline constexpr ActionInfo kActions[kActionCount] = {
    {"a", kPadA}, {"b", kPadB}, {"x", kPadX}, {"y", kPadY}, {"lb", kPadLB}, {"rb", kPadRB},
    {"lt", 0}, {"rt", 0}, {"start", kPadStart}, {"back", kPadBack}, {"ls", kPadLS}, {"rs", kPadRS},
    {"dpad_up", kPadUp}, {"dpad_down", kPadDown}, {"dpad_left", kPadLeft}, {"dpad_right", kPadRight},
    {"lstick_up", 0}, {"lstick_down", 0}, {"lstick_left", 0}, {"lstick_right", 0},
    {"rstick_up", 0}, {"rstick_down", 0}, {"rstick_left", 0}, {"rstick_right", 0},
    {"walk", 0},
};

// Key names: our own short names, Windows-style names and DOM KeyboardEvent.code names.
struct KeyName {
  const char* name;
  uint8_t vk;
};
inline constexpr KeyName kKeyNames[] = {
    {"Backspace", 0x08}, {"Back", 0x08}, {"Tab", 0x09}, {"Enter", 0x0D}, {"Return", 0x0D},
    {"NumpadEnter", 0x0D}, {"Shift", 0x10}, {"ShiftLeft", 0x10}, {"ShiftRight", 0x10},
    {"Ctrl", 0x11}, {"Control", 0x11}, {"ControlLeft", 0x11}, {"ControlRight", 0x11},
    {"Alt", 0x12}, {"AltLeft", 0x12}, {"AltRight", 0x12}, {"Pause", 0x13}, {"CapsLock", 0x14},
    {"Escape", 0x1B}, {"Esc", 0x1B}, {"Space", 0x20}, {"PageUp", 0x21}, {"PageDown", 0x22},
    {"End", 0x23}, {"Home", 0x24}, {"Left", 0x25}, {"ArrowLeft", 0x25}, {"Up", 0x26},
    {"ArrowUp", 0x26}, {"Right", 0x27}, {"ArrowRight", 0x27}, {"Down", 0x28}, {"ArrowDown", 0x28},
    {"Insert", 0x2D}, {"Delete", 0x2E},
    {"Numpad0", 0x60}, {"Numpad1", 0x61}, {"Numpad2", 0x62}, {"Numpad3", 0x63}, {"Numpad4", 0x64},
    {"Numpad5", 0x65}, {"Numpad6", 0x66}, {"Numpad7", 0x67}, {"Numpad8", 0x68}, {"Numpad9", 0x69},
    {"NumpadMultiply", 0x6A}, {"NumpadAdd", 0x6B}, {"NumpadSubtract", 0x6D},
    {"NumpadDecimal", 0x6E}, {"NumpadDivide", 0x6F},
    {"Semicolon", 0xBA}, {"Equal", 0xBB}, {"Equals", 0xBB}, {"Comma", 0xBC}, {"Minus", 0xBD},
    {"Period", 0xBE}, {"Slash", 0xBF}, {"Backquote", 0xC0}, {"BracketLeft", 0xDB},
    {"LBracket", 0xDB}, {"Backslash", 0xDC}, {"BracketRight", 0xDD}, {"RBracket", 0xDD},
    {"Quote", 0xDE},
};

inline bool IEquals(const std::string& a, const char* b) {
  size_t n = std::strlen(b);
  if (a.size() != n) return false;
  for (size_t i = 0; i < n; i++)
    if (std::tolower((unsigned char)a[i]) != std::tolower((unsigned char)b[i])) return false;
  return true;
}

// 0 = unknown. Accepts "W", "KeyW", "7", "Digit7", "F5", "Space", "ArrowUp", ...
inline uint8_t VkFromName(std::string s) {
  if (s.size() == 4 && (s.rfind("Key", 0) == 0) && std::isalpha((unsigned char)s[3])) s = s.substr(3);
  if (s.size() == 6 && s.rfind("Digit", 0) == 0 && std::isdigit((unsigned char)s[5])) s = s.substr(5);
  if (s.size() == 1) {
    char c = char(std::toupper((unsigned char)s[0]));
    if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) return uint8_t(c);
  }
  if ((s[0] == 'F' || s[0] == 'f') && s.size() <= 3 && s.size() >= 2) {
    int n = std::atoi(s.c_str() + 1);
    if (n >= 1 && n <= 24) return uint8_t(0x70 + n - 1);
  }
  for (auto& k : kKeyNames)
    if (IEquals(s, k.name)) return k.vk;
  return 0;
}

inline const char* NameFromVk(uint8_t vk) {
  static char buf[4];
  if ((vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9')) {
    buf[0] = char(vk), buf[1] = 0;
    return buf;
  }
  for (auto& k : kKeyNames)
    if (k.vk == vk) return k.name;
  return "?";
}

enum class Socd : uint8_t { kLastWins, kNeutral, kFirstWins };

struct Config {
  std::vector<uint8_t> keys[kActionCount];
  Socd socd = Socd::kLastWins;
  float walk_power = 0.5f;  // post-dead-zone power with the walk modifier held
  float dead_zone = 0.4f;   // the game's radial dead zone (input_map.yaml sticks[*].dead_zone)

  // Defaults; identical to tools/recomp/rexproj/ts4_keys.txt.
  static Config Defaults() {
    Config c;
    auto set = [&](Action a, std::initializer_list<const char*> names) {
      c.keys[a].clear();
      for (auto* n : names) c.keys[a].push_back(VkFromName(n));
    };
    set(kLUp, {"W"}); set(kLDown, {"S"}); set(kLLeft, {"A"}); set(kLRight, {"D"});
    set(kWalk, {"Shift"});
    set(kA, {"J", "Enter"}); set(kB, {"K", "Backspace"}); set(kX, {"L"}); set(kY, {"I"});
    set(kRT, {"Space", "O"}); set(kLT, {"U"});
    set(kRB, {"E"}); set(kLB, {"Q"});
    set(kRUp, {"Up"}); set(kRDown, {"Down"}); set(kRLeft, {"Left"}); set(kRRight, {"Right"});
    set(kStart, {"Escape", "P"}); set(kBack, {"Tab"});
    return c;
  }

  // Applies config text on top of the current bindings. A line names a control and replaces its
  // whole key list. Unknown names are reported through `err` (one message per line) and skipped.
  bool Parse(const std::string& text, std::string* err = nullptr) {
    bool ok = true;
    size_t pos = 0;
    int lineno = 0;
    while (pos <= text.size()) {
      size_t nl = text.find('\n', pos);
      std::string line = text.substr(pos, nl == std::string::npos ? std::string::npos : nl - pos);
      pos = nl == std::string::npos ? text.size() + 1 : nl + 1;
      lineno++;
      if (auto h = line.find('#'); h != std::string::npos) line.resize(h);
      auto eq = line.find('=');
      if (eq == std::string::npos) {
        if (Trim(line).empty()) continue;
        ok = false;
        if (err) *err += "line " + std::to_string(lineno) + ": expected 'name = value'\n";
        continue;
      }
      std::string key = Trim(line.substr(0, eq)), val = Trim(line.substr(eq + 1));
      if (IEquals(key, "socd")) {
        if (IEquals(val, "last")) socd = Socd::kLastWins;
        else if (IEquals(val, "neutral")) socd = Socd::kNeutral;
        else if (IEquals(val, "first")) socd = Socd::kFirstWins;
        else {
          ok = false;
          if (err) *err += "line " + std::to_string(lineno) + ": socd = last|neutral|first\n";
        }
        continue;
      }
      if (IEquals(key, "walk_power")) { walk_power = std::clamp(std::strtof(val.c_str(), nullptr), 0.f, 1.f); continue; }
      if (IEquals(key, "dead_zone")) { dead_zone = std::clamp(std::strtof(val.c_str(), nullptr), 0.f, 0.95f); continue; }
      int a = -1;
      for (int i = 0; i < kActionCount; i++)
        if (IEquals(key, kActions[i].name)) a = i;
      if (a < 0) {
        ok = false;
        if (err) *err += "line " + std::to_string(lineno) + ": unknown control '" + key + "'\n";
        continue;
      }
      keys[a].clear();
      size_t p = 0;
      while (p <= val.size()) {
        size_t c = val.find(',', p);
        std::string tok = Trim(val.substr(p, c == std::string::npos ? std::string::npos : c - p));
        p = c == std::string::npos ? val.size() + 1 : c + 1;
        if (tok.empty() || IEquals(tok, "none")) continue;
        uint8_t vk = VkFromName(tok);
        if (!vk) {
          ok = false;
          if (err) *err += "line " + std::to_string(lineno) + ": unknown key '" + tok + "'\n";
          continue;
        }
        keys[a].push_back(vk);
      }
    }
    return ok;
  }

  std::string Describe() const {
    std::string s;
    for (int i = 0; i < kActionCount; i++) {
      s += kActions[i].name;
      s += " =";
      for (size_t k = 0; k < keys[i].size(); k++) s += (k ? ", " : " "), s += NameFromVk(keys[i][k]);
      s += "\n";
    }
    return s;
  }

 private:
  static std::string Trim(std::string s) {
    while (!s.empty() && std::isspace((unsigned char)s.back())) s.pop_back();
    size_t i = 0;
    while (i < s.size() && std::isspace((unsigned char)s[i])) i++;
    return s.substr(i);
  }
};

struct Pad {
  uint16_t buttons = 0;
  uint8_t lt = 0, rt = 0;
  int16_t lx = 0, ly = 0, rx = 0, ry = 0;
  bool operator==(const Pad& o) const {
    return buttons == o.buttons && lt == o.lt && rt == o.rt && lx == o.lx && ly == o.ly &&
           rx == o.rx && ry == o.ry;
  }
  bool operator!=(const Pad& o) const { return !(*this == o); }
};

// Key state + mapping. Not thread-safe; the caller serialises KeyDown/KeyUp/Compute.
class Mapper {
 public:
  explicit Mapper(Config cfg = Config::Defaults()) : cfg_(std::move(cfg)) {}

  const Config& config() const { return cfg_; }
  void SetConfig(Config cfg) { cfg_ = std::move(cfg); }

  // Returns true when the key changed state (OS auto-repeat downs return false).
  bool KeyDown(uint8_t vk) {
    if (down_seq_[vk]) return false;
    down_seq_[vk] = ++seq_;
    return true;
  }
  bool KeyUp(uint8_t vk) {
    if (!down_seq_[vk]) return false;
    down_seq_[vk] = 0;
    return true;
  }
  void ReleaseAll() { std::memset(down_seq_, 0, sizeof(down_seq_)); }
  bool IsDown(uint8_t vk) const { return down_seq_[vk] != 0; }

  Pad Compute() const {
    Pad p;
    for (int a = 0; a < kActionCount; a++)
      if (kActions[a].mask && Held(Action(a))) p.buttons |= kActions[a].mask;
    p.lt = Held(kLT) ? 255 : 0;
    p.rt = Held(kRT) ? 255 : 0;
    float lpow = Held(kWalk) ? RawForPower(cfg_.walk_power) : 1.f;
    Stick(Axis(kLLeft, kLRight), Axis(kLDown, kLUp), lpow, p.lx, p.ly);
    Stick(Axis(kRLeft, kRRight), Axis(kRDown, kRUp), 1.f, p.rx, p.ry);
    return p;
  }

  // Raw stick magnitude (0..1 of 32767) at which the game's radial dead zone outputs `power`.
  float RawForPower(float power) const {
    if (power <= 0.f) return 0.f;
    return std::min(1.f, cfg_.dead_zone + (1.f - cfg_.dead_zone) * power);
  }

 private:
  // Latest press sequence among the keys bound to an action (0 = not held).
  uint32_t HeldSeq(Action a) const {
    uint32_t s = 0;
    for (uint8_t vk : cfg_.keys[a]) s = std::max(s, down_seq_[vk]);
    return s;
  }
  // Earliest press among held keys bound to an action (for first-wins).
  uint32_t FirstSeq(Action a) const {
    uint32_t s = 0;
    for (uint8_t vk : cfg_.keys[a])
      if (down_seq_[vk] && (!s || down_seq_[vk] < s)) s = down_seq_[vk];
    return s;
  }
  bool Held(Action a) const { return HeldSeq(a) != 0; }

  int Axis(Action neg, Action pos) const {
    uint32_t n = HeldSeq(neg), p = HeldSeq(pos);
    if (!n && !p) return 0;
    if (!n) return 1;
    if (!p) return -1;
    switch (cfg_.socd) {
      case Socd::kNeutral: return 0;
      case Socd::kFirstWins: return FirstSeq(neg) < FirstSeq(pos) ? -1 : 1;
      case Socd::kLastWins:
      default: return n > p ? -1 : 1;
    }
  }

  static void Stick(int dx, int dy, float mag, int16_t& x, int16_t& y) {
    if (!dx && !dy) {
      x = y = 0;
      return;
    }
    float s = (dx && dy) ? 0.70710678f : 1.f;
    x = int16_t(std::lround(dx * s * mag * 32767.f));
    y = int16_t(std::lround(dy * s * mag * 32767.f));
  }

  Config cfg_;
  uint32_t down_seq_[256] = {};
  uint32_t seq_ = 0;
};

// XInput VK_PAD_* keystroke codes for button and left/right-stick direction edges (the game reads
// XamInputGetKeystrokeEx in the front end).
struct PadVk {
  uint16_t mask;
  uint16_t vk;
};
inline constexpr PadVk kPadVks[] = {
    {kPadA, 0x5800}, {kPadB, 0x5801}, {kPadX, 0x5802}, {kPadY, 0x5803}, {kPadRB, 0x5804},
    {kPadLB, 0x5805}, {kPadUp, 0x5810}, {kPadDown, 0x5811}, {kPadLeft, 0x5812},
    {kPadRight, 0x5813}, {kPadStart, 0x5814}, {kPadBack, 0x5815}, {kPadLS, 0x5816},
    {kPadRS, 0x5817},
};

// Thumbstick direction as the VK_PAD_xTHUMB_* code (0 = centred). Base 0x5820 left, 0x5830 right.
inline uint16_t ThumbVk(int16_t x, int16_t y, uint16_t base) {
  constexpr int kT = 32767 / 2;  // XInput keystroke threshold (half deflection)
  bool u = y > kT, d = y < -kT, r = x > kT, l = x < -kT;
  if (u && l) return base + 4;
  if (u && r) return base + 5;
  if (d && r) return base + 6;
  if (d && l) return base + 7;
  if (u) return base + 0;
  if (d) return base + 1;
  if (r) return base + 2;
  if (l) return base + 3;
  return 0;
}

}  // namespace ts4kb
