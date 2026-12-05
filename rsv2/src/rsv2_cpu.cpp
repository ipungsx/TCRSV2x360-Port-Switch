// rsv2 - the recompiled code's "interrupts off" regions and startup system info.

#include "rsv2_pch.h"

#include <rex/cvar.h>
#include <rex/logging.h>

#include "rsv2_cpu.h"

#if defined(__SWITCH__)
#include <switch.h>
#endif

REXCVAR_DECLARE(bool, switch_atajos_depuracion);

REXCVAR_DEFINE_BOOL(rsv2_msr_cerrojo_global, false, "RSV2",
                    "mtmsrd regions of the recompiled code as one process-wide mutex, as the codegen makes them. "
                    "false = per-thread state (the atomics are already compare-and-swap)");

namespace rsv2::cpu {

void Configurar() {
#if !RSV2_DEPURACION
  if (REXCVAR_GET(switch_atajos_depuracion)) {
    REXCVAR_SET(switch_atajos_depuracion, false);
    REXLOG_INFO("[cpu] switch_atajos_depuracion ignored: release build (FPS counter only)");
  }
#endif
  ppc_msr_cerrojo_global_() = REXCVAR_GET(rsv2_msr_cerrojo_global);
  REXLOG_INFO("[cpu] mtmsrd regions: {}", ppc_msr_cerrojo_global_() ? "global mutex (codegen)" : "per thread");
}

void InformarSistema() {
#if defined(__SWITCH__)
  const u32 hos = hosversionGet();
  const bool aplicacion = appletGetAppletType() == AppletType_Application;
  REXLOG_INFO("rsv2-nx {} (commit {}), firmware {}.{}.{}{}, {}, {}", RSV2_VERSION, RSV2_COMMIT, HOSVER_MAJOR(hos),
              HOSVER_MINOR(hos), HOSVER_MICRO(hos), hosversionIsAtmosphere() ? " (Atmosphere)" : "",
              aplicacion ? "title takeover" : "APPLET MODE",
              appletGetOperationMode() == AppletOperationMode_Handheld ? "handheld" : "docked");
  if (!aplicacion) {
    REXLOG_WARN("rsv2-nx: started as an applet (from the album?): not enough memory. Start any game while "
                "holding R and open the Homebrew Menu from there");
  }
#else
  REXLOG_INFO("rsv2-nx {} (commit {})", RSV2_VERSION, RSV2_COMMIT);
#endif
}

}  // namespace rsv2::cpu

extern "C" void rsv2_regcheck_fail(const char*, const char*, int, const char*, const uint64_t*, const PPCContext*) {}
