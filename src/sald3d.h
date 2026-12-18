// SALD's whole API: the core and 2D (sald.h) plus 3D (the sald3d library).
// The entity-component Scene is separate, as it pulls in EnTT: include
// Sald/Scene/Scene.h where it is used.
#pragma once
#include "sald.h"

// --- Light ---
#include "Sald/Light/Lights.h"

// --- Renderer3D ---
#include "Sald/Renderer/Material.h"
#include "Sald/Renderer/3D/Renderer3D.h"
#include "Sald/Renderer/3D/Mesh.h"
#include "Sald/Renderer/3D/Model.h"
#include "Sald/Skybox.h"

// --- Scene ---
#include "Sald/Scene/Camera.h"
#include "Sald/Scene/CameraController.h"
