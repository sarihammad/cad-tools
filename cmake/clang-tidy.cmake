# clang-tidy integration
find_program(CLANG_TIDY_EXE NAMES clang-tidy)

if(CLANG_TIDY_EXE)
    message(STATUS "clang-tidy found: ${CLANG_TIDY_EXE}")
    
    # Create a custom target for clang-tidy
    add_custom_target(clang-tidy
        COMMAND ${CLANG_TIDY_EXE}
        ${CMAKE_CURRENT_SOURCE_DIR}/include/cad/*.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
        --config-file=${CMAKE_CURRENT_SOURCE_DIR}/.clang-tidy
        --format-style=file
        --header-filter=${CMAKE_CURRENT_SOURCE_DIR}/include/cad/.*
        COMMENT "Running clang-tidy"
    )
    
    # Add clang-tidy to the test target if it exists
    if(TARGET test)
        add_dependencies(test clang-tidy)
    endif()
else()
    message(WARNING "clang-tidy not found - skipping static analysis")
endif()
