cmake_minimum_required(VERSION 3.20)

# Projekt neve, verziója és a használt nyelv
project(MyProject VERSION 1.0 LANGUAGES CXX)

# C++ szabvány beállítása (pl. C++20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include(FetchContent)

# 2. A külső könyvtár megadása (pl. Git repository és konkrét verzió/tag)
FetchContent_Declare(
    Interfaces
    GIT_REPOSITORY https://github.com/koTomi11/Interfaces.git
    GIT_TAG        main  # Mindig konkrét tag-et vagy commit hash-t használj!
)
FetchContent_MakeAvailable(Interfaces)

set(GLAD_GL_VERSION "4.6" CACHE STRING "" FORCE)
set(GLAD_PROFILE "core" CACHE STRING "OpenGL profile")
set(GLAD_GENERATOR "c" CACHE STRING "Language to generate binding")

set(STB_IMAGE_DIR "${CMAKE_BINARY_DIR}/external/stb")

# Ha még nem létezik a fájl, a CMake letölti közvetlenül a GitHubról
if(NOT EXISTS "${STB_IMAGE_DIR}/stb_image.h")
    message(STATUS "stb_image.h letöltése a GitHubról...")
    file(DOWNLOAD 
        "raw.githubusercontent.com/nothings/stb/refs/heads/master/stb_image.h"
        "${STB_IMAGE_DIR}/stb_image.h"
        SHOW_PROGRESS
    )
endif()

if(NOT EXISTS "${STB_IMAGE_DIR}/stb_truetype.h")
    message(STATUS "stb_truetype.h letöltése a GitHubról...")
    file(DOWNLOAD 
        "https://raw.githubusercontent.com/nothings/stb/refs/heads/master/stb_truetype.h"
        "${STB_IMAGE_DIR}/stb_truetype.h"
        SHOW_PROGRESS
    )
endif()

 

FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG        v0.1.36 # A stabil v0 verzió kiválóan beépül a CMake-be
)
FetchContent_MakeAvailable(glad)

FetchContent_Declare(
	glfw
    GIT_REPOSITORY  https://github.com/glfw/glfw.git
    GIT_TAG   3.5.1
	)


FetchContent_MakeAvailable(glfw)


FetchContent_Declare(
      glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG   master
)

FetchContent_MakeAvailable(glm)


# Futtatható állomány (executable) létrehozása a forrásfájlokból
add_library(RenderHW2D 
    src/Render.cpp
	src/Shader.cpp
	src/Window.cpp
	src/Shader.h
	
	include/Render.h
	include/Window.h
    
)

target_include_directories(RenderHW2D PUBLIC ${STB_IMAGE_DIR})
target_include_directories(glad PUBLIC "${glad_SOURCE_DIR}/include")

target_link_libraries(RenderHW2D PUBLIC glad glfw glm)

target_include_directories(RenderHW2D PUBLIC include)

add_executable(Render2DTest test/main.cpp)


target_include_directories(RenderHW2D PUBLIC "${Interfaces_SOURCE_DIR}")

target_link_libraries(Render2DTest PUBLIC RenderHW2D)

# Fejlécfájlok mappájának hozzáadása a célponthoz (target)
#target_include_directories(my_app PRIVATE include)

find_package(OpenGL REQUIRED)
target_compile_definitions(RenderHW2D PRIVATE 
    ASSET_PATH="${CMAKE_SOURCE_DIR}/assets/"
)
