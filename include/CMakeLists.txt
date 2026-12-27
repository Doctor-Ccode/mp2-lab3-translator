add_library(translator INTERFACE)
target_include_directories(translator INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_sources(translator INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/translator.h)
