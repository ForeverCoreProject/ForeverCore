/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef TRINITY_FLOOR_LIFT_H
#define TRINITY_FLOOR_LIFT_H

// A player the server moves (a fear) follows the spline it is sent exactly, through any geometry, and only takes up gravity
// again where the spline ends. The navmesh is sampled every 16 cells (~4.3 yards), so across an uneven cave or building floor
// its polygons can sag below the floor between samples. The usual ground snap searches from only Z_OFFSET_FIND_HEIGHT (0.5
// yards) above a point, so a point more than that under the floor starts its search under the floor too, misses it and stays
// there: the feared player was run into the floor and fell through it when the fear ended (Onyxia's Lair, Bellowing Roar).
//
// Such a path point is lifted onto a floor found within SearchRise above it. SearchRise is kept under the navmesh agent height
// (TileBuilder: walkableHeight 6 cells of 0.2667 = 1.6 yards), the least clearance a navmesh polygon has under any overhang,
// so the search cannot reach up to the underside of an arch or ceiling the path runs under.
namespace FloorLift
{
    constexpr float SearchRise = 1.5f;

    // pointZ: the path point's height. floorZ: the highest floor found searching down from pointZ + SearchRise (a very low
    // value, such as VMAP_INVALID_HEIGHT_VALUE, when there is none). Returns the height the point should have.
    inline float LiftedZ(float pointZ, float floorZ)
    {
        if (floorZ > pointZ && floorZ <= pointZ + SearchRise)
            return floorZ;
        return pointZ;
    }
}

#endif
