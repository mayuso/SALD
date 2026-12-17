layout (location = 0) in vec2 pos;
layout (location = 1) in vec2 tex;
layout (location = 2) in vec4 tint;
layout (location = 3) in float slot;

out vec2 TexCoords;
// Constant over a quad: flat, so no interpolation rounding
flat out vec4 Tint;
flat out int TexSlot;

#include "CameraBlock.glsl"

void main()
{
    TexCoords = tex;
    Tint = tint;
    TexSlot = int(slot + 0.5);
    gl_Position = projection * vec4(pos, 0.0, 1.0);
}
