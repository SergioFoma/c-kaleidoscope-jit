add_subdirectory(exceptions)

add_subdirectory(file_management)

add_subdirectory(frontend)

add_subdirectory(dumper)

add_executable(main)
target_sources(main PRIVATE main.cpp)
target_link_libraries(main PRIVATE frontend exceptions file_management dumper)
