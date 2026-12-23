cmake_minimum_required(VERSION 3.20)
project(temporalRenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)
find_program(SLANGC_EXECUTABLE slangc REQUIRED)

set(SHADER_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/shaders/shader.slang)
set(SHADER_OUTPUT_DIR ${CMAKE_BINARY_DIR}/shaders)
set(SHADER_OUTPUT ${SHADER_OUTPUT_DIR}/slang.spv)

add_custom_command(
    OUTPUT ${SHADER_OUTPUT}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${SHADER_OUTPUT_DIR}
    COMMAND ${SLANGC_EXECUTABLE}
        ${SHADER_SOURCE}
        -target spirv
        -profile spirv_1_4
        -emit-spirv-directly
        -fvk-use-entrypoint-name
        -entry vertMain
        -entry fragMain
        -o ${SHADER_OUTPUT}
    DEPENDS ${SHADER_SOURCE}
    COMMENT "Compiling Slang shader to SPIR-V"
    VERBATIM
)

add_custom_target(temporalRendererShaders ALL DEPENDS ${SHADER_OUTPUT})

add_executable(temporalRenderer
    src/main.cpp
    src/core/application.cpp
    src/core/window.cpp
    src/core/vulkanContext.cpp
    src/renderer/renderer.cpp
    src/renderer/swapChain.cpp
    src/renderer/renderTarget.cpp
    src/passes/scenePass.cpp
    src/pipeline/descriptor.cpp
    src/pipeline/graphicsPipeline.cpp
    src/pipeline/shader.cpp
    src/resources/buffer.cpp
    src/resources/image.cpp
    src/resources/resourceUploader.cpp
    src/resources/texture.cpp
    src/scene/mesh.cpp
    src/scene/model.cpp
    src/utils/fileUtils.cpp
    src/utils/vulkanUtils.cpp
)

add_dependencies(temporalRenderer temporalRendererShaders)

target_include_directories(temporalRenderer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdParty/glfw
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdParty/stb
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdParty/tinyobjloader
)

target_compile_definitions(temporalRenderer PRIVATE
    VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
    GLM_FORCE_DEFAULT_ALIGNED_GENTYPES
    GLM_FORCE_DEPTH_ZERO_TO_ONE
    GLM_ENABLE_EXPERIMENTAL
)

target_link_libraries(temporalRenderer PRIVATE
    Vulkan::Vulkan
    glfw
)

# Put the executable and (run-time loaded) shaders next to each other.
set_target_properties(temporalRenderer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
