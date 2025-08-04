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
#include <board/pynq-z2.h>
#include <component/component.h>

#ifndef VPYNQ_BOARD_ALL
#define VPYNQ_BOARD_ALL

#define VPYNQ_BOARD_TYPE VPYNQ_BoardType type

typedef struct _VPYNQ_Board_ {
  VPYNQ_BOARD_TYPE;
  VPYNQ_COMPONENT_FNC_DESTROY;
  VPYNQ_COMPONENT_FNC_RENDER;
} VPYNQ_Board;

typedef union _VPYNQ_Boards_
{
  VPYNQ_Board *Empty;
  Board_PYNQ_Z2 *Pynq_z2;
} VPYNQ_Boards;

#endif //#ifndef VPYNQ_BOARD_ALL