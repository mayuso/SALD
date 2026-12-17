#include "saldpch.h"
#include "Sald/Renderer/3D/Mesh.h"

#include "Sald/Renderer/RenderCommand.h"

Sald::Mesh::Mesh(GLfloat *vertices, unsigned int *indices, unsigned int numOfVertices, unsigned int numberOfIndices, bool vertices_includes_uv)
{
    m_VAO = 0;
    m_VBO = 0;
    m_IBO = 0;
    m_IndexCount = 0;
    CreateMesh(vertices, indices, numOfVertices, numberOfIndices, vertices_includes_uv);
}

Sald::Mesh::~Mesh()
{
    ClearMesh();
}

void Sald::Mesh::RenderMesh() const
{
    RenderCommand::DrawIndexed(m_VAO, m_IndexCount, m_VertexCount);
}
