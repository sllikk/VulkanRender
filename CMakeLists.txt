cmake_minimum_required(VERSION 4.1)

project(Engine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROJECT_SRC
    "src/window.h"
    "src/material.h"
    "src/material.cpp"
    "src/VkBootstrap.h"
    "src/VkBootstrap.cpp"
    "src/VkBootstrapDispatch.h"
    "src/utils.hpp"
    "src/pipeline_manager.h"
    "src/timer.h"
    "src/input.h"
    "src/stb_image.h"
    "src/input.cpp"
    "src/stb_image_implementation.cpp"
    "src/pipeline_manager.cpp"

    "src/tiny_obj_loader.h"
    "src/tiny_obj_loader.cc"
    "src/device.h"
    "src/swapchain.h"
    "src/resources.h"
    "src/mesh.h"

    "src/device.cpp"
    "src/swapchain.cpp"
    "src/resources.cpp"

    "src/vma_implementation.cpp" "src/engine.h" "src/engine.cpp" "src/render_manager.h" "src/render_manager.cpp")

    set(PLATFORM_SRC_WIN32 
    "src/platform_dependent/win32_platform.h"
    )
    
    set(PLATFORM_SRC_APPLE 
    "src/platform_dependent/macos_platform.h"
    )

set(PROJECT_SRC_IMGUI
    src/imgui.h
    src/imconfig.h
    src/imgui_internal.h
    src/imgui.cpp
    src/imgui_demo.cpp
    src/imgui_draw.cpp
    src/imgui_widgets.cpp
    src/imgui_tables.cpp
    src/imstb_truetype.h
    src/imstb_textedit.h
    src/imstb_rectpack.h
    src/imgui_impl_vulkan.h
    src/imgui_impl_vulkan.cpp
    src/imgui_impl_glfw.h
    src/imgui_impl_glfw.cpp
)

find_package(Vulkan REQUIRED)

include(FetchContent)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.5.1
)

FetchContent_Declare(
        glm
        GIT_REPOSITORY	https://github.com/g-truc/glm.git
        GIT_TAG 	0af55ccecd98d4e5a8d1fad7de25ba429d60e863 #refs/tags/1.0.1
)

FetchContent_Declare(
        simdjson
        GIT_REPOSITORY  https://github.com/simdjson/simdjson.git
        GIT_TAG v4.0.0
)


FetchContent_MakeAvailable(glfw glm simdjson)

add_subdirectory(third-party/vk-bootstrap)



add_executable(${PROJECT_NAME} ${PROJECT_SRC} ${PROJECT_SRC_IMGUI})
   

if(WIN32)
    target_sources(${PROJECT_NAME} PRIVATE
         ${PLATFORM_SRC_WIN32})
endif()

if(APPLE)
    target_sources(Engine PRIVATE
         ${PLATFORM_SRC_APPLE})
endif()




set(GLSLC "${Vulkan_INCLUDE_DIR}/../Bin/glslc")

message("CMAKE_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}")

set(SHADERS_IN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/shaders")
set(SHADERS_OUT_DIR "${CMAKE_BINARY_DIR}/compiled_shaders")

file(GLOB SHADERS "${SHADERS_IN_DIR}/*.vert" "${SHADERS_IN_DIR}/*.frag")

file(MAKE_DIRECTORY ${SHADERS_OUT_DIR})

foreach(SHADER ${SHADERS})
    get_filename_component(SHADER_NAME ${SHADER} NAME)
    set(SHADER_OUT_NAME "${SHADERS_OUT_DIR}/${SHADER_NAME}.spv")
    list(APPEND SHADER_OUT_NAMES ${SHADER_OUT_NAME})
    add_custom_command(
            MAIN_DEPENDENCY ${SHADER}
            OUTPUT ${SHADER_OUT_NAME}
            COMMAND ${GLSLC}  ${SHADER} "-o" ${SHADER_OUT_NAME}
            VERBATIM)
endforeach()

add_custom_target(build_shaders DEPENDS ${SHADER_OUT_NAMES})

add_dependencies(${PROJECT_NAME} build_shaders)

target_include_directories(${PROJECT_NAME} PRIVATE ${Vulkan_INCLUDEB_DIRS})
target_link_libraries(${PROJECT_NAME} PUBLIC Vulkan::Vulkan)
target_link_libraries(${PROJECT_NAME} PUBLIC glfw glm::glm simdjson)
target_link_libraries(${PROJECT_NAME} PUBLIC vk-bootstrap::vk-bootstrap)

if(WIN32)
target_link_libraries(${PROJECT_NAME} PUBLIC shell32.lib kernel32.lib)
endif()