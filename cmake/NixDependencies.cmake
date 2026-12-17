find_package(SDL3 REQUIRED)
find_package(glfw3 REQUIRED)
find_package(spdlog REQUIRED)
find_package(glm REQUIRED)
find_package(Vulkan REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glbinding REQUIRED)
find_package(Taskflow CONFIG REQUIRED)
find_package(readerwriterqueue CONFIG REQUIRED)

find_package(Taskflow CONFIG REQUIRED)
find_package(readerwriterqueue CONFIG REQUIRED)

include(FetchContent)

FetchContent_Declare(
    concurrentqueue
    GIT_REPOSITORY https://github.com/cameron314/concurrentqueue.git
    GIT_TAG        v1.0.5
    SOURCE_SUBDIR  cmake_skip
)
FetchContent_MakeAvailable(concurrentqueue)

if(NOT TARGET concurrentqueue)
  add_library(concurrentqueue INTERFACE)
  target_include_directories(concurrentqueue
  INTERFACE "${concurrentqueue_SOURCE_DIR}")
endif()
