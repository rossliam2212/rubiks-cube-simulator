include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

function(setup_dependencies)
    # system packages first => CPM as fall back

    find_package(OpenGL REQUIRED) # no fallback needed (always system)

    find_package(spdlog QUIET)
    if (NOT spdlog_FOUND)
        CPMAddPackage("gh:gabime/spdlog@1.15.1")
    endif()

    find_package(glfw3 QUIET)
    if (NOT glfw3_FOUND)
        CPMAddPackage("gh:glfw/glfw#3.4")
    endif()

    find_package(GLEW QUIET)
    if (NOT GLEW_FOUND)
        CPMAddPackage("gh:nigels-com/glew#glew-2.2.0" SOURCE_SUBDIR build/cmake)
    endif()

    find_package(glm QUIET)
    if (NOT glm_FOUND)
        CPMAddPackage("gh:g-truc/glm#1.0.1")
    endif()
endfunction()
