#include "saldpch.h"
#include "Platform/OpenGL/OpenGLQuadBuffer.h"

#include "Sald/Renderer/RenderCommand.h"

#include <vector>

Sald::OpenGLQuadBuffer::OpenGLQuadBuffer(uint32_t maxQuads)
    : m_MaxQuads(maxQuads)
{
    // The same two triangles for every quad, each starting 4 vertices later:
    // the diagonal runs from corner 3 (0,1) to corner 1 (1,0)
    std::vector<uint32_t> indices(static_cast<size_t>(maxQuads) * 6);
    for (uint32_t quad = 0; quad < maxQuads; ++quad)
    {
        const uint32_t first = quad * 4;
        const uint32_t pattern[6] = {3, 1, 0, 3, 2, 1};
        for (uint32_t i = 0; i < 6; ++i)
            indices[static_cast<size_t>(quad) * 6 + i] = first + pattern[i];
    }

    glGenVertexArrays(1, &m_VAO);
    glBindVertexArray(m_VAO);

    glGenBuffers(1, &m_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(QuadVertex)) * maxQuads * 4, nullptr, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &m_IBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(indices.size() * sizeof(uint32_t)), indices.data(), GL_STATIC_DRAW);

    const GLsizei stride = sizeof(QuadVertex);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void *>(offsetof(QuadVertex, Position)));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void *>(offsetof(QuadVertex, UV)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void *>(offsetof(QuadVertex, Tint)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void *>(offsetof(QuadVertex, TextureSlot)));
    glEnableVertexAttribArray(3);

    // Unbind the VAO first: it holds the element buffer binding
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

Sald::OpenGLQuadBuffer::~OpenGLQuadBuffer()
{
    glDeleteBuffers(1, &m_IBO);
    glDeleteBuffers(1, &m_VBO);
    glDeleteVertexArrays(1, &m_VAO);
}

void Sald::OpenGLQuadBuffer::Draw(const QuadVertex *vertices, uint32_t quadCount)
{
    if (quadCount == 0 || quadCount > m_MaxQuads)
        return;

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(sizeof(QuadVertex)) * quadCount * 4, vertices);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    RenderCommand::DrawIndexed(m_VAO, quadCount * 6, quadCount * 4);
}
