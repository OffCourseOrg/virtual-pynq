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

#include <stdlib.h>
#include <sys/types.h>

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_log.h>

#include <vpynq/vpynq.h>
#include <vpynq/callback.h>
#include <board/pynq-z2.h>
#include <component/sprite.h>
#include <component/switch.h>



//board cleanup function, return `0` when succesful.
int pynq_z2_destroy(void *object)
{
  #ifdef VPYNQ_DEBUG
  SDL_Log("INFO: pynq_z2_destroy: begin");
  #endif

  PYNQ_Z2 *self = (PYNQ_Z2*)object;
  if(self == NULL)
  {
    SDL_Log("ERR: pynq_z2_destroy: object is NULL");
    return false;
  }

  

  return true;
}
//board render function, return `0` when succesful.
int pynq_z2_render(SDL_Renderer *renderer, void *object, void *args)
{ 
  #ifdef VPYNQ_BOARD_PYNQ_Z2_RDEBUG
  SDL_Log("INFO: pynq_z2_render: begin");
  #endif

  PYNQ_Z2 *self = (PYNQ_Z2*)object;
  if(self == NULL)
  {
    SDL_Log("ERR: pynq_z2_render: object is NULL");
    return false;
  }

  return self->base->render(renderer, self->base, NULL);
}

//board init function, return `0` when succesful.
int pynq_z2_init(SDL_Renderer *renderer, void **result)
{
  PYNQ_Z2 *self = (PYNQ_Z2*)malloc(sizeof(PYNQ_Z2));
  if(self == NULL)
  {
    SDL_Log("ERR: pynq_z2_init: malloc failed");
    return false;
  }
  memset(self, 0, sizeof(PYNQ_Z2));

  //Callbacks
  self->callback_flags = VPYNQ_CB_DESTROY | VPYNQ_CB_RENDER;
  self->destroy = pynq_z2_destroy;
  self->render = pynq_z2_render;
  
  //Components
  //Board base sprite
  sprite_init(&self->base, renderer, "data/hw/board/pynq-z2/base.png", EMPTY_FRECT, SDL_ALPHA_OPAQUE)
  //Power switch
  // if(!switch_init(&self->base, Empty_FRect, SDL_ALPHA_OPAQUE) || self->base == NULL)
  // {
  //   SDL_Log("ERR: pynq_z2_init: base init failed");
  //   return false;
  // }

  //Resulting pynq-z2 object is passed by pointer;
  *result = self;

  return true;
}