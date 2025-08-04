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

#include <sys/types.h>
#include <stdlib.h>

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3_image/SDL_image.h>

#include <vpynq/vpynq.h>
#include <vpynq/callback.h>
#include <component/sprite.h>

//sprite component cleanup function, return `0` when succesful.
int sprite_destroy(void *object)
{
  #ifdef VPYNQ_COMPONENT_SPRITE_DEBUG
  SDL_Log("INFO: sprite_destroy; begin");
  #endif //VPYNQ_DBUG
  VPYNQ_Sprite *self = (VPYNQ_Sprite*)object;
  if(self == NULL)
  {
    SDL_Log("ERR: sprite_destroy: object is NULL");
    return false;
  }
  if(self->texture != NULL)
  {
    SDL_DestroyTexture(self->texture);
  }
  if(self->destRect != NULL)
  {
    free(self->destRect);
    self->destRect = NULL;
  }
  free(self);
  self = NULL;
  
  return true;
}

//sprite component render function, return `0` when succesful.
int sprite_render(SDL_Renderer *renderer, void *object, void* args)
{
  #ifdef VPYNQ_COMPONENT_SPRITE_RDEBUG
  SDL_Log("INFO: sprite_render; begin");
  #endif //VPYNQ_DBUG

  VPYNQ_Sprite *self = (VPYNQ_Sprite*)object;
  if(self == NULL)
  {
    SDL_Log("ERR: sprite_render: object is NULL");
    return false;
  }

  if(!SDL_RenderTexture(renderer, self->texture, NULL, self->destRect))
  {
    SDL_Log("ERR: sprite_render: SDL_RenderTexture failed: %s", SDL_GetError());
    return false;
  }
  return true;
}

//sprite component init function, return `0` when succesful.
int sprite_init(VPYNQ_Sprite **result, SDL_Renderer *renderer, const char* sourceFile, SDL_FRect destRect, uint8_t alpha)
{
  VPYNQ_Sprite *self = (VPYNQ_Sprite*)malloc(sizeof(VPYNQ_Sprite));
  if(self == NULL)
  {
    SDL_Log("ERR: sprite_init: self malloc failed");
    return false;
  }
  memset(self, 0, sizeof(VPYNQ_Sprite));

  //Callbacks
  self->callback_flags = VPYNQ_CB_DESTROY | VPYNQ_CB_RENDER;
  self->destroy = sprite_destroy;
  self->render = sprite_render;

  //Create sprite texture
  if(!VPYNQ_texture_from_file(&self->texture, renderer, sourceFile))
  {
    SDL_Log("ERR: sprite_init: VPYNQ_texture_from_file failed");
    sprite_destroy(self);
    return false;
  }
  //SDL_SetTextureAlphaMod(self->texture, alpha);
  
  //Empty destRect means sprite is rendered at max size.
  if(!SDL_RectEmptyFloat(&destRect))
  {
    #ifdef VPYNQ_COMPONENT_SPRITE_DEBUG
    SDL_Log("INFO sprite_init: destRect: x: %f -- y: %f -- w: %f -- h: %f", destRect.x, destRect.y, destRect.w, destRect.h);
    #endif
    self->destRect = (SDL_FRect*)malloc(sizeof(SDL_FRect));
    if(self->destRect == NULL)
    {
      SDL_Log("ERR: sprite_init: destRect malloc failed");
      sprite_destroy(self);
      return false;
    }
    //Copy destRect to self
    memcpy(self->destRect, &destRect, sizeof(SDL_FRect));
  } 
  else 
  {
    #ifdef VPYNQ_COMPONENT_SPRITE_DEBUG
    SDL_Log("INFO sprite_init: destRect is empty ");
    #endif
    self->destRect = NULL;
  }

  //Resulting sprite object is passed by pointer;
  *result = self;

  return true;
}
