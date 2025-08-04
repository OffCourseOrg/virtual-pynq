/*
 * Virtual PYNQ 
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
 * Main header file
 *
 */

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>

#ifndef VPYNQ
#define VPYNQ

#define VPYNQ_DEBUG 1
//#define VPYNQ_RDEBUG 1
#define VPYNQ_OPTIONS_DEFAULT_BG {0, 43, 54, 255}
#define VPYNQ_OPTIONS_DEFAULT {60, VPYNQ_OPTIONS_DEFAULT_BG}

#define EMPTY_FRECT (SDL_FRect){-1.0f,-1.0f,-1.0f,-1.0f}

//Functions
int VPYNQ_texture_from_file(SDL_Texture **result, SDL_Renderer *renderer, const char* sourceFile);

typedef struct _VPYNQ_Options_ {
  int framerate_max;
  SDL_Color bg_color;
} VPYNQ_Options;

#endif //#ifndef VPYNQ