cmake_minimum_required(VERSION 3.10)
project(OpenGLGP)

file(GLOB_RECURSE MOJE_NAGLOWKI "${CMAKE_SOURCE_DIR}/headers/*.h")

file(GLOB_RECURSE SOURCE_FILES *.c *.cpp)
file(GLOB_RECURSE HEADER_FILES *.h *.hpp)

file(GLOB_RECURSE ASSETS_FILES "${CMAKE_SOURCE_DIR}/res/*.*")
set_source_files_properties(${ASSETS_FILES} PROPERTIES HEADER_FILE_ONLY TRUE)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SOURCE_FILES})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${HEADER_FILES})
source_group(TREE ${CMAKE_SOURCE_DIR}         FILES ${ASSETS_FILES})

add_executable(${PROJECT_NAME} 
    ${SOURCE_FILES} 
    ${HEADER_FILES} 
    ${ASSETS_FILES} 
    ${MOJE_NAGLOWKI} 
)

target_compile_definitions(${PROJECT_NAME} PRIVATE GLFW_INCLUDE_NONE)
target_compile_definitions(${PROJECT_NAME} PRIVATE LIBRARY_SUFFIX="")

target_include_directories(${PROJECT_NAME} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    "${CMAKE_SOURCE_DIR}/headers"
    ${glad_SOURCE_DIR}
    ${stb_image_SOURCE_DIR}
    ${imgui_SOURCE_DIR}
)

target_link_libraries(${PROJECT_NAME} 
    ${OPENGL_LIBRARIES}
    glad
    stb_image
    assimp
    glfw
    imgui
    spdlog
    glm::glm
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD 
    COMMAND ${CMAKE_COMMAND} -E create_symlink
    ${CMAKE_SOURCE_DIR}/res
    ${CMAKE_CURRENT_BINARY_DIR}/res
)

if(MSVC)
    target_compile_definitions(${PROJECT_NAME} PUBLIC NOMINMAX)
endif()