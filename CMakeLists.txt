cmake_minimum_required(VERSION 3.12)
project(raic_2018)

set(CMAKE_CXX_STANDARD 17)

set(BASE_SOURCE_FILES
        Runner.cpp
        Strategy.cpp
        MyStrategy.cpp
        csimplesocket/ActiveSocket.cpp
        csimplesocket/HTTPActiveSocket.cpp
        csimplesocket/PassiveSocket.cpp
        csimplesocket/SimpleSocket.cpp
        RemoteProcessClient.cpp)
set(MY_SOURCE_FILES Units.cpp Simulation.cpp)

set(SOURCE_FILES ${BASE_SOURCE_FILES} ${MY_SOURCE_FILES})

add_executable(raic_2018 ${SOURCE_FILES})


set(TEST_SOURCE_FILES ${MY_SOURCE_FILES} tests/all.cpp)

add_executable(tests ${TEST_SOURCE_FILES})