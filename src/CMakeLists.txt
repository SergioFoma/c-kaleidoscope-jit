add_subdirectory(exceptions)

add_subdirectory(file_management)

add_subdirectory(symbol_table)

add_subdirectory(frontend)

add_subdirectory(dumper)

# download utiles
include(FetchContent)

FetchContent_Declare(
  cli11
  URL https://github.com/CLIUtils/CLI11/archive/refs/tags/v2.7.2.zip
  FIND_PACKAGE_ARGS NAMES CLI11 CONFIG
)

FetchContent_MakeAvailable(cli11)

# main

add_executable(main)
target_sources(main PRIVATE main.cpp)
target_link_libraries(main PRIVATE CLI11::CLI11 frontend exceptions file_management dumper symtab)