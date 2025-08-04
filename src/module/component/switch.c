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
#include <stdlib.h>

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_log.h>

#include <vpynq/vpynq.h>
#include <vpynq/callback.h>
#include <component/switch.h>

//switch component cleanup function, return `0` when succesful.
int switch_destroy(void *object)
{
  #ifdef VPYNQ_COMPONENT_SWITCH_DEBUG
  SDL_Log("INFO: switch_destroy; begin");
  #endif //VPYNQ_COMPONENT_SWITCH_DEBUG

  VPYNQ_Switch *self = (VPYNQ_Switch*)object;
  if(self == NULL)
  {
    SDL_Log("ERR: switch_destroy: object is NULL");
    return false;
  }

  //Destroy every State subcomponent
  for (int i = 0; i < self->states_size; i++)
  {
    VPYNQ_SwitchState *state_obj = self->states[i];
    if(state_obj != NULL)
    {
      if(state_obj->texture != NULL)
      {
        SDL_DestroyTexture(state_obj->texture);
      }
      if(state_obj->destRect != NULL)
      {
        free(state_obj->destRect);
      }
      free(self->states[i]);
      self->states[i] = NULL;
    }
  }
  free(self->states);
  self->states = NULL;
  
  return true;
}

//switch component render function, return `0` when succesful.
int switch_render(SDL_Renderer *renderer, void *object, void *args)
{
  #ifdef VPYNQ_COMPONENT_SWITCH_RDEBUG
  SDL_Log("INFO: switch_render; begin");
  #endif 
  VPYNQ_Switch *self = (VPYNQ_Switch*)object;
  if(self == NULL)
  {
    SDL_Log("ERR: switch_render: object is NULL");
    return false;
  }

  return false;
}

/* 
* Set SwitchState of an existing Switch object
*
* For states other than state  `0`:
* `sourceFile` can be NULL
* `destRect` can be empty.
*/
int switch_set_state(SDL_Renderer *renderer, VPYNQ_Switch *parent, int state_index, const char* sourceFile, SDL_FRect destRect)
{
  //Parent switch must exist.
  if(parent == NULL)
  {
    SDL_Log("ERR: switch_set_state: parent is NULL");
    return false;
  }
  //Parent Switch must have state_index as a valid index.
  if(state_index > (parent->states_size - 1))
  {
    SDL_Log("ERR: switch_set_state: state_index out of range: %d > %d", state_index, parent->states_size - 1);
    return false;
  }
  //State 0 must not have null sourceFile or empty destRect.
  if(state_index == 0 && (sourceFile == NULL || SDL_RectEmptyFloat(&destRect)))
  {
    SDL_Log("ERR: switch_set_state: invalid state 0");
    return false;
  }


  VPYNQ_SwitchState *switchState = (VPYNQ_SwitchState*)malloc(sizeof(VPYNQ_SwitchState));
  if(switchState == NULL)
  {
    SDL_Log("ERR: switch_set_state: malloc failed");
    return false;
  }
  if(sourceFile != NULL)
  {
    if(!VPYNQ_texture_from_file(&switchState->texture, renderer, sourceFile))
    {
      return false;
    }
  }

  switchState->state_index = state_index;

  return true;
}

//switch component init function, return `0` when succesful.
int switch_init(VPYNQ_Switch **result, SDL_FRect bounds, int states_size)
{
  //Switch cannot have empty bounds
  if(SDL_RectEmptyFloat(&bounds))
  {
    SDL_Log("ERR: switch_init: bounds is empty rect");
    return false;
  } 

  VPYNQ_Switch *self = (VPYNQ_Switch*)malloc(sizeof(VPYNQ_Switch));
  if(self == NULL)
  {
    SDL_Log("ERR: switch_init: malloc failed");
    return false;
  }
  memset(self, 0, sizeof(VPYNQ_Switch));  

  //Callbacks
  self->callback_flags = VPYNQ_CB_DESTROY | VPYNQ_CB_RENDER;
  self->destroy = switch_destroy;
  self->render = switch_render;

  //Bounds
  memcpy(&self->bounds, &bounds, sizeof(SDL_FRect));

  //Switch holds its states in an array, allocate it based on the amount of desired states.
  self->states_size = states_size;
  if(states_size > 0)
  {
    self->states = (VPYNQ_SwitchState**)malloc(sizeof(VPYNQ_Switch*) * states_size);
    if(self == NULL)
    {
      SDL_Log("ERR: switch_init: states malloc failed");
      return false;
    }
    memset(self->states, 0, (sizeof(VPYNQ_Switch*) * states_size));
  }
  else
  {
    self->states = NULL;
  }
  //Default state is zero
  self->state = 0;

  //Resulting switch object is passed by pointer;
  *result = self;

  return true;
}
