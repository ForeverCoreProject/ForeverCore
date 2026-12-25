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

#include <algorithm>
#include <cmath>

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

    // Where a map has no navmesh (Onyxia's Lair: the site's mmaps cover maps 0 and 1 alone) a fear runs a straight line to the
    // point MovePositionToFirstCollision gives. That point keeps the runner's own height and is snapped by a ground search from only
    // Z_OFFSET_FIND_HEIGHT above it, so wherever the floor rises more than that over the run (a fear runs away from Onyxia, up her
    // bowl toward the walls) the search starts under the floor and the run ends under it. LiftedZ's 1.5 yards do not reach a
    // steeper rise. So an end the runner does not see from where it starts (it is under the floor) is searched for a floor from as
    // high as a walkable slope can climb over the run (RunRise). A surface found is taken only if the runner sees it: one it cannot
    // see is a ceiling or an upper level (seen from below, it is behind rock), and the search goes on below it. An end the runner
    // sees is on a floor already and keeps its height, even under a balcony it could also see.
    constexpr float WalkableSlope = 55.0f;   // degrees: TileBuilder's walkableSlopeAngle, the steepest floor the navmesh walks
    constexpr float MaxRunRise = 12.0f;      // yards: a fear's run is at most ~36 yards, which that slope would make 51
    constexpr int MaxSearches = 4;           // surfaces tried, top down, before the point keeps its height
    constexpr float UnderSurface = 0.05f;    // the next search starts this far under a surface that was refused

    // How far a floor can rise over a run of `run` yards (horizontal) and still be walked up.
    inline float RunRise(float run)
    {
        constexpr float DegToRad = 3.14159265358979323846f / 180.0f;
        return std::min(std::max(run, 0.0f) * std::tan(WalkableSlope * DegToRad), MaxRunRise);
    }

    // startZ: where the run starts. endZ: the height the run's end has now. run: its horizontal length.
    // heightBelow(z, maxSearchDist): the highest static surface under (x, y, z) at the run's end, within maxSearchDist (a value at
    // or under endZ, such as VMAP_INVALID_HEIGHT_VALUE, when there is none). sees(z): whether the runner sees the run's end at
    // height z from where it starts (a point just above z: one at the runner's half height would see over a floor it is under).
    // Returns the height the end should have: a floor above endZ, or endZ.
    template <typename HeightBelow, typename Sees>
    float RunEndZ(float startZ, float endZ, float run, HeightBelow heightBelow, Sees sees)
    {
        if (sees(endZ))
            return endZ;
        float top = startZ + RunRise(run);
        for (int i = 0; i < MaxSearches && top > endZ; ++i)
        {
            float const floorZ = heightBelow(top, top - endZ);
            if (!(floorZ > endZ))
                break;
            if (sees(floorZ))
                return floorZ;
            top = floorZ - UnderSurface;
        }
        return endZ;
    }
}

#endif
