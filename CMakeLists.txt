cmake_minimum_required(VERSION 3.16)
cmake_policy(SET CMP0135 NEW)

find_program(CCACHE_FOUND ccache)
if(CCACHE_FOUND)
  set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE ccache)
endif(CCACHE_FOUND)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")


project(virtual-pynq)
add_subdirectory(dependencies)
add_subdirectory(src)

# Link to the actual SDL3 library.
target_link_libraries(vpynq PRIVATE SDL3::SDL3)
