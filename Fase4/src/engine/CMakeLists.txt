cmake_minimum_required(VERSION 3.5)

# Nome do Projeto
project(engine)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# Forçar o uso do GLVND (em sistemas que o suportem)
set(OpenGL_GL_PREFERENCE GLVND)

# Lista de ficheiros fonte
set(SOURCES
    engine.cpp
    config.cpp
    new_translation_rotation.cpp
    camera.cpp
    input.cpp
    model.cpp
    render.cpp
)

# Cria o executável
add_executable(${PROJECT_NAME} ${SOURCES})

# Incluir headers do diretório atual
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Encontrar OpenGL
find_package(OpenGL REQUIRED)
if(NOT OPENGL_FOUND)
    message(FATAL_ERROR "OpenGL não encontrado!")
endif()

# Encontrar GLUT
find_package(GLUT REQUIRED)
if(NOT GLUT_FOUND)
    message(FATAL_ERROR "GLUT não encontrado!")
endif()

# Incluir e ligar bibliotecas
include_directories(${OpenGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS})
link_directories(${OpenGL_LIBRARY_DIRS} ${GLUT_LIBRARY_DIRS})

# Configuração específica para cada sistema operativo
if(WIN32)
    message(STATUS "Toolkits_DIR definido como: ${TOOLKITS_FOLDER}")
    set(TOOLKITS_FOLDER "" CACHE PATH "Caminho para a pasta dos Toolkits")

    if (NOT EXISTS "${TOOLKITS_FOLDER}/glut/GL/glut.h" OR NOT EXISTS "${TOOLKITS_FOLDER}/glut/glut32.lib")
        message(FATAL_ERROR "GLUT não encontrado no TOOLKITS_FOLDER")
    endif()

    if (NOT EXISTS "${TOOLKITS_FOLDER}/glew/GL/glew.h" OR NOT EXISTS "${TOOLKITS_FOLDER}/glew/glew32.lib")
        message(FATAL_ERROR "GLEW não encontrado no TOOLKITS_FOLDER")
    endif()

    include_directories(${TOOLKITS_FOLDER}/glut ${TOOLKITS_FOLDER}/glew)
    target_link_libraries(${PROJECT_NAME}
        ${OPENGL_LIBRARIES}
        ${TOOLKITS_FOLDER}/glut/glut32.lib
        ${TOOLKITS_FOLDER}/glew/glew32.lib
    )

    # Copiar DLLs para a pasta de build
    if (EXISTS "${TOOLKITS_FOLDER}/glut/glut32.dll" AND EXISTS "${TOOLKITS_FOLDER}/glew/glew32.dll")
        file(COPY ${TOOLKITS_FOLDER}/glut/glut32.dll DESTINATION ${CMAKE_BINARY_DIR})
        file(COPY ${TOOLKITS_FOLDER}/glew/glew32.dll DESTINATION ${CMAKE_BINARY_DIR})
    endif()

else() # Linux e macOS

    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-deprecated")

    find_package(GLEW REQUIRED)
    find_package(DevIL REQUIRED)

    include_directories(${GLEW_INCLUDE_DIRS} ${DevIL_INCLUDE_DIRS})
    link_directories(${GLEW_LIBRARY_DIRS} ${DevIL_LIBRARY_DIRS})

    target_link_libraries(${PROJECT_NAME}
        ${OPENGL_LIBRARIES}
        ${GLUT_LIBRARIES}
        ${GLEW_LIBRARIES}
        IL
        ILU
        ILUT
    )

endif()
