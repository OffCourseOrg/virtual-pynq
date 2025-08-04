/*
 * Virtual PYNQ Module 'Callbacks' macro's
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
 * Callback macro's
 *
 */

#include <sys/types.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#ifndef VPYNQ_CALLBACK
#define VPYNQ_CALLBACK

#define VPYNQ_CALLBACK_FLAGS uint64_t callback_flags

//#define VPYNQ_CB_DESTROY  0x1
//#define VPYNQ_CB_RENDER   0x2

#endif //#ifndef VPYNQ_COMPONENT_CALLBACKS