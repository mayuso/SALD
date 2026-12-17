#include "saldpch.h"
#include "Sald/Renderer/Shader.h"

#include "Sald/Core/Log.h"

// The OpenGL calls of Shader are in Platform/OpenGL/OpenGLShader.cpp

Sald::Shader::Shader() : m_RendererID(0) {}

Sald::Shader::~Shader() {}

void Sald::Shader::CreateFromSource(const std::string &vertexSource,
                                    const std::string &geometrySource,
                                    const std::string &fragmentSource) {
  CompileShader(vertexSource.c_str(),
                geometrySource.empty() ? nullptr : geometrySource.c_str(),
                fragmentSource.c_str());
}
