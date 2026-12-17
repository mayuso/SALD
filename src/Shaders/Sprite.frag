in vec2 TexCoords;
flat in vec4 Tint;
flat in int TexSlot;
out vec4 color;

// One sampler per texture slot of a batch; MAX_TEXTURE_SLOTS comes from
// ShaderLayout.h (fewer if the GPU has fewer texture units)
uniform sampler2D images[MAX_TEXTURE_SLOTS];

// GLSL 3.30 only allows constant sampler array indices, hence the switch
vec4 SampleSlot(int slot)
{
    switch (slot)
    {
    case 1:
#if MAX_TEXTURE_SLOTS > 1
        return texture(images[1], TexCoords);
#endif
    case 2:
#if MAX_TEXTURE_SLOTS > 2
        return texture(images[2], TexCoords);
#endif
    case 3:
#if MAX_TEXTURE_SLOTS > 3
        return texture(images[3], TexCoords);
#endif
    case 4:
#if MAX_TEXTURE_SLOTS > 4
        return texture(images[4], TexCoords);
#endif
    case 5:
#if MAX_TEXTURE_SLOTS > 5
        return texture(images[5], TexCoords);
#endif
    case 6:
#if MAX_TEXTURE_SLOTS > 6
        return texture(images[6], TexCoords);
#endif
    case 7:
#if MAX_TEXTURE_SLOTS > 7
        return texture(images[7], TexCoords);
#endif
    case 8:
#if MAX_TEXTURE_SLOTS > 8
        return texture(images[8], TexCoords);
#endif
    case 9:
#if MAX_TEXTURE_SLOTS > 9
        return texture(images[9], TexCoords);
#endif
    case 10:
#if MAX_TEXTURE_SLOTS > 10
        return texture(images[10], TexCoords);
#endif
    case 11:
#if MAX_TEXTURE_SLOTS > 11
        return texture(images[11], TexCoords);
#endif
    case 12:
#if MAX_TEXTURE_SLOTS > 12
        return texture(images[12], TexCoords);
#endif
    case 13:
#if MAX_TEXTURE_SLOTS > 13
        return texture(images[13], TexCoords);
#endif
    case 14:
#if MAX_TEXTURE_SLOTS > 14
        return texture(images[14], TexCoords);
#endif
    case 15:
#if MAX_TEXTURE_SLOTS > 15
        return texture(images[15], TexCoords);
#endif
    default:
        return texture(images[0], TexCoords);
    }
}

void main()
{
    color = Tint * SampleSlot(TexSlot);
}
