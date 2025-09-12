add_executable(transform_demo
    transform_demo.cpp
)

target_link_libraries(transform_demo
    PRIVATE
    cad-tools-core
)

# Compiler warnings
if(MSVC)
    target_compile_options(transform_demo PRIVATE /W4)
else()
    target_compile_options(transform_demo PRIVATE -Wall -Wextra -Wpedantic)
endif()
