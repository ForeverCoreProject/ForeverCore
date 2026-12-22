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
#include "tc_catch2.h"

#include "../../src/server/game/Movement/FloorLift.h"

using namespace FloorLift;

namespace
{
constexpr float NoFloor = -200000.0f; // VMAP_INVALID_HEIGHT_VALUE
}

TEST_CASE("A fear path point sagging under a cave floor is lifted onto it", "[FloorLift]")
{
    // Onyxia's Lair: the floor at -84.0, the navmesh point under it.
    CHECK(LiftedZ(-84.6f, -84.0f) == -84.0f);
    CHECK(LiftedZ(-85.4f, -84.0f) == -84.0f);
}

TEST_CASE("A fear path point on or above the floor keeps its height", "[FloorLift]")
{
    CHECK(LiftedZ(-84.0f, -84.0f) == -84.0f);
    CHECK(LiftedZ(-83.7f, -84.0f) == -83.7f);
}

TEST_CASE("A fear path point with no floor near above it keeps its height", "[FloorLift]")
{
    CHECK(LiftedZ(-84.0f, NoFloor) == -84.0f);
    // A surface higher than SearchRise above the point is not one it sagged under (an arch or ceiling over the path).
    CHECK(LiftedZ(-84.0f, -84.0f + SearchRise + 0.1f) == -84.0f);
}

TEST_CASE("The search cannot reach the least clearance a navmesh polygon has under an overhang", "[FloorLift]")
{
    // TileBuilder: walkableHeight 6 cells of BASE_UNIT_DIM 0.2666666 yards.
    constexpr float AgentHeight = 6 * 0.2666666f;
    STATIC_REQUIRE(SearchRise < AgentHeight);
    // Yet it reaches below Z_OFFSET_FIND_HEIGHT (0.5), the depth the usual ground snap already covers.
    STATIC_REQUIRE(SearchRise > 0.5f);
}
