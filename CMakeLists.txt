cmake_minimum_required(VERSION 3.10)
project(MemoryGame)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
  SFML
  GIT_REPOSITORY https://github.com/SFML/SFML.git
  GIT_TAG 2.6.2
)
FetchContent_MakeAvailable(SFML)

include_directories(
    .
    logic
    models
    ui
)

add_executable(MemoryGame
    main.cpp
    logic/Game.cpp
    logic/ScoreManager.cpp
    models/Board.cpp
    models/Tile.cpp
    models/Player.cpp
    ui/GameGUI.cpp
)

target_link_libraries(MemoryGame sfml-graphics sfml-window sfml-system)


set_target_properties(MemoryGame PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)