cmake_minimum_required(VERSION 3.12)
project(raic_2018)

set(CMAKE_CXX_STANDARD 17)
# Add DEBUG directive
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Wunknown-pragmas -DDEBUG")

set(BASE_SOURCE_FILES
        Runner.cpp
        Strategy.cpp
        MyStrategy.cpp
        csimplesocket/ActiveSocket.cpp
        csimplesocket/HTTPActiveSocket.cpp
        csimplesocket/PassiveSocket.cpp
        csimplesocket/SimpleSocket.cpp
        RemoteProcessClient.cpp)
set(MY_SOURCE_FILES Units.cpp Simulation.cpp Vec3D.cpp ArenaHelper.cpp)

set(SOURCE_FILES ${BASE_SOURCE_FILES} ${MY_SOURCE_FILES})

add_executable(raic_2018 ${SOURCE_FILES})
target_link_libraries(raic_2018 -lws2_32)

set(TEST_SOURCE_FILES ${MY_SOURCE_FILES} tests/all.cpp)

add_executable(tests ${TEST_SOURCE_FILES})