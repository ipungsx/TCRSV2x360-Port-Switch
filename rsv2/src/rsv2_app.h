// rsv2 - Tom Clancy's Rainbow Six: Vegas 2 (Xbox 360) on the Nintendo Switch.
//
// Where the game lives, next to the NRO (sdmc:/switch/rsv2-nx/ on the console):
//   game/     the extracted disc: default.xex, Engine/, KellerGame/, Linear/, Media/
//             (rsv2/tools/stage_sd.py extracts it from your ISO)

#pragma once

#include "rsv2_achievements.h"
#include "rsv2_menu.h"
#include <rex/cvar.h>
#include <rex/filesystem.h>
#include <rex/logging.h>
#include <rex/memory/utils.h>
#include <rex/rex_app.h>
#include <rex/runtime.h>
#include <rex/system.h>
#include <rex/ui/overlay/achievement_notification.h>

#include <cstdlib>
#include <filesystem>
#include <memory>
#include <string>
#include <system_error>

#include "rsv2_cpu.h"
#if RSV2_DEKO3D
#include "rsv2_gpu.h"
#endif

#if defined(__SWITCH__)
#include <rex/ui/switch_apm.h>
#endif

REXCVAR_DEFINE_INT32(rsv2_gpu_portatil_mhz, 0, "RSV2",
                     "GPU in handheld mode: 384 or 460 MHz through Horizon's performance profiles, 0 = leave it "
                     "(307.2 MHz stock)")
    .range(0, 460);

REXCVAR_DEFINE_BOOL(rsv2_tiling_1x, true, "RSV2",
                    "Use the game's built-in 1280x720 No MSAA single-tile mode to halve main-scene draws");

REXCVAR_DEFINE_STRING(rsv2_game_dir, "", "RSV2", "Extracted disc folder. Empty: game/ next to the executable.");

extern "C" void sub_82668210(PPCContext& ctx, uint8_t* base);
extern "C" void sub_82E86BD0(PPCContext& ctx, uint8_t* base);
extern "C" void sub_834472F0(PPCContext& ctx, uint8_t* base);

class Rsv2App : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(rex::ui::WindowedAppContext& ctx) {
    return std::unique_ptr<Rsv2App>(new Rsv2App(ctx, "rsv2", PPCImageConfig));
  }

 protected:
#if RSV2_DEKO3D
  void OnPreSetup(rex::RuntimeConfig& config) override {
    if (!config.graphics) config.graphics = rsv2::gpu::CreateGraphicsSystem();
  }
#endif

  void OnConfigurePaths(rex::PathConfig& paths) override {
    if (!paths.game_data_root.empty()) return;
    std::error_code ec;
    if (const std::string flag = REXCVAR_GET(rsv2_game_dir); !flag.empty()) {
      paths.game_data_root = flag;
      return;
    }
    const auto folder = rex::filesystem::GetExecutableFolder();
    if (folder.empty()) return;
    for (const auto& candidate : {folder / "game", folder / "disc1", folder}) {
      if (std::filesystem::is_regular_file(candidate / "default.xex", ec)) {
        paths.game_data_root = candidate;
        return;
      }
    }
  }

  void OnPostInitLogging() override {
    rsv2::cpu::InformarSistema();
    rsv2::menu::CargarOpciones();
    DefaultFlag("input_vibracion", "true");
    DefaultFlag("input_vibracion_fuerza", "0.5");
    DefaultFlag("nfsmw_io_rangos_mb", "16");
    DefaultFlag("nfsmw_io_rangos_min_kb", "32");
    DefaultFlag("nfsmw_dk_geometria_confianza", "4");
    DefaultFlag("nfsmw_dk_envio_parcial", "128");
#if !RSV2_DEKO3D
    DefaultFlag("gpu_plugin", "xenos");
#endif
  }

  void OnLoadXexImage(std::string& xex_image) override {
    std::error_code ec;
    const auto root = game_data_root();
    for (const char* f : {"Engine/Shaders", "KellerGame/CookedXenon", "KellerGame/Config/XenonKellerEngine.ini"}) {
      if (!std::filesystem::exists(root / f, ec)) {
        Fail(std::string("rsv2: ") + f + " is missing from " + root.string() +
             " (extract the whole disc with rsv2/tools/stage_sd.py)");
      }
    }
    REXLOG_INFO("rsv2: disc at {}; loading {}", root.string(), xex_image);
  }

  void OnPreLaunchModule() override {
    if (auto* mem = runtime() ? runtime()->memory() : nullptr) {
      mem->SetFunction(0x82668210, sub_82668210);
      mem->SetFunction(0x82E86BD0, sub_82E86BD0);
      mem->SetFunction(0x834472F0, sub_834472F0);
      if (REXCVAR_GET(rsv2_tiling_1x)) {
        // Point the active tiling descriptor to Ubisoft's Entry 0 (1280x720 No MSAA, 1 tile);
        // deko3d renders 1x already, so Entry 1's 2-tile split only duplicated scene draws.
        constexpr uint32_t kTilingPtrAddr = 0x83823A9Cu;
        constexpr uint32_t kEntry2xMsaa = 0x83823CACu;
        constexpr uint32_t kEntryNoMsaa = 0x83823AA0u;
        uint8_t* slot = mem->TranslateVirtual(kTilingPtrAddr);
        const uint32_t cur = rex::memory::load_and_swap<uint32_t>(slot);
        if (cur == kEntry2xMsaa) {
          rex::memory::store_and_swap<uint32_t>(slot, kEntryNoMsaa);
          REXLOG_INFO("rsv2: tiling mode switched to single-tile 1x ({:08X} -> {:08X})", cur, kEntryNoMsaa);
        } else {
          REXLOG_WARN("rsv2: unexpected tiling pointer {:08X} at {:08X}, leaving unchanged", cur, kTilingPtrAddr);
        }
      }
    }
    rsv2::cpu::Configurar();
    rsv2::menu::Instalar();
#if defined(__SWITCH__)
    if (const int32_t mhz = REXCVAR_GET(rsv2_gpu_portatil_mhz); mhz > 0) {
      RexSwitchApmPedirGpuMhz(mhz);
      RexSwitchApmAplicar();
    }
#endif
  }

  void OnPostLaunchModule(rex::system::XThread* thread) override {
    (void)thread;
    rsv2::achievements::WriteNames();
  }

  std::unique_ptr<rex::ui::AchievementNotificationDialog> CreateAchievementNotificationDialog() override {
    return nullptr;
  }

 private:
  static void DefaultFlag(const char* name, const char* value) {
    if (!rex::cvar::GetFlagInfo(name) || rex::cvar::GetFlagSource(name) != rex::cvar::Source::kDefault) return;
    rex::cvar::SetFlagByName(name, value);
  }

  [[noreturn]] static void Fail(const std::string& msg) {
    REXLOG_ERROR("{}", msg);
    rex::ShowSimpleMessageBox(rex::SimpleMessageBoxType::Error, msg);
    rex::FlushLogging();
    std::_Exit(1);
  }
};
