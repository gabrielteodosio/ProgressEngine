cmake_minimum_required(VERSION 3.20)
project(ProgressEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configurar paths do MSYS2
if (WIN32)
    set(ENV{PKG_CONFIG_PATH} "C:/msys64/mingw64/lib/pkgconfig;C:/msys64/mingw64/share/pkgconfig;$ENV{PKG_CONFIG_PATH}")
    set(ENV{PATH} "C:/msys64/mingw64/bin;$ENV{PATH}")
endif ()

# Encontrar pkg-config
find_package(PkgConfig REQUIRED)

# Bibliotecas com pkg-config
pkg_check_modules(GLFW REQUIRED glfw3)
pkg_check_modules(GLEW REQUIRED glew)
pkg_check_modules(ASSIMP REQUIRED assimp)
pkg_check_modules(OpenAL REQUIRED openal)

# Lua - tentar diferentes nomes
pkg_check_modules(LUA lua5.3)
if (NOT LUA_FOUND)
    pkg_check_modules(LUA lua5.4)
endif ()
if (NOT LUA_FOUND)
    pkg_check_modules(LUA lua-5.3)
endif ()
if (NOT LUA_FOUND)
    pkg_check_modules(LUA lua53)
endif ()
if (NOT LUA_FOUND)
    message(STATUS "Lua não encontrado via pkg-config, buscando manualmente...")
    find_path(LUA_INCLUDE_DIR
            NAMES lua.hpp lua.h
            PATHS "C:/msys64/mingw64/include"
    )
    find_library(LUA_LIBRARY
            NAMES lua lua5.3 lua53 lua-5.3 liblua liblua5.3
            PATHS "C:/msys64/mingw64/lib"
    )
    if (LUA_INCLUDE_DIR AND LUA_LIBRARY)
        set(LUA_INCLUDE_DIRS ${LUA_INCLUDE_DIR})
        set(LUA_LIBRARIES ${LUA_LIBRARY})
        set(LUA_FOUND TRUE)
        message(STATUS "Lua encontrado manualmente: ${LUA_LIBRARY}")
    else ()
        message(FATAL_ERROR "Lua não encontrado!")
    endif ()
endif ()

# GLM - header-only
find_path(GLM_INCLUDE_DIR
        NAMES glm/glm.hpp
        PATHS
        "C:/msys64/mingw64/include"
        "C:/msys64/usr/include"
        "/mingw64/include"
        "/usr/include"
)

if (NOT GLM_INCLUDE_DIR)
    message(FATAL_ERROR "GLM não encontrado! Instale com: pacman -S mingw-w64-x86_64-glm")
endif ()

message(STATUS "GLM encontrado em: ${GLM_INCLUDE_DIR}")

# stb_image
include_directories(external)

# Incluir todos os diretórios
include_directories(
        ${GLFW_INCLUDE_DIRS}
        ${GLEW_INCLUDE_DIRS}
        ${GLM_INCLUDE_DIR}
        ${ASSIMP_INCLUDE_DIRS}
        ${OpenAL_INCLUDE_DIRS}
        ${LUA_INCLUDE_DIRS}
        include # Para encontrar os cabeçalhos do motor
)

# Diretórios de bibliotecas
link_directories(
        ${GLFW_LIBRARY_DIRS}
        ${GLEW_LIBRARY_DIRS}
        ${ASSIMP_LIBRARY_DIRS}
        ${OpenAL_LIBRARY_DIRS}
        ${LUA_LIBRARY_DIRS}
)

# Arquivos fonte
file(GLOB_RECURSE SRC_FILES "src/*.cpp")

add_executable(
        ${PROJECT_NAME}
        ${SRC_FILES}
)

# Para Windows, definir GLEW_STATIC
target_compile_definitions(${PROJECT_NAME} PRIVATE GLEW_STATIC)

target_link_libraries(${PROJECT_NAME}
        ${GLFW_LIBRARIES}
        ${GLEW_LIBRARIES}
        ${ASSIMP_LIBRARIES}
        ${OpenAL_LIBRARIES}
        ${LUA_LIBRARIES}
        opengl32
        m
)

# Copiar assets para a pasta de build
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets)

# Criar pasta de shaders no build
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/src/Renderer/shaders $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders
)