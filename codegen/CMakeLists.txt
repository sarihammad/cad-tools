add_library(cad-codegen
    jit.cpp
    transform_kernel.cpp
)

target_link_libraries(cad-codegen
    cad-tools-core
    PRIVATE
    LLVM
)

target_include_directories(cad-codegen PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)

# Compiler warnings
if(MSVC)
    target_compile_options(cad-codegen PRIVATE /W4)
else()
    target_compile_options(cad-codegen PRIVATE -Wall -Wextra -Wpedantic)
endif()

# LLVM configuration
if(LLVM_FOUND)
    target_compile_definitions(cad-codegen PRIVATE CADTOOLS_LLVM_AVAILABLE)
    
    # Get LLVM components
    llvm_map_components_to_libnames(LLVM_LIBS
        Core
        ExecutionEngine
        OrcJIT
        Support
        Target
        TransformUtils
    )
    
    target_link_libraries(cad-codegen PRIVATE ${LLVM_LIBS})
endif()
