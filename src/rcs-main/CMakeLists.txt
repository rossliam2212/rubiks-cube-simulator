add_executable(${EXE_NAME} main.cpp)

target_link_libraries(${EXE_NAME} PRIVATE ${LIB_NAME})

# Copy resources next to the executable so relative paths work
add_custom_command(TARGET ${EXE_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:${EXE_NAME}>/resources"
)

if (ENABLE_WARNINGS)
    target_set_warnings(${EXE_NAME} ${ENABLE_WARNINGS} ${ENABLE_WARNINGS_AS_ERRORS})
endif()
