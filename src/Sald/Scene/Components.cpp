#include "saldpch.h"
#include "Sald/Scene/Components.h"

#include <glm/gtc/matrix_transform.hpp>

glm::mat4 Sald::Transform::GetMatrix() const
{
    if (Matrix)
        return *Matrix;

    // Rotations of 0 are skipped so a plain translate * scale gives exactly
    // the matrix glm::translate and glm::scale give
    glm::mat4 matrix = glm::translate(glm::mat4(1.0f), Translation);
    if (Rotation.y != 0.0f)
        matrix = glm::rotate(matrix, glm::radians(Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    if (Rotation.x != 0.0f)
        matrix = glm::rotate(matrix, glm::radians(Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    if (Rotation.z != 0.0f)
        matrix = glm::rotate(matrix, glm::radians(Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    if (Scale != glm::vec3(1.0f))
        matrix = glm::scale(matrix, Scale);
    return matrix;
}
