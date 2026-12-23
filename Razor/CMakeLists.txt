cmake_minimum_required(VERSION 3.15)

file(GLOB_RECURSE RAZOR_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

# These are ImGui backend sources, so they belong to the ImGui target.
list(REMOVE_ITEM RAZOR_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Platform/OpenGL/imgui_impl_glfw.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Platform/OpenGL/imgui_impl_opengl3.cpp"
)

add_library(Razor SHARED ${RAZOR_SOURCES})

set_target_properties(Razor PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    POSITION_INDEPENDENT_CODE ON
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin/${OUTPUT_SUFFIX}/Razor"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin/${OUTPUT_SUFFIX}/Razor"
)

# RTTI required by JoltPhysics
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(Razor PRIVATE /GR)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        target_compile_options(Razor PRIVATE /GR)
    else()
        target_compile_options(Razor PRIVATE -frtti)
    endif()
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        target_compile_options(Razor PRIVATE
            -Wno-nontrivial-memcall 
        )
    endif()
    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
        target_compile_options(Razor PRIVATE
            -Wno-nontrivial-memaccess
        )
    endif()
endif()

# Per-config optimization
target_compile_options(Razor PRIVATE
    $<$<AND:$<NOT:$<CXX_COMPILER_ID:MSVC>>,$<CONFIG:Debug>>:-O2>
    $<$<AND:$<NOT:$<CXX_COMPILER_ID:MSVC>>,$<CONFIG:Debug>>:-fno-omit-frame-pointer>
    $<$<AND:$<NOT:$<CXX_COMPILER_ID:MSVC>>,$<CONFIG:Release>>:-O2>
    $<$<AND:$<NOT:$<CXX_COMPILER_ID:MSVC>>,$<CONFIG:Dist>>:-O3>
    $<$<AND:$<CXX_COMPILER_ID:MSVC>,$<OR:$<CONFIG:Release>,$<CONFIG:Dist>>>:/O2>
)



# Global defines
target_compile_definitions(Razor PRIVATE
    _CRT_SECURE_NO_WARNINGS
    JPH_PROFILE_ENABLED
    JPH_DEBUG_RENDERER
    JPH_OBJECT_STREAM
    YAML_CPP_STATIC_DEFINE
    RZ_BUILD_DLL
    IMGUI_IMPL_OPENGL_LOADER_CUSTOM
)

# Platform defines
target_compile_definitions(Razor PRIVATE
    $<$<PLATFORM_ID:Windows>:RZ_PLATFORM_WINDOWS;JPH_FLOATING_POINT_EXCEPTIONS_ENABLED>
    $<$<PLATFORM_ID:Linux>:RZ_PLATFORM_LINUX;CORAL_LINUX>
)

# GLFW backend define
if(UNIX AND NOT APPLE)
    if(RAZOR_GLFW_BACKEND STREQUAL "wayland")
        target_compile_definitions(Razor PRIVATE RZ_GLFW_WAYLAND IMGUI_IMPL_GLFW_DISABLE_X11)
    else()
        target_compile_definitions(Razor PRIVATE RZ_GLFW_X11 IMGUI_IMPL_GLFW_DISABLE_WAYLAND)
    endif()
endif()

# Include directories for header-only and non-target deps
target_include_directories(Razor PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
target_include_directories(Razor SYSTEM PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/spdlog/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/stb_image/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/glm"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/entt/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/JoltPhysics"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/ImGuizmo/src"
)

target_link_libraries(Razor PRIVATE
    RazorWarnings
)

target_link_libraries(ImGui PRIVATE
    glfw
    Glad
)

# Vendor targets (propagate includes via PUBLIC interface of each target)
target_link_libraries(Razor PUBLIC
    glfw
    ImGui
    imguizmo
    Glad
    yaml-cpp
    Coral.Native
    assimp
    ${FREETYPE_TARGET}
)

# Jolt: wrap in --whole-archive on Linux to pull all symbols
if(UNIX AND NOT APPLE)
    target_link_options(Razor PRIVATE
        -Wl,--whole-archive $<TARGET_FILE:Jolt> -Wl,--no-whole-archive
    )
    add_dependencies(Razor Jolt)
else()
    target_compile_definitions(Jolt PUBLIC
        JPH_FLOATING_POINT_EXCEPTIONS_ENABLED
    )
    target_link_libraries(Razor PRIVATE Jolt)
endif()

# Platform link libraries
target_link_libraries(Razor PRIVATE
    $<$<PLATFORM_ID:Windows>:opengl32>
    $<$<PLATFORM_ID:Linux>:GL;dl;pthread;z>
)

if(RAZOR_GLFW_BACKEND STREQUAL "wayland")
    target_link_libraries(Razor PRIVATE EGL wayland-client wayland-egl wayland-cursor)
else()
    target_link_libraries(Razor PRIVATE
        $<$<PLATFORM_ID:Linux>:X11;Xrandr;Xi;Xcursor>
    )
endif()

# Post-build: copy Razor .so + Coral.Managed DLL to Edge output dir
set(EDGE_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/bin/${OUTPUT_SUFFIX}/Edge")
set(CORAL_BUILD_DIR "${CMAKE_SOURCE_DIR}/Razor/vendor/Coral/Build/$<CONFIG>")
set(IMGUIZMO_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)

add_custom_command(TARGET Razor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${EDGE_OUTPUT_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:Razor>"
        "${EDGE_OUTPUT_DIR}/$<TARGET_FILE_NAME:Razor>"
    COMMENT "Copying Razor to Edge output"
)

install(TARGETS Razor
    ARCHIVE
        DESTINATION SDK/lib
        COMPONENT SDK
    LIBRARY
        DESTINATION SDK/lib
        COMPONENT SDK
    RUNTIME DESTINATION SDK/bin
        COMPONENT SDK
)

install(DIRECTORY src/
    DESTINATION SDK/include/Razor
    COMPONENT SDK
    FILES_MATCHING
    PATTERN "*.h"
    PATTERN "*.hpp"
)

install(DIRECTORY vendor/entt/single_include/entt/
    DESTINATION SDK/include/entt
    COMPONENT SDK
)

install(FILES
    "${CMAKE_SOURCE_DIR}/Razor-ScriptBridge/bin/$<CONFIG>/net9.0/Razor-ScriptBridge.dll"
    DESTINATION SDK/lib
    COMPONENT SDK
)

install(FILES
    "${CORAL_BUILD_DIR}/Coral.Managed.dll"
    DESTINATION SDK/lib
    COMPONENT SDK
)

install(FILES
    "${CORAL_BUILD_DIR}/Coral.Managed.runtimeconfig.json"
    DESTINATION SDK/lib
    COMPONENT SDK
)

add_custom_target(GameSDK ALL
    COMMAND ${CMAKE_COMMAND}
        --install ${CMAKE_BINARY_DIR}
        --prefix ${EDGE_OUTPUT_DIR}
        --component SDK
    COMMENT "Building Game SDK..."
    DEPENDS Razor
)