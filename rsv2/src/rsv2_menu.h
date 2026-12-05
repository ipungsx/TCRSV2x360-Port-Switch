#pragma once

// Graphics options menu: ZL + ZR + Minus opens it over the game (rsv2_menu.cpp).

#include <rex/x360/render_hooks.h>

namespace rsv2::menu {

void CargarOpciones();
void Instalar();
rex::x360::RenderHooks& Hooks();

}  // namespace rsv2::menu
