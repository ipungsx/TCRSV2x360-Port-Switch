#pragma once

namespace rsv2::cpu {

// Before the game's first thread runs: reads rsv2_msr_cerrojo_global.
void Configurar();

// Logs version, commit, firmware, and applet mode at startup.
void InformarSistema();

}  // namespace rsv2::cpu
