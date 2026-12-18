#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Core/Window.h"
#include "Sald/Core/KeyCodes.h"
#include "Sald/Core/MouseCodes.h"

#include <glm/glm.hpp>

namespace Sald
{
	class Input
	{
	public:

		// Held down right now
		SALD_API static bool IsKeyPressed(KeyCode key);
		// Went down since the last frame: true for one frame per press, even if
		// the key was released again before this frame
		SALD_API static bool WasKeyPressed(KeyCode key);
		// For actions that repeat while a key is held (moving a piece, a menu
		// cursor): true on the frame of the press, again once the key has been
		// held for delay seconds, then every interval seconds. At most once per
		// frame; does not depend on the OS key repeat settings.
		SALD_API static bool IsKeyRepeating(KeyCode key, float delay, float interval);
		SALD_API static bool IsMouseButtonPressed(MouseCode button);

		SALD_API static glm::vec2 GetMousePosition();
		SALD_API static float GetMouseX();
		SALD_API static float GetMouseY();

	private:
		friend class Application;
		// Key events, as they arrive
		static void OnKeyPressed(KeyCode key);
		static void OnKeyReleased(KeyCode key);
		// Before the layers update: the presses since the last call become this
		// frame's, and held keys age by deltaTime
		static void BeginFrame(float deltaTime);
	};
}