#ifndef PROGRESSENGINE_SHADER_H
#define PROGRESSENGINE_SHADER_H

#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include <GL/glew.h>

namespace ProgressEngine {
    class Shader {
    public:
        Shader(const std::string &vertexPath, const std::string &fragmentPath);

        ~Shader();

        void Bind() const;

        void Unbind() const;

        // Uniform setters
        void SetBool(const std::string &name, bool value) const;

        void SetInt(const std::string &name, int value) const;

        void SetFloat(const std::string &name, float value) const;

        void SetFloat2(const std::string &name, float v0, float v1) const;

        void SetFloat3(const std::string &name, float v0, float v1, float v2) const;

        void SetFloat4(const std::string &name, float v0, float v1, float v2, float v3) const;

        void SetVec2(const std::string &name, const glm::vec2 &value) const;

        void SetVec3(const std::string &name, const glm::vec3 &value) const;

        void SetVec4(const std::string &name, const glm::vec4 &value) const;

        void SetMat3(const std::string &name, const glm::mat3 &value) const;

        void SetMat4(const std::string &name, const glm::mat4 &value) const;

        inline uint32_t GetRendererID() const { return m_RendererID; }

    private:
        std::string ReadFile(const std::string &filepath);

        void CheckCompileErrors(uint32_t shader, const std::string &type);

        uint32_t CompileShader(const std::string &source, uint32_t type);

        int GetUniformLocation(const std::string &name) const;

    private:
        uint32_t m_RendererID;
        mutable std::unordered_map<std::string, int> m_UniformLocationCache;
    };
} // namespace ProgressEngine

#endif // PROGRESSENGINE_SHADER_H
