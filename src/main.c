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
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>
#include <SDL3_image/SDL_image.h>

#include <vpynq/vpynq.h>
#include <board/pynq-z2.h>

//Options
static VPYNQ_Options vpynq_options = VPYNQ_OPTIONS_DEFAULT;

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static PYNQ_Z2 *board = NULL;

int cleanup()
{
    board->destroy(board);

    return true;
}
void capFPS(uint64_t frameBeginMilis)
{
    uint64_t frameCurrentMilis = SDL_GetTicks();
    uint64_t milis_delta = frameCurrentMilis - frameBeginMilis;
    uint32_t framerate_milis = ((uint32_t)1000) / ((uint32_t)vpynq_options.framerate_max);

    if(milis_delta >= framerate_milis)
    {
        return;
    }
    uint32_t delay_milis = framerate_milis - milis_delta;
    //SDL_Log("Frame duration: %lu -- Framerate_ms: %u -- frame delay: %u", milis_delta, framerate_milis, delay_milis);

    if(delay_milis > 0)
    {
        SDL_Delay(delay_milis);
    }
    return;
}
int render()
{
    #ifdef VPYNQ_RDEBUG
    SDL_Log("Render begin");
    #endif
    SDL_RenderClear(renderer);

    //Draw BG
    SDL_SetRenderDrawColor(renderer, vpynq_options.bg_color.r,
                                     vpynq_options.bg_color.g, 
                                     vpynq_options.bg_color.b, 
                                     vpynq_options.bg_color.a);
    SDL_RenderFillRect(renderer, NULL);

    //Draw modules
    if(!board->render(renderer, board, NULL))
    {
        SDL_Log("ERR: render: rendering failed");
        return false;
    }

    SDL_RenderPresent(renderer);
    #ifdef VPYNQ_RDEBUG
    SDL_Log("Render done");
    #endif

    return true;
}

int main()
{

    SDL_SetAppMetadata("PYNQ-Z2 Simulator", "1.0", "com.offcourse.virtual-pynq");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("vpynq", 1920, 1080, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    

    if(!pynq_z2_init(renderer, (void**)&board) || board == NULL)
    {
        SDL_Log("ERR: main: pynq_z2_init: failed");
        return SDL_APP_FAILURE;
    }

    int program_active = true;
    while (program_active)
    {
        uint64_t frameBeginMilis = SDL_GetTicks();
        SDL_Event event;
        while(SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_EVENT_QUIT:
                    SDL_Log("Quit Recieved");
                    program_active = false;
                break;
            }
        }
        
        //Render issue should stop program.
        if(!render())
        {
            program_active = false;
        }
        capFPS(frameBeginMilis);
    }
    


    cleanup();

    return SDL_APP_SUCCESS;
}
