// Unit test for tools/recomp/rexproj/src/ts4_keymap.h (standard library only).
//   c++ -std=c++17 -O1 -Wall -I tools/recomp/rexproj/src tools/recomp/tests/test_keymap.cpp -o /tmp/t && /tmp/t
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>

#include "ts4_keymap.h"

static int failures = 0;
#define CHECK(c)                                              \
  do {                                                        \
    if (!(c)) std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c), failures++; \
  } while (0)

using namespace ts4kb;

// The game's left-stick channel: radial dead zone 0.4, (m - dz) / (1 - dz) (input_map.yaml).
static double GamePower(int16_t x, int16_t y, double dz = 0.4) {
  double mag = std::sqrt(double(x) * x + double(y) * y);
  if (mag <= dz * 32767) return 0;
  double m = std::min(mag / 32767, 1.0);
  return (m - dz) / (1 - dz);
}

int main(int argc, char** argv) {
  Mapper m;
  const uint8_t W = 'W', A = 'A', S = 'S', D = 'D', J = 'J', SHIFT = 0x10, SPACE = 0x20;

  CHECK(m.Compute() == Pad{});
  // Cardinal and diagonal: the same magnitude (full power) in all 8 directions.
  m.KeyDown(W);
  Pad p = m.Compute();
  CHECK(p.lx == 0 && p.ly == 32767);
  m.KeyDown(D);
  p = m.Compute();
  CHECK(p.lx == p.ly && std::abs(p.lx - 23170) <= 1);
  CHECK(std::fabs(GamePower(p.lx, p.ly) - 1.0) < 1e-3);
  // SOCD last-wins: A pressed after D -> left.
  m.KeyDown(A);
  p = m.Compute();
  CHECK(p.lx < 0 && p.ly > 0);
  m.KeyUp(A);
  p = m.Compute();
  CHECK(p.lx > 0);
  // Auto-repeat downs do not change the press order.
  CHECK(!m.KeyDown(D));
  m.KeyUp(W), m.KeyUp(D);
  CHECK(m.Compute() == Pad{});

  // Walk modifier: the game sees walk_power after its dead zone.
  m.KeyDown(SHIFT), m.KeyDown(S);
  p = m.Compute();
  CHECK(std::fabs(GamePower(p.lx, p.ly) - 0.5) < 2e-3);
  m.KeyDown(A);
  p = m.Compute();
  CHECK(std::fabs(GamePower(p.lx, p.ly) - 0.5) < 2e-3);
  m.ReleaseAll();

  // Buttons and triggers.
  m.KeyDown(J), m.KeyDown(SPACE);
  p = m.Compute();
  CHECK(p.buttons == kPadA && p.rt == 255 && p.lt == 0);
  m.ReleaseAll();

  // SOCD neutral / first.
  Config c = Config::Defaults();
  std::string err;
  CHECK(c.Parse("socd = neutral\n", &err));
  m.SetConfig(c);
  m.KeyDown(A), m.KeyDown(D);
  CHECK(m.Compute().lx == 0);
  m.ReleaseAll();
  CHECK(c.Parse("socd = first\n", &err));
  m.SetConfig(c);
  m.KeyDown(A), m.KeyDown(D);
  CHECK(m.Compute().lx < 0);
  m.ReleaseAll();

  // Rebinding, DOM names, errors.
  c = Config::Defaults();
  CHECK(c.Parse("a = KeyZ, Digit1  # flat\nlstick_up = ArrowUp\n", &err));
  m.SetConfig(c);
  m.KeyDown('Z');
  CHECK(m.Compute().buttons == kPadA);
  m.ReleaseAll();
  m.KeyDown('J');
  CHECK(m.Compute().buttons == 0);
  m.ReleaseAll();
  m.KeyDown(0x26);
  CHECK(m.Compute().ly == 32767);
  m.ReleaseAll();
  err.clear();
  CHECK(!c.Parse("bogus = Q\na = NoSuchKey\n", &err));
  CHECK(err.find("bogus") != std::string::npos && err.find("NoSuchKey") != std::string::npos);

  // The shipped ts4_keys.txt parses and equals the built-in defaults.
  if (argc > 1) {
    std::ifstream in(argv[1]);
    std::stringstream ss;
    ss << in.rdbuf();
    Config f = Config::Defaults();
    for (auto& k : f.keys) k.clear();
    err.clear();
    CHECK(f.Parse(ss.str(), &err));
    if (!err.empty()) std::printf("%s", err.c_str());
    CHECK(f.Describe() == Config::Defaults().Describe());
    CHECK(std::fabs(f.walk_power - 0.5f) < 1e-6 && f.socd == Socd::kLastWins);
  }

  // Keystroke helpers.
  CHECK(ThumbVk(0, 32767, 0x5820) == 0x5820);
  CHECK(ThumbVk(-23170, 23170, 0x5820) == 0x5824);
  CHECK(ThumbVk(0, 0, 0x5820) == 0);

  std::printf(failures ? "%d FAILED\n" : "ok\n", failures);
  return failures != 0;
}
