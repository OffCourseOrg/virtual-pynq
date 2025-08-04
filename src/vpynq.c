/*
 * Virtual PYNQ Simulator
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
 * Interactive simulation of the PYNQ-Z2 board using SDL3 and SystemC.
 */

#include <stdlib.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_log.h>
#include <SDL3_image/SDL_image.h>
#include <vpynq/vpynq.h>

int VPYNQ_texture_from_file(SDL_Texture **result, SDL_Renderer *renderer, const char* sourceFile)
{
    SDL_Texture *texture = NULL;
    if(!SDL_GetPathInfo(sourceFile, NULL))
    {
        SDL_Log("ERR: VPYNQ_texture_from_file: File does not exist: %s", SDL_GetError());
        return false;
    }
    texture = IMG_LoadTexture(renderer, sourceFile);
    if(texture == NULL)
    {
        SDL_Log("ERR: VPYNQ_texture_from_file: Issue loading file: %s", SDL_GetError());
        return false;
    }

    *result = texture;
    return true;
}

