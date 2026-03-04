#include "Renderer/Texture.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <glm/glm.hpp>

// Definir implementação do stb_image apenas uma vez
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

namespace ProgressEngine {

    // ========== Texture ==========

    Texture::Texture(const std::string& path, const TextureSpecification& spec) {
        m_Path = path;
        LoadFromFile(path, spec);
        std::cout << "✓ Texture loaded: " << path << " (" << m_Width << "x" << m_Height << ", " << m_Channels << " channels)\n";
    }

    Texture::Texture(int width, int height, GLenum internalFormat, GLenum format) {
        CreateEmpty(width, height, internalFormat, format);
        std::cout << "✓ Empty texture created: " << width << "x" << height << "\n";
    }

    Texture::~Texture() {
        if (m_RendererID) {
            glDeleteTextures(1, &m_RendererID);
            std::cout << "Texture destroyed: " << m_Path << "\n";
        }
    }

    Texture::Texture(Texture&& other) noexcept
        : m_RendererID(other.m_RendererID)
        , m_Path(std::move(other.m_Path))
        , m_Width(other.m_Width)
        , m_Height(other.m_Height)
        , m_Channels(other.m_Channels)
        , m_InternalFormat(other.m_InternalFormat)
        , m_DataFormat(other.m_DataFormat) {
        other.m_RendererID = 0;
    }

    Texture& Texture::operator=(Texture&& other) noexcept {
        if (this != &other) {
            if (m_RendererID) glDeleteTextures(1, &m_RendererID);

            m_RendererID = other.m_RendererID;
            m_Path = std::move(other.m_Path);
            m_Width = other.m_Width;
            m_Height = other.m_Height;
            m_Channels = other.m_Channels;
            m_InternalFormat = other.m_InternalFormat;
            m_DataFormat = other.m_DataFormat;

            other.m_RendererID = 0;
        }
        return *this;
    }

    void Texture::Bind(unsigned int slot) const {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, m_RendererID);
    }

    void Texture::Unbind() const {
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Texture::SetMinFilter(GLint filter) {
        Bind();
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    }

    void Texture::SetMagFilter(GLint filter) {
        Bind();
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    }

    void Texture::SetWrap(GLint wrapS, GLint wrapT) {
        Bind();
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapT);
    }

    bool Texture::SaveToFile(const std::string& path) {
        // Função simples para salvar textura (formato PPM)
        std::vector<unsigned char> pixels(m_Width * m_Height * 3);

        Bind();
        glGetTexImage(GL_TEXTURE_2D, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

        std::ofstream file(path, std::ios::binary);
        if (!file) return false;

        file << "P6\n" << m_Width << " " << m_Height << "\n255\n";
        file.write(reinterpret_cast<char*>(pixels.data()), pixels.size());

        return true;
    }

    void Texture::SetData(void* data, int width, int height) {
        if (width != m_Width || height != m_Height) {
            m_Width = width;
            m_Height = height;
            glDeleteTextures(1, &m_RendererID);
            glGenTextures(1, &m_RendererID);
        }

        Bind();
        glTexImage2D(GL_TEXTURE_2D, 0, m_InternalFormat, m_Width, m_Height, 0, m_DataFormat, GL_UNSIGNED_BYTE, data);
    }

    void Texture::LoadFromFile(const std::string& path, const TextureSpecification& spec) {
        stbi_set_flip_vertically_on_load(spec.flipVertically);

        unsigned char* data = stbi_load(path.c_str(), &m_Width, &m_Height, &m_Channels, 0);

        if (!data) {
            std::cerr << "❌ Failed to load texture: " << path << std::endl;
            std::cerr << "   Reason: " << stbi_failure_reason() << std::endl;

            // Criar textura de erro (magenta/preta)
            CreateEmpty(16, 16, GL_RGB, GL_RGB);
            std::vector<unsigned char> errorData(16 * 16 * 3);
            for (int i = 0; i < 16 * 16; i++) {
                int x = i % 16;
                int y = i / 16;
                if ((x < 8 && y < 8) || (x >= 8 && y >= 8)) {
                    errorData[i*3] = 255;     // Magenta
                    errorData[i*3+1] = 0;
                    errorData[i*3+2] = 255;
                } else {
                    errorData[i*3] = 0;        // Preto
                    errorData[i*3+1] = 0;
                    errorData[i*3+2] = 0;
                }
            }
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 16, 16, 0, GL_RGB, GL_UNSIGNED_BYTE, errorData.data());
            return;
        }

        // Determinar formato com base nos canais
        switch (m_Channels) {
            case 1:
                m_InternalFormat = GL_RED;
                m_DataFormat = GL_RED;
                break;
            case 2:
                m_InternalFormat = GL_RG;
                m_DataFormat = GL_RG;
                break;
            case 3:
                m_InternalFormat = spec.sRGB ? GL_SRGB : GL_RGB;
                m_DataFormat = GL_RGB;
                break;
            case 4:
                m_InternalFormat = spec.sRGB ? GL_SRGB_ALPHA : GL_RGBA;
                m_DataFormat = GL_RGBA;
                break;
        }

        // Criar textura OpenGL
        glGenTextures(1, &m_RendererID);
        Bind();

        glTexImage2D(GL_TEXTURE_2D, 0, m_InternalFormat, m_Width, m_Height, 0, m_DataFormat, GL_UNSIGNED_BYTE, data);

        if (spec.generateMipmaps) {
            glGenerateMipmap(GL_TEXTURE_2D);
        }

        // Configurar parâmetros
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, spec.minFilter);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, spec.magFilter);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, spec.wrapS);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, spec.wrapT);

        // Liberar memória da imagem
        stbi_image_free(data);
    }

    void Texture::CreateEmpty(int width, int height, GLenum internalFormat, GLenum format) {
        m_Width = width;
        m_Height = height;
        m_InternalFormat = internalFormat;
        m_DataFormat = format;
        m_Channels = (format == GL_RGBA) ? 4 : (format == GL_RGB) ? 3 : (format == GL_RG) ? 2 : 1;

        glGenTextures(1, &m_RendererID);
        Bind();

        glTexImage2D(GL_TEXTURE_2D, 0, m_InternalFormat, m_Width, m_Height, 0, m_DataFormat, GL_UNSIGNED_BYTE, nullptr);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    }

    // ========== TextureManager ==========

    std::shared_ptr<Texture> TextureManager::LoadTexture(const std::string& path, const TextureSpecification& spec) {
        std::lock_guard<std::mutex> lock(m_Mutex);

        // Verificar se já existe no cache
        auto it = m_TextureCache.find(path);
        if (it != m_TextureCache.end()) {
            if (auto texture = it->second.lock()) {
                std::cout << "Texture cache hit: " << path << "\n";
                return texture;
            }
        }

        // Carregar nova textura
        auto texture = std::make_shared<Texture>(path, spec);
        m_TextureCache[path] = texture;

        return texture;
    }

    std::shared_ptr<Texture> TextureManager::CreateTexture(int width, int height, GLenum internalFormat, GLenum format) {
        return std::make_shared<Texture>(width, height, internalFormat, format);
    }

    void TextureManager::UnloadTexture(const std::string& path) {
        std::lock_guard<std::mutex> lock(m_Mutex);
        m_TextureCache.erase(path);
    }

    void TextureManager::Clear() {
        std::lock_guard<std::mutex> lock(m_Mutex);
        m_TextureCache.clear();
    }

    void TextureManager::GetStats(int& count, size_t& memoryUsage) const {
        count = 0;
        memoryUsage = 0;

        for (const auto& [path, weakTex] : m_TextureCache) {
            if (auto tex = weakTex.lock()) {
                count++;
                memoryUsage += tex->GetWidth() * tex->GetHeight() * tex->GetChannels();
            }
        }
    }

    // ========== TextureUtils ==========

    std::shared_ptr<Texture> TextureUtils::CreateCheckerboard(int size, int squares) {
        int squareSize = size / squares;
        std::vector<unsigned char> data(size * size * 3);

        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                int squareX = x / squareSize;
                int squareY = y / squareSize;
                bool isWhite = (squareX + squareY) % 2 == 0;

                int index = (y * size + x) * 3;
                data[index] = isWhite ? 255 : 0;
                data[index + 1] = isWhite ? 255 : 0;
                data[index + 2] = isWhite ? 255 : 0;
            }
        }

        auto texture = std::make_shared<Texture>(size, size, GL_RGB, GL_RGB);
        texture->SetData(data.data(), size, size);

        return texture;
    }

    std::shared_ptr<Texture> TextureUtils::CreateColorTexture(int width, int height, const glm::vec4& color) {
        std::vector<unsigned char> data(width * height * 4);

        for (int i = 0; i < width * height; i++) {
            data[i*4] = static_cast<unsigned char>(color.r * 255);
            data[i*4+1] = static_cast<unsigned char>(color.g * 255);
            data[i*4+2] = static_cast<unsigned char>(color.b * 255);
            data[i*4+3] = static_cast<unsigned char>(color.a * 255);
        }

        auto texture = std::make_shared<Texture>(width, height, GL_RGBA, GL_RGBA);
        texture->SetData(data.data(), width, height);

        return texture;
    }

    std::shared_ptr<Texture> TextureUtils::LoadPS1Texture(const std::string& path) {
        TextureSpecification spec;
        spec.minFilter = GL_NEAREST;           // Pixelado como PS1
        spec.magFilter = GL_NEAREST;            // Pixelado como PS1
        spec.generateMipmaps = false;           // PS1 não tinha mipmaps
        spec.flipVertically = true;              // OpenGL vs BMP
        spec.sRGB = false;                       // PS1 não usava sRGB

        return TextureManager::GetInstance().LoadTexture(path, spec);
    }

} // namespace ProgressEngine