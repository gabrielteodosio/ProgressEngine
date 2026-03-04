#ifndef PROGRESSENGINE_TEXTURE_H
#define PROGRESSENGINE_TEXTURE_H

#include <string>
#include <memory>      // PARA shared_ptr E weak_ptr
#include <mutex>       // PARA mutex E lock_guard
#include <GL/glew.h>
#include <glm/glm.hpp>

namespace ProgressEngine {

    // Parâmetros de carregamento da textura
    struct TextureSpecification {
        bool flipVertically = true;      // Flipar imagem verticalmente (OpenGL)
        bool generateMipmaps = false;    // PS1 não usava mipmaps
        GLint minFilter = GL_NEAREST;    // Filtro para minimização (PS1 = NEAREST)
        GLint magFilter = GL_NEAREST;    // Filtro para magnificação (PS1 = NEAREST)
        GLint wrapS = GL_REPEAT;         // Modo de repetição horizontal
        GLint wrapT = GL_REPEAT;         // Modo de repetição vertical
        bool sRGB = false;                // Espaço de cor (false para PS1)
    };

    // Classe de textura
    class Texture {
    public:
        // Construtor: carrega de arquivo
        Texture(const std::string& path, const TextureSpecification& spec = TextureSpecification());

        // Construtor: cria textura em branco
        Texture(int width, int height, GLenum internalFormat = GL_RGB, GLenum format = GL_RGB);

        // Destrutor
        ~Texture();

        // Impedir cópia
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        // Permitir movimento
        Texture(Texture&& other) noexcept;
        Texture& operator=(Texture&& other) noexcept;

        // Bind/Unbind
        void Bind(unsigned int slot = 0) const;
        void Unbind() const;

        // Getters
        inline uint32_t GetRendererID() const { return m_RendererID; }
        inline int GetWidth() const { return m_Width; }
        inline int GetHeight() const { return m_Height; }
        inline int GetChannels() const { return m_Channels; }
        inline const std::string& GetPath() const { return m_Path; }

        // Setters
        void SetMinFilter(GLint filter);
        void SetMagFilter(GLint filter);
        void SetWrap(GLint wrapS, GLint wrapT);

        // Salvar textura (para debug)
        bool SaveToFile(const std::string& path);

        // Carregar dados da textura diretamente
        void SetData(void* data, int width, int height);

    private:
        void LoadFromFile(const std::string& path, const TextureSpecification& spec);
        void CreateEmpty(int width, int height, GLenum internalFormat, GLenum format);

    private:
        uint32_t m_RendererID = 0;
        std::string m_Path;
        int m_Width = 0;
        int m_Height = 0;
        int m_Channels = 0;
        GLenum m_InternalFormat = GL_RGB;
        GLenum m_DataFormat = GL_RGB;
    };

    // Classe para gerenciar múltiplas texturas (cache)
    class TextureManager {
    public:
        static TextureManager& GetInstance() {
            static TextureManager instance;
            return instance;
        }

        // Carregar textura (com cache)
        std::shared_ptr<Texture> LoadTexture(const std::string& path, const TextureSpecification& spec = TextureSpecification());

        // Criar textura em branco
        std::shared_ptr<Texture> CreateTexture(int width, int height, GLenum internalFormat = GL_RGB, GLenum format = GL_RGB);

        // Remover textura do cache
        void UnloadTexture(const std::string& path);

        // Limpar todas as texturas
        void Clear();

        // Obter estatísticas
        void GetStats(int& count, size_t& memoryUsage) const;

    private:
        TextureManager() = default;
        ~TextureManager() = default;

        TextureManager(const TextureManager&) = delete;
        TextureManager& operator=(const TextureManager&) = delete;

    private:
        std::unordered_map<std::string, std::weak_ptr<Texture>> m_TextureCache;
        mutable std::mutex m_Mutex;
    };

    // Funções utilitárias
    namespace TextureUtils {
        // Criar textura checkerboard (para teste)
        std::shared_ptr<Texture> CreateCheckerboard(int size = 64, int squares = 8);

        // Criar textura de cor sólida
        std::shared_ptr<Texture> CreateColorTexture(int width, int height, const glm::vec4& color);

        // Carregar textura com configurações PS1
        std::shared_ptr<Texture> LoadPS1Texture(const std::string& path);
    }

} // namespace ProgressEngine

#endif // PROGRESSENGINE_TEXTURE_H