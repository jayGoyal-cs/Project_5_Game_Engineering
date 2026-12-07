#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4      colDiffuse;   // Tint from the draw functions

// 1 until the bridges are crossed in order
uniform int notReady;

out vec4 finalColor;

void main()
{
    vec4 color = texture(texture0, fragTexCoord) * colDiffuse * fragColor;

    if (notReady == 1)
    {
        // Luminance greyscale
        float grey = 0.299 * color.r + 0.587 * color.g + 0.114 * color.b;

        // Mostly grey with a bit of colour left
        color.rgb = mix(color.rgb, vec3(grey), 0.8);
    }

    finalColor = color;
}
