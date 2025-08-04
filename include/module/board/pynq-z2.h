/*
 * PYNQ-Z2 Board
 *
 * Copyright (c) 2025 Sybe Feitsma
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms and conditions of the GNU General Public License,
 * version 3 or later, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <sys/types.h>
#include <SDL3/SDL_rect.h>

#include <vpynq/callback.h>
#include <board/board.h>
#include <component/all.h>

#ifndef VPYNQ_BOARD_PYNQ_Z2
#define VPYNQ_BOARD_PYNQ_Z2

#ifdef VPYNQ_DEBUG
  #define VPYNQ_BOARD_PYNQ_Z2_DEBUG
#endif
#ifdef VPYNQ_RDEBUG
  #define VPYNQ_BOARD_PYNQ_Z2_RDEBUG
#endif

//Switch component for buttons and switches.
typedef struct _Board_PYNQ_Z2_ {
  VPYNQ_BOARD_TYPE;
  VPYNQ_COMPONENT_FNC_DESTROY;
  VPYNQ_COMPONENT_FNC_RENDER;
  SDL_Rect *bounds;
  VPYNQ_Components **components;
} Board_PYNQ_Z2;

int pynq_z2_init(SDL_Renderer *renderer, void **result);
int pynq_z2_destroy(void *object);
int pynq_z2_render(SDL_Renderer *renderer, void *object, void *args);

#endif //#ifndef VPYNQ_BOARD_PYNQ_Z2