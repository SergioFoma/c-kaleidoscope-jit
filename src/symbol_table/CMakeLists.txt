add_library(symtab OBJECT)
target_sources(symtab
  PUBLIC
    FILE_SET CXX_MODULES
    FILES
      symtab.cppm
)
target_include_directories(symtab PUBLIC ../common)