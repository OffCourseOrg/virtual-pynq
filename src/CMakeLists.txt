include(module/board/sources.txt)
include(module/component/sources.txt)

list(APPEND VPYNQ_SOURCES
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    ${CMAKE_CURRENT_LIST_DIR}/vpynq.c
)

add_compile_options(-Wall -Wextra -Wpedantic -fanalyzer)

add_executable(vpynq ${VPYNQ_SOURCES})
target_link_libraries(vpynq PRIVATE SDL3::SDL3 SDL3_image::SDL3_image)
