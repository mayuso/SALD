// SALD's core and 2D API (the sald library). For 3D, link sald3d and include sald3d.h.
#pragma once

// --- Assets ---
#include "Sald/Assets/AssetHandle.h"
#include "Sald/Assets/AssetManager.h"

// --- Core ----
#include "Sald/Core/Application.h"
#include "Sald/Core/Core.h"
#include "Sald/Core/Game2D.h"
#include "Sald/Core/Input.h"
#include "Sald/Core/KeyCodes.h"
#include "Sald/Core/Layer.h"
#include "Sald/Core/LayerStack.h"
#include "Sald/Core/Log.h"
#include "Sald/Core/MouseCodes.h"
#include "Sald/Core/Run.h"
#include "Sald/Core/Window.h"

// --- Events ---
#include "Sald/Events/ApplicationEvent.h"
#include "Sald/Events/Event.h"
#include "Sald/Events/KeyEvent.h"
#include "Sald/Events/MouseEvent.h"

// --- Renderer ---
#include "Sald/Renderer/Texture.h"

// --- Renderer2D ---
#include "Sald/Renderer/2D/Draw.h"
#include "Sald/Renderer/2D/Font.h"
#include "Sald/Renderer/2D/Renderer2D.h"

// --- Scene ---
#include "Sald/Scene/OrthographicCamera.h"

// --- Utils ---
#include "Sald/Utils/Utils.h"
#include "Sald/Utils/TimeManager.h"
#include "Sald/Utils/Timer.h"
