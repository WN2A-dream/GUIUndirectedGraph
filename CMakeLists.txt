cmake_minimum_required(VERSION 3.16)
project(GUIUndirectedGraph)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ビルドタイプが指定されていない場合はReleaseにする
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# リリースビルドの最適化設定
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -s")
    endif()
endif()

# GLFW
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Include directories
include_directories(libs/imgui)
include_directories(libs/imgui/backends)
include_directories(libs/glfw/include)
include_directories(libs/nlohmann)

# Find OpenGL
find_package(OpenGL REQUIRED)

# GLFW library
add_subdirectory(libs/glfw)

# Dear ImGui sources
set(IMGUI_SOURCES
    libs/imgui/imgui.cpp
    libs/imgui/imgui_demo.cpp
    libs/imgui/imgui_draw.cpp
    libs/imgui/imgui_tables.cpp
    libs/imgui/imgui_widgets.cpp
    libs/imgui/backends/imgui_impl_glfw.cpp
    libs/imgui/backends/imgui_impl_opengl3.cpp
)

# Application sources
set(APP_SOURCES
    src/main.cpp
    src/graph.cpp
    src/gui.cpp
)

# Windows resource file
if(WIN32)
    set(RESOURCE_FILES
        resources/app.rc
    )
endif()

# Create executable
if(WIN32)
    add_executable(${PROJECT_NAME} WIN32 ${APP_SOURCES} ${IMGUI_SOURCES} ${RESOURCE_FILES})
else()
    add_executable(${PROJECT_NAME} ${APP_SOURCES} ${IMGUI_SOURCES})
endif()

# Link libraries
target_link_libraries(${PROJECT_NAME} glfw OpenGL::GL)

# Windows specific settings
if(WIN32)
    # リソースコンパイラの設定
    enable_language(RC)
    
    # ウィンドウアプリケーションとして設定（コンソールなし）
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
    
    # MinGW用の追加設定
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        set_target_properties(${PROJECT_NAME} PROPERTIES
            LINK_FLAGS "-mwindows -static-libgcc -static-libstdc++"
        )
    endif()
    
    # Visual Studio用の設定
    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        set_target_properties(${PROJECT_NAME} PROPERTIES
            LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup"
        )
    endif()
endif()
