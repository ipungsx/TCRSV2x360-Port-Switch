// rsv2 - graphics options menu (ZL + ZR + Minus).

#include "rsv2_menu.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <functional>
#include <mutex>
#include <string>
#include <vector>

#include <rex/cvar.h>
#include <rex/filesystem.h>
#include <rex/input/filtro_mando.h>
#include <rex/logging.h>
#include <rex/ui/superposicion.h>

#if defined(__SWITCH__)
#include <switch.h>
#endif

REXCVAR_DEFINE_BOOL(rsv2_fxaa, false, "RSV2", "FXAA in the output pass (options menu)");
REXCVAR_DEFINE_INT32(rsv2_brillo, 0, "RSV2", "Brightness in the output pass, -5 to +5 (options menu)").range(-5, 5);
REXCVAR_DEFINE_INT32(rsv2_gamma, 100, "RSV2", "Gamma in the output pass in hundredths, 80 to 120 (options menu)")
    .range(80, 120);

REXCVAR_DECLARE(int32_t, rsv2_gpu_portatil_mhz);
REXCVAR_DECLARE(int32_t, nfsmw_nativo_anisotropico);
REXCVAR_DECLARE(int32_t, nfsmw_dk_geometria_confianza);
REXCVAR_DECLARE(double, input_vibracion_fuerza);
REXCVAR_DECLARE(bool, switch_contador_fps);
REXCVAR_DECLARE(int32_t, switch_fsr1);
REXCVAR_DECLARE(int32_t, switch_escala_resolucion);
REXCVAR_DECLARE(int32_t, switch_escala_sombras);
REXCVAR_DECLARE(bool, rsv2_tiling_1x);
REXCVAR_DECLARE(bool, rsv2_sombra_pcf_rapido);
REXCVAR_DECLARE(bool, rsv2_motion_blur);
REXCVAR_DECLARE(bool, rsv2_bloom);
REXCVAR_DECLARE(bool, rsv2_film_grain);
REXCVAR_DECLARE(bool, rsv2_distorsion_post);
REXCVAR_DECLARE(bool, rsv2_refraccion);
REXCVAR_DECLARE(bool, rsv2_niebla);

namespace rsv2::menu {
namespace {

#if defined(__SWITCH__)
constexpr uint64_t kCombinacion = HidNpadButton_ZL | HidNpadButton_ZR | HidNpadButton_Minus;
constexpr uint64_t kArriba = HidNpadButton_Up | HidNpadButton_StickLUp;
constexpr uint64_t kAbajo = HidNpadButton_Down | HidNpadButton_StickLDown;
constexpr uint64_t kIzquierda = HidNpadButton_Left | HidNpadButton_StickLLeft;
constexpr uint64_t kDerecha = HidNpadButton_Right | HidNpadButton_StickLRight;
constexpr uint64_t kAceptar = HidNpadButton_A;
constexpr uint64_t kCerrar = HidNpadButton_B;
#else
constexpr uint64_t kCombinacion = 0, kArriba = 0, kAbajo = 0, kIzquierda = 0, kDerecha = 0, kAceptar = 0,
                   kCerrar = 0;
#endif

constexpr size_t kVentanaFilas = 11;

struct Fila {
  const char* nombre;
  const char* cvar;
  std::vector<std::string> textos;
  std::vector<std::string> valores;
  std::function<size_t()> actual;
  std::function<void(size_t)> aplicar;
  bool al_reiniciar;
  long pendiente = -1;
  size_t Indice() const { return pendiente >= 0 ? size_t(pendiente) : actual(); }
};

size_t Cercano(const std::vector<double>& opciones, double v) {
  size_t mejor = 0;
  for (size_t i = 1; i < opciones.size(); ++i)
    if (std::fabs(opciones[i] - v) < std::fabs(opciones[mejor] - v)) mejor = i;
  return mejor;
}

std::vector<Fila>& Filas() {
  static std::vector<Fila> filas = [] {
    std::vector<Fila> f;
    f.push_back({"GPU (HANDHELD)", "rsv2_gpu_portatil_mhz", {"307 MHZ", "384 MHZ", "460 MHZ"}, {"0", "384", "460"},
                 [] { return Cercano({0, 384, 460}, REXCVAR_GET(rsv2_gpu_portatil_mhz)); },
                 [](size_t i) {
                   static constexpr int32_t kMhz[] = {0, 384, 460};
                   REXCVAR_SET(rsv2_gpu_portatil_mhz, kMhz[i]);
                 }, true});
    f.push_back({"RESOLUTION", "switch_escala_resolucion",
                 {"432P", "468P", "504P", "540P", "600P", "720P"}, {"60", "65", "70", "75", "83", "100"},
                 [] { return Cercano({60, 65, 70, 75, 83, 100}, REXCVAR_GET(switch_escala_resolucion)); },
                 [](size_t i) {
                   static constexpr int32_t kRes[] = {60, 65, 70, 75, 83, 100};
                   REXCVAR_SET(switch_escala_resolucion, kRes[i]);
                 }, true});
    f.push_back({"UPSCALER", "switch_fsr1",
                 {"OFF", "NIS SOFT", "NIS MED", "NIS SHARP", "FSR1 SOFT", "FSR1 MED", "FSR1 SHARP"},
                 {"0", "4", "5", "6", "1", "2", "3"},
                 [] { return Cercano({0, 4, 5, 6, 1, 2, 3}, REXCVAR_GET(switch_fsr1)); },
                 [](size_t i) {
                   static constexpr int32_t kModo[] = {0, 4, 5, 6, 1, 2, 3};
                   REXCVAR_SET(switch_fsr1, kModo[i]);
                 }, false});
    f.push_back({"SHADOW QUALITY", "switch_escala_sombras", {"OFF", "LOW", "MEDIUM", "HIGH"}, {"0", "50", "75", "100"},
                 [] { return Cercano({0, 50, 75, 100}, REXCVAR_GET(switch_escala_sombras)); },
                 [](size_t i) {
                   static constexpr int32_t kSom[] = {0, 50, 75, 100};
                   REXCVAR_SET(switch_escala_sombras, kSom[i]);
                 }, true});
    f.push_back({"SHADOW FILTER", "rsv2_sombra_pcf_rapido", {"NORMAL", "FAST"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_sombra_pcf_rapido)); },
                 [](size_t i) { REXCVAR_SET(rsv2_sombra_pcf_rapido, i == 1); }, false});
    f.push_back({"MOTION BLUR", "rsv2_motion_blur", {"OFF", "ON"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_motion_blur)); },
                 [](size_t i) { REXCVAR_SET(rsv2_motion_blur, i == 1); }, false});
    f.push_back({"BLOOM / GLOW", "rsv2_bloom", {"OFF", "ON"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_bloom)); },
                 [](size_t i) { REXCVAR_SET(rsv2_bloom, i == 1); }, false});
    f.push_back({"FILM GRAIN", "rsv2_film_grain", {"OFF", "ON"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_film_grain)); },
                 [](size_t i) { REXCVAR_SET(rsv2_film_grain, i == 1); }, false});
    f.push_back({"POST DISTORTION", "rsv2_distorsion_post", {"OFF", "ON"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_distorsion_post)); },
                 [](size_t i) { REXCVAR_SET(rsv2_distorsion_post, i == 1); }, false});
    f.push_back({"REFRACTION / HEAT", "rsv2_refraccion", {"OFF", "ON"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_refraccion)); },
                 [](size_t i) { REXCVAR_SET(rsv2_refraccion, i == 1); }, false});
    f.push_back({"DISTANCE FOG", "rsv2_niebla", {"OFF", "ON"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_niebla)); },
                 [](size_t i) { REXCVAR_SET(rsv2_niebla, i == 1); }, false});
    f.push_back({"TEXTURE FILTERING", "nfsmw_nativo_anisotropico", {"TRILINEAR", "2x", "4x", "8x", "16x"},
                 {"0", "2", "4", "8", "16"},
                 [] { return Cercano({0, 2, 4, 8, 16}, REXCVAR_GET(nfsmw_nativo_anisotropico)); },
                 [](size_t i) { rex::cvar::SetFlagByName("nfsmw_nativo_anisotropico", std::array{"0", "2", "4", "8", "16"}[i]); },
                 true});
    f.push_back({"ANTI-ALIASING", "rsv2_fxaa", {"OFF", "FXAA"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_fxaa)); }, [](size_t i) { REXCVAR_SET(rsv2_fxaa, i == 1); }, false});
    f.push_back({"GEOMETRY CACHE", "nfsmw_dk_geometria_confianza", {"SAFE", "BALANCED", "FAST", "MAX"},
                 {"1", "2", "4", "8"},
                 [] { return Cercano({1, 2, 4, 8}, REXCVAR_GET(nfsmw_dk_geometria_confianza)); },
                 [](size_t i) {
                   static constexpr int32_t kConf[] = {1, 2, 4, 8};
                   REXCVAR_SET(nfsmw_dk_geometria_confianza, kConf[i]);
                 }, false});
    f.push_back({"SINGLE-TILE MODE", "rsv2_tiling_1x", {"OFF", "ON"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(rsv2_tiling_1x)); },
                 [](size_t i) { REXCVAR_SET(rsv2_tiling_1x, i == 1); }, true});
    {
      Fila b{"BRIGHTNESS", "rsv2_brillo", {}, {}, [] { return size_t(REXCVAR_GET(rsv2_brillo) + 5); },
             [](size_t i) { REXCVAR_SET(rsv2_brillo, int32_t(i) - 5); }, false};
      for (int v = -5; v <= 5; ++v) {
        b.textos.push_back(v > 0 ? "+" + std::to_string(v) : std::to_string(v));
        b.valores.push_back(std::to_string(v));
      }
      f.push_back(std::move(b));
    }
    {
      Fila g{"GAMMA", "rsv2_gamma", {}, {}, [] { return size_t((REXCVAR_GET(rsv2_gamma) - 80) / 5); },
             [](size_t i) { REXCVAR_SET(rsv2_gamma, int32_t(80 + i * 5)); }, false};
      for (int v = 80; v <= 120; v += 5) {
        char t[8];
        std::snprintf(t, sizeof(t), "%d.%02d", v / 100, v % 100);
        g.textos.push_back(t);
        g.valores.push_back(std::to_string(v));
      }
      f.push_back(std::move(g));
    }
    f.push_back({"VIBRATION", "input_vibracion_fuerza", {"OFF", "25%", "50%", "75%", "100%"},
                 {"0.0", "0.25", "0.5", "0.75", "1.0"},
                 [] { return Cercano({0, 0.25, 0.5, 0.75, 1.0}, REXCVAR_GET(input_vibracion_fuerza)); },
                 [](size_t i) {
                   static constexpr double kFuerza[] = {0.0, 0.25, 0.5, 0.75, 1.0};
                   REXCVAR_SET(input_vibracion_fuerza, kFuerza[i]);
                 },
                 false});
    f.push_back({"FPS COUNTER", "switch_contador_fps", {"OFF", "ON"}, {"false", "true"},
                 [] { return size_t(REXCVAR_GET(switch_contador_fps)); },
                 [](size_t i) { REXCVAR_SET(switch_contador_fps, i == 1); }, false});
    return f;
  }();
  return filas;
}

struct Estado {
  std::mutex candado;
  bool abierto = false;
  size_t fila = 0;
  size_t desplazamiento = 0;
  std::string aviso;
  std::array<uint64_t, 8> antes{};
};
Estado& ElEstado() {
  static Estado e;
  return e;
}

std::filesystem::path Fichero() { return rex::filesystem::GetExecutableFolder() / "rsv2_opciones.toml"; }

std::string Relleno(std::string s, size_t ancho) {
  if (s.size() < ancho) s.append(ancho - s.size(), ' ');
  return s;
}

void AjustarVentana(Estado& e, size_t total) {
  if (total <= kVentanaFilas) {
    e.desplazamiento = 0;
    return;
  }
  if (e.fila < e.desplazamiento) e.desplazamiento = e.fila;
  if (e.fila >= e.desplazamiento + kVentanaFilas) e.desplazamiento = e.fila + 1 - kVentanaFilas;
  e.desplazamiento = std::min(e.desplazamiento, total - kVentanaFilas);
}

void Pintar(Estado& e) {
  const auto& filas = Filas();
  AjustarVentana(e, filas.size());
  std::vector<std::string> lineas;
  char cabecera[64];
  std::snprintf(cabecera, sizeof(cabecera), "\x02RAINBOW SIX: VEGAS 2 - SETTINGS [%02zu/%02zu]",
                e.fila + 1, filas.size());
  lineas.push_back(cabecera);
  lineas.push_back(e.desplazamiento > 0 ? "\x03  ^ MORE OPTIONS ABOVE" : "");
  const size_t fin = std::min(filas.size(), e.desplazamiento + kVentanaFilas);
  for (size_t i = e.desplazamiento; i < fin; ++i) {
    const Fila& f = filas[i];
    const size_t v = std::min(f.Indice(), f.textos.size() - 1);
    std::string linea = std::string(i == e.fila ? "\x01" : "") + " " + Relleno(f.nombre, 20) + "< " + f.textos[v] + " >";
    if (f.al_reiniciar) linea += " !";
    lineas.push_back(linea);
  }
  lineas.push_back(fin < filas.size() ? "\x03  v MORE OPTIONS BELOW" : "");
  lineas.push_back("\x03 ! APPLIES AT THE NEXT START. DOCKED GPU: 768 MHZ");
  lineas.push_back("\x03 UP/DOWN: ROW  LEFT/RIGHT: CHANGE  A: SAVE  B: CLOSE");
  if (!e.aviso.empty()) lineas.push_back("\x02 " + e.aviso);
  rex::ui::FijarSuperposicion(std::move(lineas));
}

bool Guardar() {
  FILE* f = std::fopen(Fichero().string().c_str(), "w");
  if (!f) return false;
  bool ok = std::fprintf(f, "# rsv2-nx: options menu choices (ZL + ZR + Minus).\n") > 0;
  for (const Fila& fila : Filas()) {
    const size_t v = std::min(fila.Indice(), fila.valores.size() - 1);
    ok = std::fprintf(f, "%s = %s\n", fila.cvar, fila.valores[v].c_str()) > 0 && ok;
  }
  return std::fclose(f) == 0 && ok;
}

bool Filtro(size_t ranura, uint64_t botones) {
  Estado& e = ElEstado();
  std::lock_guard<std::mutex> cerrojo(e.candado);
  const size_t s = ranura < e.antes.size() ? ranura : e.antes.size() - 1;
  const uint64_t nuevos = botones & ~e.antes[s];
  e.antes[s] = botones;
  if (!e.abierto) {
    if ((botones & kCombinacion) != kCombinacion || !(nuevos & kCombinacion)) return false;
    e.abierto = true;
    e.aviso.clear();
    REXLOG_INFO("rsv2: menu de opciones abierto");
    Pintar(e);
    return true;
  }
  auto& filas = Filas();
  if (nuevos & kCerrar) {
    e.abierto = false;
    rex::ui::FijarSuperposicion({});
    REXLOG_INFO("rsv2: menu de opciones cerrado");
    return true;
  }
  if (nuevos & (kArriba | kAbajo)) {
    const size_t n = filas.size();
    e.fila = (nuevos & kAbajo) ? (e.fila + 1) % n : (e.fila + n - 1) % n;
    e.aviso.clear();
    Pintar(e);
  } else if (nuevos & (kIzquierda | kDerecha)) {
    Fila& f = filas[e.fila];
    const size_t n = f.textos.size(), v = std::min(f.Indice(), n - 1);
    const size_t nuevo = (nuevos & kDerecha) ? std::min(v + 1, n - 1) : (v > 0 ? v - 1 : 0);
    if (nuevo != v) {
      if (f.al_reiniciar) {
        f.pendiente = long(nuevo);
      } else {
        f.aplicar(nuevo);
      }
      REXLOG_INFO("rsv2: opcion {} = {}", f.nombre, f.textos[nuevo]);
    }
    e.aviso = f.al_reiniciar ? "SAVE (A) AND RESTART THE GAME FOR THIS ONE" : "";
    Pintar(e);
  } else if (nuevos & kAceptar) {
    const bool ok = Guardar();
    e.aviso = ok ? "SAVED" : "COULD NOT SAVE (SD CARD?)";
    REXLOG_INFO("rsv2: opciones guardadas en {} ({})", Fichero().string(), ok ? "ok" : "FALLO");
    Pintar(e);
  }
  return true;
}

class Ganchos : public rex::x360::RenderHooks {
 public:
  bool Fxaa() override { return REXCVAR_GET(rsv2_fxaa); }
  rex::x360::PostProcess Posproceso() override {
    rex::x360::PostProcess p;
    const int32_t brillo = REXCVAR_GET(rsv2_brillo), gamma = REXCVAR_GET(rsv2_gamma);
    p.activo = brillo != 0 || gamma != 100;
    p.brillo = float(brillo) * 0.02f;
    p.gamma = float(gamma) / 100.0f;
    return p;
  }
  uint64_t VersionPosproceso() override {
    return uint64_t(REXCVAR_GET(rsv2_brillo) + 100) * 1000 + uint64_t(REXCVAR_GET(rsv2_gamma));
  }
};

}  // namespace

void CargarOpciones() {
  std::error_code ec;
  if (!std::filesystem::exists(Fichero(), ec)) return;
  rex::cvar::LoadConfig(Fichero());
  REXLOG_INFO("rsv2: opciones de {} (GPU {} MHz, res {}%, upscaler {}, sombras {}%, pcf_fast {}, mb {}, bloom {}, "
              "grain {}, distort {}, refract {}, fog {}, aniso {}, fxaa {}, geom_conf {}, tile1x {})",
              Fichero().string(), REXCVAR_GET(rsv2_gpu_portatil_mhz), REXCVAR_GET(switch_escala_resolucion),
              REXCVAR_GET(switch_fsr1), REXCVAR_GET(switch_escala_sombras), REXCVAR_GET(rsv2_sombra_pcf_rapido),
              REXCVAR_GET(rsv2_motion_blur), REXCVAR_GET(rsv2_bloom), REXCVAR_GET(rsv2_film_grain),
              REXCVAR_GET(rsv2_distorsion_post), REXCVAR_GET(rsv2_refraccion), REXCVAR_GET(rsv2_niebla),
              REXCVAR_GET(nfsmw_nativo_anisotropico), REXCVAR_GET(rsv2_fxaa),
              REXCVAR_GET(nfsmw_dk_geometria_confianza), REXCVAR_GET(rsv2_tiling_1x));
}

void Instalar() {
  rex::input::FijarFiltroMando(&Filtro);
  REXLOG_INFO("rsv2: menu de opciones con ZL + ZR + Menos");
}

rex::x360::RenderHooks& Hooks() {
  static Ganchos ganchos;
  return ganchos;
}

}  // namespace rsv2::menu
