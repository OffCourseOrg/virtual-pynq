/*
 * Virtual PYNQ Module general component 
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
 * Functions for working with components
 */

#include <sys/types.h>
#include <stdlib.h>

#include <SDL3/SDL_render.h>

#include <vpynq/vpynq.h>
#include <component/all.h>

int render_components(SDL_Renderer *renderer, VPYNQ_Components **components, int components_size, SDL_Rect *bounds)
{ 
  //Ensure there is atleast one component.
  if(components == NULL || components_size <= 0)
  {
    SDL_Log("ERR: render_components: components is empty");
    return false;
  }

  for (int i = 0; i < components_size; i++)
  {
    if(components[i] == NULL)
    {
      #ifdef VPYNQ_RDEBUG
      SDL_Log("INFO: render_components: component[%d] is null", i);
      #endif //VPYNQ_RDEBUG
      continue;
    }

    
  }
  

  return true;
}
