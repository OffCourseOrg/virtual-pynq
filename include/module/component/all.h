/*
 * Virtual PYNQ Module Components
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
 * Facilitates inclusion of all available module components.
 */

#include <component/component.h>
#include <component/sprite.h>
#include <component/switch.h>

#ifndef VPYNQ_COMPONENT_ALL
#define VPYNQ_COMPONENT_ALL

typedef union _VPYNQ_Components_
{
  VPYNQ_Component *Empty;
  VPYNQ_Sprite *Sprite;
  VPYNQ_Switch *Switch;
} VPYNQ_Components;

#endif //#ifndef VPYNQ_COMPONENT_ALL