set(LIB_SOURCES
    ${PROJECT_SOURCE_DIR}/lib/glad/src/glad.c
    Cube.cpp
    RubiksCube.cpp
    UILayer.cpp
    Utils.cpp
    Camera.cpp
    IBO.cpp
    Mesh.cpp
    Shader.cpp
    Texture.cpp
    VAO.cpp
    VBO.cpp
    Window.cpp
    ${PROJECT_SOURCE_DIR}/lib/stb-image/stb_image.cpp
    ${PROJECT_SOURCE_DIR}/lib/imgui/imgui.cpp
    ${PROJECT_SOURCE_DIR}/lib/imgui/imgui_draw.cpp
    ${PROJECT_SOURCE_DIR}/lib/imgui/imgui_tables.cpp
    ${PROJECT_SOURCE_DIR}/lib/imgui/imgui_widgets.cpp
    ${PROJECT_SOURCE_DIR}/lib/imgui/imgui_impl_glfw.cpp
    ${PROJECT_SOURCE_DIR}/lib/imgui/imgui_impl_opengl3.cpp
)

set(LIB_INCLUDES
    ${PROJECT_SOURCE_DIR}/include/rcs
    ${PROJECT_SOURCE_DIR}/lib
    ${PROJECT_SOURCE_DIR}/lib/glad/include
    ${CMAKE_BINARY_DIR}/configured_files/include
)

add_library(${LIB_NAME} STATIC ${LIB_SOURCES})

target_include_directories(${LIB_NAME} PUBLIC ${LIB_INCLUDES})

target_link_libraries(${LIB_NAME} PUBLIC
    spdlog::spdlog
    OpenGL::GL
    glfw
    glm::glm
)

# On Windows, link against the OpenGL and system libs explicitly
if (WIN32)
    target_link_libraries(${LIB_NAME} PUBLIC opengl32)
endif()

if (ENABLE_WARNINGS)
    target_set_warnings(${LIB_NAME} ${ENABLE_WARNINGS} ${ENABLE_WARNINGS_AS_ERRORS})
endif()
