/*
 * Virtual PYNQ Board boards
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
 * Facilitates inclusion of all available boards.
 */

#include <board/types.h>
#include <component/component.h>

#ifndef VPYNQ_BOARD
#define VPYNQ_BOARD

typedef struct _VPYNQ_Board_ {
  VPYNQ_BOARD_TYPE;
  VPYNQ_COMPONENT_FNC_DESTROY;
  VPYNQ_COMPONENT_FNC_RENDER;
} VPYNQ_Board;

#endif //#ifndef VPYNQ_BOARD