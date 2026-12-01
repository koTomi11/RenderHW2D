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

# 3. Letöltés és a könyvtár CMake célpontjainak elérhetővé tétele
FetchContent_MakeAvailable(Interfaces)

# Futtatható állomány (executable) létrehozása a forrásfájlokból
add_library(RenderHW2D 
    src/Render.cpp
	src/Shader.cpp
	src/Window.cpp
	
	include/Render.h
	include/Shader.h
	include/Window.h
    
)

target_include_directories(RenderHW2D PUBLIC include)

add_executable(Render2DTest test/main.cpp)

target_link_libraries(RenderHW2D PUBLIC Interfaces)
target_link_libraries(Render2DTest PUBLIC RenderHW2D)

# Fejlécfájlok mappájának hozzáadása a célponthoz (target)
#target_include_directories(my_app PRIVATE include)