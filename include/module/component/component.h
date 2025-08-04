/*
 * Virtual PYNQ Module Component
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
 * 
 * Empty Component
 */

#include <vpynq/callback.h>
#include <component/types.h>

#ifndef VPYNQ_COMPONENT
#define VPYNQ_COMPONENT

#define VPYNQ_COMPONENT_FNC_DESTROY int (*destroy)(void *object)
#define VPYNQ_COMPONENT_FNC_RENDER  int (*render)(SDL_Renderer *renderer, void *object, void *args)

typedef struct _VPYNQ_Component_ {
  VPYNQ_COMPONENT_TYPE;
  VPYNQ_COMPONENT_FNC_DESTROY;
  VPYNQ_COMPONENT_FNC_RENDER;
} VPYNQ_Component;

#endif //#ifndef VPYNQ_COMPONENT