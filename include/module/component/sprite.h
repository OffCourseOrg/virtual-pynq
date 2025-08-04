/*
 * Virtual PYNQ Module 'sprite' component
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
 * Sprite component for static 2D images.
 */

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

#include <vpynq/vpynq.h>
#include <vpynq/callback.h>
#include <component/component.h>

#ifndef VPYNQ_COMPONENT_SPRITE
#define VPYNQ_COMPONENT_SPRITE

#ifdef VPYNQ_DEBUG
  #define VPYNQ_COMPONENT_SPRITE_DEBUG
#endif
#ifdef VPYNQ_RDEBUG
  #define VPYNQ_COMPONENT_SPRITE_RDEBUG
#endif

//Sprite component for static 2D images.
typedef struct _VPYNQ_Sprite_ {
  VPYNQ_COMPONENT_TYPE;
  VPYNQ_COMPONENT_FNC_DESTROY;
  VPYNQ_COMPONENT_FNC_RENDER;
  SDL_Texture *texture;
  //Target rectangle to draw the sprite.
  SDL_FRect *destRect;
} VPYNQ_Sprite;

int sprite_init(VPYNQ_Sprite **result, SDL_Renderer *renderer, const char* sourceFile, SDL_FRect destRect, uint8_t alpha);
int sprite_destroy(void *object);
int sprite_render(SDL_Renderer *renderer, void *object, void* args);

#endif //#ifndef VPYNQ_COMPONENT_SPRITE