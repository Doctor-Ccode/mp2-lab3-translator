find_package(Threads REQUIRED)
add_library(gtest STATIC gtest-all.cc)
target_include_directories(gtest SYSTEM PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(gtest PUBLIC Threads::Threads)
