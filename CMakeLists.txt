cmake_minimum_required(VERSION 3.20)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

project(Blackjack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(EMSCRIPTEN)
    set(BLACKJACK_TESTS_DEFAULT OFF)
else()
    set(BLACKJACK_TESTS_DEFAULT ON)
endif()

option(BLACKJACK_BUILD_TESTS "Build the unit tests" ${BLACKJACK_TESTS_DEFAULT})

include(FetchContent)

function(blackjack_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_library(blackjack_core STATIC
    src/core/bankroll.cpp
    src/core/blackjackRules.cpp
    src/core/deck.cpp
    src/core/game.cpp
    src/core/hand.cpp

    src/ui/logic/action.cpp
    src/ui/logic/dealPacer.cpp
    src/ui/logic/keybindings.cpp
    src/ui/logic/roundText.cpp
)

target_include_directories(blackjack_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
blackjack_enable_warnings(blackjack_core)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

if(EMSCRIPTEN)
    set(PLATFORM Web CACHE STRING "" FORCE)
endif()

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
)

FetchContent_MakeAvailable(raylib)

add_executable(blackjack
    src/main.cpp
    src/app.cpp

    src/graphics/cardRenderer.cpp
    src/graphics/chipRenderer.cpp

    src/platform.cpp

    src/ui/widgets/button.cpp
    src/ui/widgets/canvas.cpp
    src/ui/widgets/input.cpp
    src/ui/widgets/text.cpp

    src/ui/screens/actionBar.cpp
    src/ui/screens/gameView.cpp
    src/ui/screens/keybindingsMenu.cpp
)

target_link_libraries(blackjack PRIVATE blackjack_core raylib)
blackjack_enable_warnings(blackjack)

if(EMSCRIPTEN)
    set_target_properties(blackjack PROPERTIES SUFFIX ".html")

    target_link_options(blackjack PRIVATE
        -sUSE_GLFW=3
        -sALLOW_MEMORY_GROWTH=1
        -sEXIT_RUNTIME=0
        --preload-file ${CMAKE_CURRENT_SOURCE_DIR}/assets@/assets
    )

    target_link_options(blackjack PRIVATE --shell-file ${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html)
    set_property(TARGET blackjack APPEND PROPERTY LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html)
else()
    add_custom_command(TARGET blackjack POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:blackjack>/assets
    )
endif()

if(BLACKJACK_BUILD_TESTS)
    enable_testing()

    FetchContent_Declare(
        Catch2
        URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.7.1.tar.gz
    )

    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
    include(Catch)

    add_executable(blackjack_tests
        tests/helpers.hpp

        tests/core/test_bankroll.cpp
        tests/core/test_deck.cpp
        tests/core/test_game.cpp
        tests/core/test_hand.cpp
        tests/core/test_rules.cpp

        tests/ui/test_dealPacer.cpp
        tests/ui/test_focus.cpp
        tests/ui/test_keybindings.cpp
        tests/ui/test_layout.cpp
        tests/ui/test_roundText.cpp
    )

    target_include_directories(blackjack_tests PRIVATE tests)
    target_link_libraries(blackjack_tests PRIVATE blackjack_core Catch2::Catch2WithMain)
    blackjack_enable_warnings(blackjack_tests)

    catch_discover_tests(blackjack_tests)
endif()
