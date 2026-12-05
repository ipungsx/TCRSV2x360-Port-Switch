#pragma once

#include <cstdint>
#include <filesystem>
#include <memory>
#include <span>

#include <rex/x360/shader_entry.h>

namespace rex::memory {
class Memory;
}

namespace rsv2::shaders {

struct Estadisticas {
  uint64_t cargas = 0;
  uint64_t por_direccion = 0;
  uint64_t direccion_rechazada = 0;
  uint64_t por_aprendizaje = 0;
  uint64_t por_microcodigo = 0;
  uint64_t por_parecido = 0;
  uint64_t desconocidas = 0;
  uint64_t objetos = 0;
  uint64_t objetos_sin_entrada = 0;
  uint64_t objetos_sin_direccion = 0;
};

class Biblioteca {
 public:
  Biblioteca();
  ~Biblioteca();

  bool Cargar(const std::filesystem::path& archivo);
  bool cargada() const;

  const rex::x360::EntradaShader* PorContenedor(std::span<const uint8_t> contenedor) const;
  void RegistrarObjeto(rex::memory::Memory* memoria, uint32_t objeto, const rex::x360::EntradaShader* entrada);
  const rex::x360::EntradaShader* Identificar(bool vertices, uint32_t fisica, std::span<const uint32_t> microcodigo);

  Estadisticas estadisticas() const;

 private:
  struct Datos;
  std::unique_ptr<Datos> datos_;
};

Biblioteca& Global();

}  // namespace rsv2::shaders
