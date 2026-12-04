cmake_minimum_required(VERSION 3.20)
project(WarioWareTwistedRecomp VERSION 0.0.3 LANGUAGES C CXX)
set(GBARECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/gbarecomp" CACHE PATH "Shared engine")
include("${GBARECOMP_ROOT}/cmake/GbaGame.cmake")

if(ANDROID)
    set(_target main)
else()
    set(_target WarioWareTwistedRecomp)
endif()
gbarecomp_add_game(${_target}
    CONFIG variants/warioware_twisted/game.toml DEBUG_PORT 19876
    WINDOW_TITLE "WarioWareTwistedRecomp" STACK 268435456
    DEFINITIONS "GBARECOMP_BUILTIN_NAME=\"WarioWare: Twisted! (USA)\""
        "GBARECOMP_BUILTIN_SHA1=\"f0102d0d6f7596fe853d5d0a94682718278e083a\""
        GBARECOMP_BUILTIN_CRC32=0 "GBARECOMP_BUILTIN_REGION=\"USA\""
    SOURCES src/main.cpp)
