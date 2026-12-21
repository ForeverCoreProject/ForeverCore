# This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
#
# This file is free software; as a special exception the author gives
# unlimited permission to copy and/or distribute it, with or without
# modifications, as long as this notice is preserved.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
# implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

add_subdirectory(database)
add_subdirectory(proto)
add_subdirectory(shared)
# The login server is its own repository, ForeverCoreProject/ForeverBnetServer, checked out here
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/bnetserver/CMakeLists.txt)
  add_subdirectory(bnetserver)
else()
  message(STATUS "bnetserver: not checked out at src/server/bnetserver, building worldserver only "
    "(git clone https://github.com/ForeverCoreProject/ForeverBnetServer.git src/server/bnetserver)")
endif()
add_subdirectory(game)
add_subdirectory(scripts)
add_subdirectory(../modules modules)
add_subdirectory(worldserver)
