set(LIB_SOURCES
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
    ../../lib/stb-image/stb_image.cpp
    ../../lib/imgui/imgui.cpp
    ../../lib/imgui/imgui_draw.cpp
    ../../lib/imgui/imgui_tables.cpp
    ../../lib/imgui/imgui_widgets.cpp
    ../../lib/imgui/imgui_impl_glfw.cpp
    ../../lib/imgui/imgui_impl_opengl3.cpp
)

set(LIB_INCLUDES
    ../../include/rcs
    ../../lib
    ${CMAKE_BINARY_DIR}/configured_files/include
)

add_library(${LIB_NAME} STATIC ${LIB_SOURCES})

target_include_directories(${LIB_NAME} PUBLIC ${LIB_INCLUDES})

target_link_libraries(${LIB_NAME} PUBLIC
    spdlog::spdlog
    OpenGL::GL
    glfw
    GLEW::GLEW
    glm::glm
)

if (ENABLE_WARNINGS)
    target_set_warnings(${LIB_NAME} ${ENABLE_WARNINGS} ${ENABLE_WARNINGS_AS_ERRORS})
endif()
