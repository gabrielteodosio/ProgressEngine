#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec3 aNormal;

uniform mat4 u_Model;
uniform mat4 u_View;
uniform mat4 u_Projection;

out vec2 v_TexCoord;
out vec3 v_Normal;
out vec3 v_FragPos;

void main() {
    v_FragPos = vec3(u_Model * vec4(aPos, 1.0));
    v_TexCoord = aTexCoord;
    v_Normal = mat3(transpose(inverse(u_Model))) * aNormal;

    gl_Position = u_Projection * u_View * vec4(v_FragPos, 1.0);
}
