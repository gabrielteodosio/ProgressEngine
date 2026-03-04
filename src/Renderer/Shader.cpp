#include "Renderer/Shader.h"
#include <iostream>
#include <fstream>

namespace ProgressEngine {
    Shader::Shader(const std::string &vertexPath, const std::string &fragmentPath) {
        std::cout << "Carregando shaders: " << vertexPath << ", " << fragmentPath << std::endl;

        // Ler arquivos
        std::string vertexSource = ReadFile(vertexPath);
        std::string fragmentSource = ReadFile(fragmentPath);

        // Compilar
        uint32_t vertexShader = CompileShader(vertexSource, GL_VERTEX_SHADER);
        uint32_t fragmentShader = CompileShader(fragmentSource, GL_FRAGMENT_SHADER);

        // Linkar programa
        m_RendererID = glCreateProgram();
        glAttachShader(m_RendererID, vertexShader);
        glAttachShader(m_RendererID, fragmentShader);
        glLinkProgram(m_RendererID);

        // Verificar erros de linking
        CheckCompileErrors(m_RendererID, "PROGRAM");

        // Limpar shaders
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        std::cout << "Shader compilado com sucesso! ID: " << m_RendererID << std::endl;
    }

    Shader::~Shader() {
        glDeleteProgram(m_RendererID);
    }

    void Shader::Bind() const {
        glUseProgram(m_RendererID);
    }

    void Shader::Unbind() const {
        glUseProgram(0);
    }

    std::string Shader::ReadFile(const std::string &filepath) {
        std::string result;
        std::ifstream file(filepath, std::ios::in | std::ios::binary);

        if (!file.is_open()) {
            std::cerr << "ERRO: Não foi possível abrir arquivo: " << filepath << std::endl;
            return "";
        }

        file.seekg(0, std::ios::end);
        result.resize(file.tellg());
        file.seekg(0, std::ios::beg);
        file.read(&result[0], result.size());
        file.close();

        return result;
    }

    uint32_t Shader::CompileShader(const std::string &source, uint32_t type) {
        uint32_t shader = glCreateShader(type);
        const char *src = source.c_str();
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);

        CheckCompileErrors(shader, type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT");

        return shader;
    }

    void Shader::CheckCompileErrors(uint32_t shader, const std::string &type) {
        GLint success;
        GLchar infoLog[1024];

        if (type != "PROGRAM") {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
                std::cerr << "Erro de compilação do shader [" << type << "]:\n" << infoLog << std::endl;
            }
        } else {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(shader, 1024, nullptr, infoLog);
                std::cerr << "Erro de linking do programa:\n" << infoLog << std::endl;
            }
        }
    }

    int Shader::GetUniformLocation(const std::string &name) const {
        auto it = m_UniformLocationCache.find(name);
        if (it != m_UniformLocationCache.end()) {
            return it->second;
        }

        int location = glGetUniformLocation(m_RendererID, name.c_str());
        m_UniformLocationCache[name] = location;

        if (location == -1) {
            std::cerr << "AVISO: Uniform '" << name << "' não encontrado ou não utilizado!" << std::endl;
        }

        return location;
    }

    void Shader::SetBool(const std::string &name, bool value) const {
        glUniform1i(GetUniformLocation(name), (int) value);
    }

    void Shader::SetInt(const std::string &name, int value) const {
        glUniform1i(GetUniformLocation(name), value);
    }

    void Shader::SetFloat(const std::string &name, float value) const {
        glUniform1f(GetUniformLocation(name), value);
    }

    void Shader::SetFloat2(const std::string &name, float v0, float v1) const {
        glUniform2f(GetUniformLocation(name), v0, v1);
    }

    void Shader::SetFloat3(const std::string &name, float v0, float v1, float v2) const {
        glUniform3f(GetUniformLocation(name), v0, v1, v2);
    }

    void Shader::SetFloat4(const std::string &name, float v0, float v1, float v2, float v3) const {
        glUniform4f(GetUniformLocation(name), v0, v1, v2, v3);
    }

    void Shader::SetVec2(const std::string &name, const glm::vec2 &value) const {
        glUniform2f(GetUniformLocation(name), value.x, value.y);
    }

    void Shader::SetVec3(const std::string &name, const glm::vec3 &value) const {
        glUniform3f(GetUniformLocation(name), value.x, value.y, value.z);
    }

    void Shader::SetVec4(const std::string &name, const glm::vec4 &value) const {
        glUniform4f(GetUniformLocation(name), value.x, value.y, value.z, value.w);
    }

    void Shader::SetMat3(const std::string &name, const glm::mat3 &value) const {
        glUniformMatrix3fv(GetUniformLocation(name), 1, GL_FALSE, &value[0][0]);
    }

    void Shader::SetMat4(const std::string &name, const glm::mat4 &value) const {
        glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, &value[0][0]);
    }
} // namespace ProgressEngine
