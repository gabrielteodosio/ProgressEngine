#version 330 core

in vec2 v_TexCoord;
in vec3 v_Normal;
in vec3 v_FragPos;

uniform sampler2D u_Texture;
uniform vec3 u_LightPos;
uniform vec3 u_LightColor;
uniform vec3 u_ViewPos;
uniform bool u_UseTexture;
uniform vec4 u_Color;

out vec4 FragColor;

void main() {
    vec4 objectColor = u_UseTexture ? texture(u_Texture, v_TexCoord) : u_Color;

    // Iluminação básica (estilo PS1 - Gouraud simplificado)
    vec3 norm = normalize(v_Normal);
    vec3 lightDir = normalize(u_LightPos - v_FragPos);

    // Ambiental
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * u_LightColor;

    // Difusa
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * u_LightColor;

    // Especular (opcional - PS1 não tinha)
    float specularStrength = 0.2;
    vec3 viewDir = normalize(u_ViewPos - v_FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 8);
    vec3 specular = specularStrength * spec * u_LightColor;

    vec3 result = (ambient + diffuse + specular) * objectColor.rgb;
    FragColor = vec4(result, objectColor.a);
}
