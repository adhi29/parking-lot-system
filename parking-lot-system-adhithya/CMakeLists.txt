cmake_minimum_required(VERSION 3.15)
project(ParkingLotSystem VERSION 1.0)

set(SOURCES
    source/main.cpp
    source/Level.cpp
    source/ParkingLot.cpp
    source/ParkingSpot.cpp
    source/Vehicle.cpp
)

add_executable(parking ${SOURCES})

target_include_directories(parking PRIVATE includes/)

install(TARGETS parking DESTINATION bin)