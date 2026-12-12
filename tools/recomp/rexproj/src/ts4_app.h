// ts4 - ReXGlue host app for the Top Spin 4 bring-up (generated scaffold + RC2 hooks).
//
// Everything is driven by environment variables so a run can be scripted headlessly:
//   TS4_ISO=path             mount the owner's disc image; game:/d: point at it once default.xex
//                            has been loaded from game_data_root
//   REX_IMPORT_TRACE_DIR=d   import-call counters -> d/imports_latest.tsv every 2 s
//   TS4_INPUT_SCRIPT=file    scripted pad for user 0 (see ts4_script.h for the format); replaces
//                            the SDL / keyboard drivers
//   TS4_SCRIPT_LOG=file.csv  swap at which each wait/idle line of the script cleared or timed out
//   TS4_SHOT_DIR=d           capture the guest output image to d/frame_<swap>.ppm ...
//   TS4_SHOT_EVERY=n         ... every n VdSwap calls (default 30)
//   TS4_WATCH=file           guest-memory values to log (see ts4_script.h) ...
//   TS4_WATCH_OUT=file.csv   ... one row per VdSwap (default <TS4_SHOT_DIR>/watch.csv)
//   TS4_FRAME_LOG=file.csv   swap count and wall time per second (frame rate measurement)
//   TS4_EXIT_AT_SWAP=n       hard-exit after n VdSwap calls
//   TS4_DUMP_PHYS=addr:size  dump a guest physical range next to each capture (phys_<swap>.bin)
//   TS4_KBD=0                keep ReXGlue's default input (SDL + MnK) instead of the keyboard-first
//                            driver (ts4_kbd_driver.h: TS4_KEYS, TS4_INPUT_LOG, TS4_KEY_SCRIPT, ...)
//   TS4_SWAP_LOG=file.csv    host time (us, same clock as TS4_INPUT_LOG) of every VdSwap seen
//   TS4_QUICK_MATCH=1        boot straight into a match (ts4_quickmatch.h)
//   TS4_POLL_WATCH=file      watch list (TS4_WATCH format) evaluated on the guest thread inside
//                            every keyboard-pad poll -> TS4_POLL_WATCH_OUT (default
//                            <TS4_SHOT_DIR>/pollwatch.csv): exact per-poll game state

#pragma once

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <thread>

#include <rex/filesystem/devices/disc_image_device.h>
#include <rex/filesystem/vfs.h>
#include <rex/import_trace.h>
#include <rex/logging.h>
#include <rex/rex_app.h>
#include <rex/runtime.h>
#include <rex/system/interfaces/graphics.h>
#include <rex/system/xmemory.h>
#include <rex/ui/presenter.h>

#include "ts4_kbd_driver.h"
#include "ts4_quickmatch.h"
#include "ts4_script.h"

class Ts4App : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(rex::ui::WindowedAppContext& ctx) {
    return std::unique_ptr<Ts4App>(new Ts4App(ctx, "ts4", PPCImageConfig));
  }

  ~Ts4App() override {
    stop_.store(true);
    if (dumper_.joinable()) dumper_.join();
    if (frame_thread_.joinable()) frame_thread_.join();
    if (key_thread_.joinable()) key_thread_.join();
  }

 protected:
  void OnPreSetup(rex::RuntimeConfig& config) override {
    if (const char* script = std::getenv("TS4_INPUT_SCRIPT")) {
      std::string path = script;
      config.input_factory = [path](bool) -> std::unique_ptr<rex::system::IInputSystem> {
        return ts4::CreateScriptInputSystem(path);
      };
      REXLOG_INFO("[ts4] scripted input from {}", path);
    } else if (!(std::getenv("TS4_KBD") && std::string(std::getenv("TS4_KBD")) == "0")) {
      bool always = std::getenv("TS4_KEY_SCRIPT") || std::getenv("TS4_KBD_ALWAYS_ACTIVE");
      config.input_factory = [always](bool) -> std::unique_ptr<rex::system::IInputSystem> {
        return ts4::CreateKeyboardFirstInputSystem(always);
      };
      REXLOG_INFO("[ts4] keyboard-first input (SDL pads + keyboard pad)");
    }
  }

  void OnPostLoadXexImage() override {
    ts4::ScriptMemory() = runtime()->memory();
    StartImportDumper();
    StartFrameThread();
    StartKeyScript();
    StartPollWatch();
    StartQuickMatch();
    const char* iso = std::getenv("TS4_ISO");
    if (!iso || !*iso) return;
    auto* fs = runtime()->file_system();
    constexpr const char* kMount = "\\Device\\Cdrom0";
    auto dev = std::make_unique<rex::filesystem::DiscImageDevice>(kMount, iso);
    if (!dev->Initialize()) {
      REXLOG_ERROR("[ts4] failed to open disc image {}", iso);
      return;
    }
    REXLOG_INFO("[ts4] disc image {}: {} files", iso, dev->file_count());
    fs->RegisterDevice(std::move(dev));
    fs->UnregisterSymbolicLink("game:");
    fs->UnregisterSymbolicLink("d:");
    fs->RegisterSymbolicLink("game:", kMount);
    fs->RegisterSymbolicLink("d:", kMount);
    REXLOG_INFO("[ts4] game: and d: now point at {}", kMount);
  }

  void OnShutdown() override { DumpImports("shutdown"); }

 private:
  static long EnvLong(const char* name, long def) {
    const char* v = std::getenv(name);
    return v && *v ? std::strtol(v, nullptr, 0) : def;
  }

  void DumpImports(const char* label) {
    const char* dir = std::getenv("REX_IMPORT_TRACE_DIR");
    if (!dir) return;
    std::string path = std::string(dir) + "/imports_latest.tsv";
    rex::trace::DumpImportCounts(path.c_str(), label);
  }

  void StartImportDumper() {
    if (!std::getenv("REX_IMPORT_TRACE_DIR") || dumper_.joinable()) return;
    dumper_ = std::thread([this] {
      while (!stop_.load()) {
        for (int i = 0; i < 20 && !stop_.load(); i++)
          std::this_thread::sleep_for(std::chrono::milliseconds(100));
        DumpImports("periodic");
      }
    });
  }

  // Polls the VdSwap counter: frame captures, memory watch rows, frame-rate log, exit.
  void StartFrameThread() {
    if (frame_thread_.joinable()) return;
    const char* shot_dir = std::getenv("TS4_SHOT_DIR");
    const char* watch = std::getenv("TS4_WATCH");
    const char* frame_log = std::getenv("TS4_FRAME_LOG");
    const char* swap_log = std::getenv("TS4_SWAP_LOG");
    long exit_at = EnvLong("TS4_EXIT_AT_SWAP", 0);
    if (!shot_dir && !watch && !frame_log && !exit_at && !swap_log) return;
    long every = EnvLong("TS4_SHOT_EVERY", 30);
    std::string watch_out = std::getenv("TS4_WATCH_OUT")       ? std::getenv("TS4_WATCH_OUT")
                            : shot_dir                         ? std::string(shot_dir) + "/watch.csv"
                                                               : std::string("watch.csv");
    frame_thread_ = std::thread([=, this] {
      ts4::WatchList wl;
      FILE* wf = nullptr;
      if (watch && wl.Load(watch)) {
        wf = std::fopen(watch_out.c_str(), "w");
        if (wf) wl.WriteHeader(wf);
      }
      FILE* ff = frame_log ? std::fopen(frame_log, "w") : nullptr;
      if (ff) std::fprintf(ff, "t_ms,swaps\n");
      FILE* sf = swap_log ? std::fopen(swap_log, "w") : nullptr;
      if (sf) std::fprintf(sf, "swap,t_us\n");
      auto t0 = std::chrono::steady_clock::now();
      auto last_log = t0;
      uint64_t last = 0, last_shot = 0;
      while (!stop_.load()) {
        std::this_thread::sleep_for(std::chrono::microseconds(sf ? 200 : 1000));
        uint64_t n = rex::trace::GetImportCount("__imp__VdSwap");
        auto now = std::chrono::steady_clock::now();
        if (ff && now - last_log >= std::chrono::seconds(1)) {
          last_log = now;
          std::fprintf(ff, "%lld,%llu\n",
                       (long long)std::chrono::duration_cast<std::chrono::milliseconds>(now - t0).count(),
                       (unsigned long long)n);
          std::fflush(ff);
        }
        if (n == last) continue;
        last = n;
        if (sf) {
          std::fprintf(sf, "%llu,%lld\n", (unsigned long long)n, (long long)ts4::NowUs());
          if (n % 60 == 0) std::fflush(sf);
        }
        if (wf) {
          wl.WriteRow(wf, n, runtime()->memory());
          if (n % 30 == 0) std::fflush(wf);
        }
        if (shot_dir && every > 0 && n >= last_shot + uint64_t(every)) {
          last_shot = n;
          Capture(std::string(shot_dir), n);
          DumpGuestRange(std::string(shot_dir), n);
        }
        if (exit_at && n >= uint64_t(exit_at)) {
          if (sf) std::fclose(sf);
          if (wf) std::fclose(wf);
          if (ff) std::fclose(ff);
          DumpImports("exit_at_swap");
          REXLOG_INFO("[ts4] TS4_EXIT_AT_SWAP reached ({}); exiting", n);
          std::_Exit(0);
        }
      }
      if (wf) std::fclose(wf);
      if (ff) std::fclose(ff);
      if (sf) std::fclose(sf);
    });
  }

  // TS4_QUICK_MATCH (ts4_quickmatch.h): boot straight into a match. Chained after TS4_POLL_WATCH.
  void StartQuickMatch() {
    auto* kb = ts4::ActiveKeyboard();
    if (!kb) return;
    auto qm = std::make_shared<ts4::QuickMatch>();
    if (!qm->Init(runtime()->memory(), runtime()->function_dispatcher())) return;
    auto prev = kb->on_poll;
    kb->on_poll = [qm, prev](ts4kb::Pad& p) {
      qm->OnPoll(p);  // may add START, so the poll watch below logs what the game sees
      if (prev) prev(p);
    };
  }

  void StartPollWatch() {
    const char* watch = std::getenv("TS4_POLL_WATCH");
    auto* kb = ts4::ActiveKeyboard();
    if (!watch || !kb) return;
    auto wl = std::make_shared<ts4::WatchList>();
    if (!wl->Load(watch)) return;
    std::string out = std::getenv("TS4_POLL_WATCH_OUT") ? std::getenv("TS4_POLL_WATCH_OUT")
                      : std::getenv("TS4_SHOT_DIR") ? std::string(std::getenv("TS4_SHOT_DIR")) + "/pollwatch.csv"
                                                    : std::string("pollwatch.csv");
    FILE* f = std::fopen(out.c_str(), "w");
    if (!f) return;
    std::fprintf(f, "t_us,tid,buttons,lx,");
    wl->WriteHeader(f);
    auto* mem = runtime()->memory();
    kb->on_poll = [wl, f, mem](const ts4kb::Pad& p) {
      std::fprintf(f, "%lld,%ld,0x%04X,%d,", (long long)ts4::NowUs(), (long)syscall(SYS_gettid),
                   p.buttons, p.lx);
      wl->WriteRow(f, ts4::SwapCount(), mem);
      static int n = 0;
      if (++n % 30 == 0) std::fflush(f);
    };
  }

  // TS4_KEY_SCRIPT: keyboard presses injected through the UI thread at chosen swaps (or when a
  // wait/idle line clears), so a headless run exercises the same path a real key press takes:
  // UI thread -> keyboard driver key state -> XamInputGetState -> game.
  void StartKeyScript() {
    const char* path = std::getenv("TS4_KEY_SCRIPT");
    if (!path || key_thread_.joinable()) return;
    std::string p = path;
    long delay_us = EnvLong("TS4_KEY_SCRIPT_DELAY_US", 0);
    key_thread_ = std::thread([this, p, delay_us] {
      ts4::InputScript script;
      if (!script.Load(p)) {
        REXLOG_ERROR("[ts4] cannot read key script {}", p);
        return;
      }
      if (const char* lp = std::getenv("TS4_SCRIPT_LOG"))
        if (FILE* f = std::fopen(lp, "w")) std::fprintf(f, "swap,line,result\n"), script.SetLog(f);
      REXLOG_INFO("[ts4] key script {}: {} lines", p, script.size());
      ts4::PadState prev;
      uint64_t last = ~uint64_t(0);
      while (!stop_.load()) {
        std::this_thread::sleep_for(std::chrono::microseconds(200));
        uint64_t n = ts4::SwapCount();
        if (n == last) continue;
        last = n;
        if (delay_us > 0) std::this_thread::sleep_for(std::chrono::microseconds(delay_us));
        ts4::PadState st = script.Step(
            n, [](const std::string& name) { return rex::trace::GetImportCount(name.c_str()); },
            runtime()->memory());
        auto* kb = ts4::ActiveKeyboard();
        if (!kb) continue;
        for (unsigned vk = 1; vk < 256; vk++)
          if (st.Key(vk) != prev.Key(vk)) kb->InjectKey(uint8_t(vk), st.Key(vk));
        prev = st;
      }
    });
  }

  // An all-black capture is retried (TS4_SHOT_RETRY_MS, default 1500 ms) because the captured
  // guest output image is often black between refreshes when frames are skipped (REX_DRAW_EVERY).
  static bool AllBlack(const rex::ui::RawImage& img) {
    for (uint32_t y = 0; y < img.height; y += 8) {
      const uint8_t* row = img.data.data() + y * img.stride;
      for (uint32_t x = 0; x < img.width; x += 4)
        if (row[4 * x] | row[4 * x + 1] | row[4 * x + 2]) return false;
    }
    return true;
  }

  void Capture(const std::string& dir, uint64_t swap) {
    auto* gs = runtime()->graphics_system();
    auto* presenter = gs ? gs->presenter() : nullptr;
    if (!presenter) return;
    rex::ui::RawImage img;
    static const long retry_ms = EnvLong("TS4_SHOT_RETRY_MS", 1500);
    auto t0 = std::chrono::steady_clock::now();
    for (;;) {
      bool ok = presenter->CaptureGuestOutput(img) && img.width && img.height;
      if (ok && !AllBlack(img)) break;
      if (std::chrono::steady_clock::now() - t0 >= std::chrono::milliseconds(retry_ms)) {
        if (!ok) return;
        break;
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    char name[64];
    std::snprintf(name, sizeof(name), "/frame_%06llu.ppm", (unsigned long long)swap);
    FILE* f = std::fopen((dir + name).c_str(), "wb");
    if (!f) return;
    std::fprintf(f, "P6\n%u %u\n255\n", img.width, img.height);
    for (uint32_t y = 0; y < img.height; y++) {
      const uint8_t* row = img.data.data() + y * img.stride;
      for (uint32_t x = 0; x < img.width; x++) std::fwrite(row + 4 * x, 1, 3, f);
    }
    std::fclose(f);
  }

  // TS4_DUMP_PHYS=ADDR:SIZE writes that guest physical range to <dir>/phys_<swap>.bin next to each
  // capture (for example the front-buffer texture, untiled by tools/recomp/untile_xenos.py).
  // Only meaningful with --readback_resolve=full, otherwise GPU resolves never reach guest memory.
  void DumpGuestRange(const std::string& dir, uint64_t swap) {
    const char* v = std::getenv("TS4_DUMP_PHYS");
    if (!v) return;
    char* end;
    uint32_t addr = uint32_t(std::strtoul(v, &end, 0));
    uint32_t size = *end == ':' ? uint32_t(std::strtoul(end + 1, nullptr, 0)) : 0;
    if (!size) return;
    const uint8_t* p = runtime()->memory()->TranslatePhysical<const uint8_t*>(addr);
    char name[64];
    std::snprintf(name, sizeof(name), "/phys_%06llu.bin", (unsigned long long)swap);
    if (FILE* f = std::fopen((dir + name).c_str(), "wb")) {
      std::fwrite(p, 1, size, f);
      std::fclose(f);
    }
  }

  std::atomic<bool> stop_{false};
  std::thread dumper_;
  std::thread frame_thread_;
  std::thread key_thread_;
};
