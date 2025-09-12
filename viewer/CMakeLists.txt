add_executable(cad-viewer
    main_viewer.cpp
    gl_utils.cpp
)

target_link_libraries(cad-viewer
    PRIVATE
    cad-tools-core
    glfw
)

# Find OpenGL
find_package(OpenGL REQUIRED)
target_link_libraries(cad-viewer PRIVATE OpenGL::GL)

# Copy shaders to build directory
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/shaders DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# Dependencies
CPMAddPackage("gh:glfw/glfw#3.3.8")
# CPMAddPackage("gh:glad/glad#0.1.36")  # Disabled for now

# Compiler warnings
if(MSVC)
    target_compile_options(cad-viewer PRIVATE /W4)
else()
    target_compile_options(cad-viewer PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Set working directory for running the viewer
set_target_properties(cad-viewer PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
)
