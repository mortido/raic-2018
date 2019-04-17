cmake_minimum_required(VERSION 3.12)
project(raic_2018)

set(CMAKE_CXX_STANDARD 17)
# Add DEBUG directive
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Wunknown-pragmas -DDEBUG")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DLOCAL_RUN")
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17 -static \
#    -fno-optimize-sibling-calls -fno-strict-aliasing -D_LINUX \
#    -lm -s -O2 -Wall -Wtype-limits -Wno-unknown-pragmas")

set(BASE_SOURCE_FILES
        RemoteProcessClient.cpp
        Runner.cpp
        Strategy.cpp
        MyStrategy.cpp
        csimplesocket/ActiveSocket.cpp
        csimplesocket/HTTPActiveSocket.cpp
        csimplesocket/PassiveSocket.cpp
        csimplesocket/SimpleSocket.cpp
        )
set(MY_SOURCE_FILES Vec3D.cpp ArenaHelper.cpp Solver.cpp)

set(SOURCE_FILES ${BASE_SOURCE_FILES} ${MY_SOURCE_FILES})

add_executable(raic_2018 ${SOURCE_FILES})
target_link_libraries(raic_2018 -lws2_32)

set(TEST_SOURCE_FILES ${MY_SOURCE_FILES} tests/all.cpp)

add_executable(tests ${TEST_SOURCE_FILES})