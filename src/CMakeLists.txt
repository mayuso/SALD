# Core and 2D. 3D is in sald3d, below.
add_library(sald)

target_precompile_headers(${PROJECT_NAME} PRIVATE saldpch.h)

# PUBLIC so projects linking sald also compile its headers as C++20
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

target_sources(sald
    PRIVATE
    Platform/OpenGL/OpenGLRendererAPI.cpp
    Platform/OpenGL/OpenGLContext.cpp
    Platform/OpenGL/OpenGLQuadBuffer.cpp
    Platform/OpenGL/OpenGLShader.cpp
    Platform/OpenGL/OpenGLTexture.cpp
    Platform/OpenGL/OpenGLUniformBuffer.cpp

    Sald/Renderer/RendererAPI.cpp

    Sald/Assets/AssetManager.cpp
    Sald/Assets/ExecutableFolder.cpp

    Sald/Core/Application.cpp
    Sald/Core/ApplicationOptions.cpp
    Sald/Core/Game2D.cpp
    Sald/Core/Input.cpp
    Sald/Core/Layer.cpp
    Sald/Core/LayerStack.cpp
    Sald/Core/Log.cpp
    Sald/Core/Window.cpp

    Sald/Renderer/GraphicsContext.cpp
    Sald/Renderer/RenderCommand.cpp
    Sald/Renderer/QuadBuffer.cpp
    Sald/Renderer/Renderer.cpp
    Sald/Renderer/Shader.cpp
    Sald/Renderer/ShaderData.cpp
    Sald/Renderer/ShaderLibrary.cpp
    Sald/Renderer/Texture.cpp
    Sald/Renderer/UniformBuffer.cpp

    Sald/Renderer/2D/Draw.cpp
    Sald/Renderer/2D/Font.cpp
    Sald/Renderer/2D/Renderer2D.cpp

    Sald/Scene/OrthographicCamera.cpp

    Sald/Utils/Screenshot.cpp
    Sald/Utils/Utils.cpp
    Sald/Utils/TimeManager.cpp
    Sald/Utils/Timer.cpp
)

# Engine shaders (src/Shaders) are compiled into the library as byte arrays,
# regenerated whenever a shader file changes
file(GLOB SALD_SHADER_FILES CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/Shaders/*)
set(SALD_EMBEDDED_SHADERS ${CMAKE_CURRENT_BINARY_DIR}/generated/EmbeddedShaders.cpp)
add_custom_command(
    OUTPUT ${SALD_EMBEDDED_SHADERS}
    COMMAND ${CMAKE_COMMAND}
        -DSHADER_DIR=${CMAKE_CURRENT_LIST_DIR}/Shaders
        -DOUTPUT=${SALD_EMBEDDED_SHADERS}
        -P ${PROJECT_SOURCE_DIR}/cmake/EmbedShaders.cmake
    DEPENDS ${SALD_SHADER_FILES} ${PROJECT_SOURCE_DIR}/cmake/EmbedShaders.cmake
    COMMENT "Embedding SALD shaders"
    VERBATIM
)
target_sources(sald PRIVATE ${SALD_EMBEDDED_SHADERS})

target_include_directories(sald
    PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/../vendor/glfw/include
    ${CMAKE_CURRENT_LIST_DIR}/../vendor/glad/include
    ${CMAKE_CURRENT_LIST_DIR}/../vendor/glm
    ${CMAKE_CURRENT_LIST_DIR}/../vendor/stb
    ${CMAKE_CURRENT_LIST_DIR}/../vendor/spdlog/include
)

target_link_libraries(${PROJECT_NAME} PUBLIC glad glfw glm spdlog)

# Debug-only engine features (F5 asset reload). Not NDEBUG: UNIX Release flags
# above replace CMake's defaults, -DNDEBUG included
target_compile_definitions(${PROJECT_NAME} PRIVATE $<$<CONFIG:Debug>:SALD_DEBUG>)

# SALD_API marks symbols as dllexport/dllimport, which only applies to a shared
# build. For a static library it must expand to nothing, otherwise consumers
# get LNK4217/LNK4286 warnings.
if(NOT BUILD_SHARED_LIBS)
    target_compile_definitions(${PROJECT_NAME} PUBLIC SALD_API=)
endif()

# 3D renderer, models (assimp) and the entity-component Scene (EnTT). Uses sald,
# which must never use it back. The engine shaders, 3D ones included, stay in sald.
if(SALD_BUILD_3D)
    add_library(sald3d
        Platform/OpenGL/OpenGLMesh.cpp
        Platform/OpenGL/OpenGLShadowMap.cpp
        Platform/OpenGL/OpenGLSkybox.cpp

        Sald/Assets/AssetManager3D.cpp

        Sald/Light/Lighting.cpp
        Sald/Light/OmniShadowMap.cpp
        Sald/Light/ShadowMap.cpp

        Sald/Renderer/3D/Mesh.cpp
        Sald/Renderer/3D/Model.cpp
        Sald/Renderer/3D/Renderer3D.cpp

        Sald/Scene/Camera.cpp
        Sald/Scene/CameraController.cpp
        Sald/Scene/Components.cpp
        Sald/Scene/Scene.cpp
        Sald/Scene/SceneSystems.cpp

        Sald/Skybox.cpp
    )
    target_precompile_headers(sald3d PRIVATE saldpch.h)
    target_link_libraries(sald3d PUBLIC sald assimp EnTT::EnTT)

    # In another project, only built if something links it
    if(NOT PROJECT_IS_TOP_LEVEL)
        set_target_properties(sald3d PROPERTIES EXCLUDE_FROM_ALL ON)
    endif()
endif()
