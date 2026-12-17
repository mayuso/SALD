#pragma once

#include "Sald/Core/Core.h"

#include <glad/glad.h>

namespace Sald
{
    class Mesh
    {
    public:
        SALD_API Mesh(GLfloat *vertices, unsigned int *indices, unsigned int numOfVertices, unsigned int numberOfIndices, bool vertices_includes_uv);
        SALD_API ~Mesh();

        // Owns GL objects
        Mesh(const Mesh &) = delete;
        Mesh &operator=(const Mesh &) = delete;

        SALD_API void ClearMesh();

    private:
        // Drawn by the renderers, with their shaders and state
        friend class Model;
        friend class Renderer2D;
        friend class Renderer3D;
        friend class Skybox;
        void RenderMesh() const;

        void CreateMesh(GLfloat *vertices, unsigned int *indices, unsigned int numOfVertices, unsigned int numberOfIndices, bool vertices_includes_uv);

        GLuint m_VAO, m_VBO, m_IBO;
        GLsizei m_IndexCount;
        unsigned int m_VertexCount = 0;
    };
}
