add_library(exceptions OBJECT)
target_sources(exceptions
  PUBLIC
    FILE_SET CXX_MODULES
    FILES
      exceptions.cppm
)
