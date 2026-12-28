add_library(file_management OBJECT)
target_sources(file_management
  PUBLIC
    FILE_SET CXX_MODULES
    FILES
      file_management.cppm
)
target_link_libraries(file_management PUBLIC exceptions)
