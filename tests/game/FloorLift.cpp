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

#include <utility>
#include <vector>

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

namespace
{
// A run's end, seen from where it starts, over a world of horizontal surfaces at the end's (x, y), each either seen from the
// start or behind rock. heightBelow gives the highest surface at or under z within maxSearchDist, as VMapManager::getHeight does.
struct RunEnd
{
    std::vector<std::pair<float, bool>> surfaces;   // height, seen from the start
    bool endSeen = false;                           // the end at its own height (on a floor, or under one)
    float endZ = 0.0f;

    float HeightBelow(float z, float maxSearchDist) const
    {
        float best = NoFloor;
        for (auto const& [surfaceZ, seen] : surfaces)
            if (surfaceZ <= z && surfaceZ >= z - maxSearchDist && surfaceZ > best)
                best = surfaceZ;
        return best;
    }

    bool Sees(float z) const
    {
        if (z == endZ)
            return endSeen;
        for (auto const& [surfaceZ, seen] : surfaces)
            if (surfaceZ == z)
                return seen;
        return false;
    }

    float Lift(float startZ, float run)
    {
        return RunEndZ(startZ, endZ, run, [this](float z, float d) { return HeightBelow(z, d); }, [this](float z) { return Sees(z); });
    }
};
}

TEST_CASE("A fear run up Onyxia's bowl ends on the floor, not under it", "[FloorLift]")
{
    // The run starts at -86.0 and keeps that height; 18 yards on the floor has risen to -81.5, 4.5 yards above the end.
    RunEnd end{ { { -81.5f, true } }, false, -86.0f };
    CHECK(end.Lift(-86.0f, 18.0f) == -81.5f);
}

TEST_CASE("An end the runner sees keeps its height, even under a surface it also sees", "[FloorLift]")
{
    // On a lower floor under a balcony: the end is on the floor already.
    RunEnd end{ { { -80.0f, true } }, true, -86.0f };
    CHECK(end.Lift(-84.0f, 12.0f) == -86.0f);
}

TEST_CASE("A ceiling over the end is passed over for the floor under it", "[FloorLift]")
{
    // The search starts inside the rock: the first surface down is the cave's ceiling, behind rock from the start.
    RunEnd end{ { { -76.0f, false }, { -83.0f, true } }, false, -86.0f };
    CHECK(end.Lift(-86.0f, 20.0f) == -83.0f);
}

TEST_CASE("A floor higher than a walkable slope climbs over the run is not taken", "[FloorLift]")
{
    // 2 yards of run climb at most 2 * tan(55 degrees) = 2.86 yards: a ledge 4 yards up is not where the run went.
    RunEnd end{ { { -82.0f, true } }, false, -86.0f };
    CHECK(end.Lift(-86.0f, 2.0f) == -86.0f);
    CHECK(RunRise(2.0f) == Catch::Approx(2.856f).margin(0.01f));
    CHECK(RunRise(100.0f) == MaxRunRise);
    CHECK(RunRise(-1.0f) == 0.0f);
}

TEST_CASE("No floor seen above the end leaves it where it is", "[FloorLift]")
{
    RunEnd none{ {}, false, -86.0f };
    CHECK(none.Lift(-86.0f, 20.0f) == -86.0f);
    // only surfaces behind rock: an upper level and a ceiling
    RunEnd hidden{ { { -78.0f, false }, { -82.0f, false } }, false, -86.0f };
    CHECK(hidden.Lift(-86.0f, 20.0f) == -86.0f);
}
