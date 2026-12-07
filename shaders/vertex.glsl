#version 330

// What raylib sends in for each corner
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;      // Colour of shapes like DrawRectangle

uniform mat4 mvp;

// Sent to the fragment shader
out vec2 fragTexCoord;
out vec4 fragColor;

void main()
{
    fragTexCoord = vertexTexCoord;
    fragColor    = vertexColor;
    gl_Position  = mvp * vec4(vertexPosition, 1.0);
}
