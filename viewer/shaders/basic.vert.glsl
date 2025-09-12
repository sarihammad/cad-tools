#version 330 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aTangent;
layout (location = 3) in vec2 aTexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat4 uMVP;

out vec3 FragPos;
out vec3 Normal;
out vec3 Tangent;
out vec2 TexCoord;

void main()
{
    // Use MVP matrix if provided, otherwise compute it
    mat4 mvp = uMVP;
    if (mvp == mat4(0.0)) {
        mvp = uProjection * uView * uModel;
    }
    
    FragPos = vec3(uModel * vec4(aPosition, 1.0));
    Normal = mat3(transpose(inverse(uModel))) * aNormal;
    Tangent = mat3(uModel) * aTangent;
    TexCoord = aTexCoord;
    
    gl_Position = mvp * vec4(aPosition, 1.0);
}
