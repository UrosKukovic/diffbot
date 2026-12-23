cmake_minimum_required(VERSION 3.20)
project(diffbot_core)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

find_package(ament_cmake REQUIRED)

add_library(diffbot_core SHARED
  src/diff_drive.cpp
  src/odometry.cpp
  src/angles.cpp
)
add_library(diffbot_core::diffbot_core ALIAS diffbot_core)

target_compile_features(diffbot_core PUBLIC cxx_std_20)

target_include_directories(diffbot_core PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

install(DIRECTORY include/ DESTINATION include)
install(TARGETS diffbot_core EXPORT export_diffbot_core
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

add_executable(experiment_euler_vs_exact_arc
  experiments/E1_euler_vs_exact_arc/main.cpp
)

target_link_libraries(experiment_euler_vs_exact_arc
  PRIVATE diffbot_core::diffbot_core
)

# Lets other packages do find_package(diffbot_core) + diffbot_core::diffbot_core
ament_export_targets(export_diffbot_core HAS_LIBRARY_TARGET)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_ring_buffer test/test_ring_buffer.cpp)
  ament_add_gtest(test_diff_drive test/test_diff_drive.cpp)
  ament_add_gtest(test_odometry test/test_odometry.cpp)
  ament_add_gtest(test_angles test/test_angles.cpp)
  target_link_libraries(test_ring_buffer diffbot_core::diffbot_core)
  target_link_libraries(test_diff_drive diffbot_core::diffbot_core)
  target_link_libraries(test_odometry diffbot_core::diffbot_core)
  target_link_libraries(test_angles diffbot_core::diffbot_core)
endif()

ament_package()
