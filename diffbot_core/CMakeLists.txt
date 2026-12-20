cmake_minimum_required(VERSION 3.20)
project(diffbot_core)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

find_package(ament_cmake REQUIRED)

# Header-only library: INTERFACE means nothing is compiled here; every
# property below is passed on to whoever links against diffbot_core.
add_library(diffbot_core INTERFACE)
add_library(diffbot_core::diffbot_core ALIAS diffbot_core)

target_compile_features(diffbot_core INTERFACE cxx_std_20)

target_include_directories(diffbot_core INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

install(DIRECTORY include/ DESTINATION include)
install(TARGETS diffbot_core EXPORT export_diffbot_core)

# Lets other packages do find_package(diffbot_core) + diffbot_core::diffbot_core
ament_export_targets(export_diffbot_core HAS_LIBRARY_TARGET)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_ring_buffer test/test_ring_buffer.cpp)
  target_link_libraries(test_ring_buffer diffbot_core::diffbot_core)
endif()

ament_package()
