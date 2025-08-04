/*
 * Virtual PYNQ Module 'switch' component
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
 * Switch component for buttons and switches.
 */

#include <sys/types.h>

#include <SDL3/SDL_rect.h>
#include<SDL3/SDL_render.h>

#include <vpynq/vpynq.h>
#include <vpynq/callback.h>
#include <component/component.h>
#include <component/sprite.h>

#ifndef VPYNQ_COMPONENT_SWITCH
#define VPYNQ_COMPONENT_SWITCH

#ifdef VPYNQ_DEBUG
  #define VPYNQ_COMPONENT_SWITCH_DEBUG
#endif
#ifdef VPYNQ_RDEBUG
  #define VPYNQ_COMPONENT_SWITCH_RDEBUG
#endif

typedef struct _VPYNQ_SwitchState_ {
  //Index of this state in parent switch `states` array.
  int state_index;
  //Texture to draw when state is active
  //can be `NULL` for states other than state `0`.
  SDL_Texture *texture;
  //Target rectangle to draw the texture.
  //Can be `NULL` for states other than state `0`.
  SDL_FRect *destRect;
} VPYNQ_SwitchState;

//Switch component for buttons and switches. Atleast one state is required.
typedef struct _VPYNQ_Switch_ {
  VPYNQ_CALLBACK_FLAGS;
  VPYNQ_COMPONENT_FNC_DESTROY;
  VPYNQ_COMPONENT_FNC_RENDER;
  //Bounding rectangle of the switch, relative to parent component
  SDL_FRect bounds;
  //Active state of the switch
  int state;
  //Amount of switch states
  int states_size;
  //Sprites for switch states
  VPYNQ_SwitchState **states;
} VPYNQ_Switch;


int switch_init(VPYNQ_Switch **result, SDL_FRect bounds, int states_size);
int switch_destroy(void *object);
int switch_render(SDL_Renderer *renderer, void *object, void *args);

#endif //#ifndef VPYNQ_COMPONENT_SWITCH