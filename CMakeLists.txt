cmake_minimum_required(VERSION 3.10)

project(azoya)

include(FetchContent)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

set(DIALOG_SRC ${CMAKE_CURRENT_LIST_DIR}/src/dialog/dialog_box.cpp
               ${CMAKE_CURRENT_LIST_DIR}/src/dialog/input_box.cpp
               ${CMAKE_CURRENT_LIST_DIR}/src/dialog/dialog_parser.cpp
               ${CMAKE_CURRENT_LIST_DIR}/src/dialog/dialog_manager.cpp)

set(GAME_SRC ${CMAKE_CURRENT_LIST_DIR}/src/main.cpp
             ${CMAKE_CURRENT_LIST_DIR}/src/game.cpp
             ${CMAKE_CURRENT_LIST_DIR}/src/npc.cpp
             ${CMAKE_CURRENT_LIST_DIR}/src/texture_changer.cpp
             ${CMAKE_CURRENT_LIST_DIR}/src/npc_parser.cpp
             ${CMAKE_CURRENT_LIST_DIR}/src/suitcase.cpp)

set(ASSET_PACKER_SRC ${CMAKE_CURRENT_LIST_DIR}/src/asset_packer/packer.cpp)

# Build main executable
add_executable(game ${GAME_SRC} ${DIALOG_SRC})

target_include_directories(game PUBLIC include/)
target_compile_features(game PRIVATE cxx_std_23)
target_link_libraries(game PRIVATE SFML::Graphics SFML::Audio)

# Build asset packer and run post build
add_executable(asset_packer ${ASSET_PACKER_SRC})

target_include_directories(asset_packer PUBLIC include/Azoya/asset_packer)
target_compile_features(asset_packer PRIVATE cxx_std_23)

add_custom_target(
  pack_assets ALL
  COMMAND asset_packer
  # DEPENDS assets.bin
)

install(TARGETS game RUNTIME DESTINATION bin)
