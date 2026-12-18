cmake_minimum_required(VERSION 4.2)
project(sald VERSION 0.0.3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(UNIX)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -fPIC")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -fPIC")
    set(CMAKE_CXX_FLAGS_DEBUG "-g")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3")
endif()

# 3D is a library of its own, sald3d. A 2D project links only sald, and can set
# this OFF before add_subdirectory to skip configuring (and needing) assimp and EnTT.
option(SALD_BUILD_3D "Build sald3d: Renderer3D, models and the Scene" ON)

add_subdirectory(vendor/glad EXCLUDE_FROM_ALL)
add_subdirectory(vendor/glfw EXCLUDE_FROM_ALL)
add_subdirectory(vendor/glm EXCLUDE_FROM_ALL)
add_subdirectory(vendor/spdlog EXCLUDE_FROM_ALL)

if(SALD_BUILD_3D)
    # Header-only; used by the optional Scene layer (Sald/Scene/Scene.h)
    add_subdirectory(vendor/entt EXCLUDE_FROM_ALL)

    set(ASSIMP_BUILD_STATIC_LIB ON CACHE BOOL "Build library as static (.a)")
    set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "Build supplementary tools")
    set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "Build tests")
    add_subdirectory(vendor/assimp EXCLUDE_FROM_ALL)
endif()

add_subdirectory(src)

# Only when SALD is built on its own: a project that pulls it in with
# add_subdirectory installs its own files, not SALD's headers and library
if(PROJECT_IS_TOP_LEVEL)
    # `cmake --install` goes to install/ unless a prefix is given (--prefix <dir>)
    if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
        set(CMAKE_INSTALL_PREFIX "${PROJECT_SOURCE_DIR}/install" CACHE PATH "Install directory" FORCE)
    endif()

    install(FILES src/sald.h src/saldpch.h
        DESTINATION include
    )

    install(DIRECTORY src/Sald
        DESTINATION include
        FILES_MATCHING PATTERN "*.h"
    )

    install(TARGETS ${PROJECT_NAME}
        DESTINATION lib
    )

    if(SALD_BUILD_3D)
        install(FILES src/sald3d.h
            DESTINATION include
        )
        install(TARGETS sald3d
            DESTINATION lib
        )
        install(DIRECTORY vendor/entt/src/entt
            DESTINATION include
            FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
        )
    endif()

    # Everything else a project needs to build against the installed SALD: the
    # dependency headers that SALD's headers include, and the dependency static
    # libraries (sald links them PUBLIC). The release workflow zips this.
    install(DIRECTORY vendor/glad/include/glad vendor/glad/include/KHR vendor/glfw/include/GLFW
        DESTINATION include
    )

    install(DIRECTORY vendor/glm/glm vendor/spdlog/include/spdlog
        DESTINATION include
        FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp" PATTERN "*.inl"
    )

    install(FILES vendor/stb/stb_image.h
        DESTINATION include
    )

    set(SALD_DEPENDENCY_LIBRARIES glad glfw glm spdlog)
    if(SALD_BUILD_3D)
        list(APPEND SALD_DEPENDENCY_LIBRARIES assimp)
    endif()
    # assimp builds its own zlib on Windows and uses the system's elsewhere
    if(TARGET zlibstatic)
        list(APPEND SALD_DEPENDENCY_LIBRARIES zlibstatic)
    endif()

    install(TARGETS ${SALD_DEPENDENCY_LIBRARIES}
        ARCHIVE DESTINATION lib
    )
endif()
