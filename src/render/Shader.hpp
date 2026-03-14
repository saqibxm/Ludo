#pragma once
#include "GLIncludes.hpp"
#include <glm/glm.hpp>
#include <string>
#include <unordered_map>

namespace Ludo {

class Shader {
public:
    Shader() = default;
    ~Shader() { destroy(); }

    // Non-copyable, movable
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& o) noexcept : m_id(o.m_id) { o.m_id = 0; }
    Shader& operator=(Shader&& o) noexcept {
        if (this != &o) { destroy(); m_id = o.m_id; o.m_id = 0; }
        return *this;
    }

    // Compile from GLSL source strings
    bool compileFromSource(const char* vertSrc, const char* fragSrc);

    // Compile from files
    bool compileFromFiles(const std::string& vertPath, const std::string& fragPath);

    void use()    const { glUseProgram(m_id); }
    void unuse()  const { glUseProgram(0); }
    GLuint id()   const { return m_id; }
    bool   valid()const { return m_id != 0; }

    // Uniform setters
    void setInt   (const std::string& name, int v)           const;
    void setFloat (const std::string& name, float v)         const;
    void setVec2  (const std::string& name, const glm::vec2& v) const;
    void setVec3  (const std::string& name, const glm::vec3& v) const;
    void setVec4  (const std::string& name, const glm::vec4& v) const;
    void setMat3  (const std::string& name, const glm::mat3& m) const;
    void setMat4  (const std::string& name, const glm::mat4& m) const;

private:
    void destroy();
    GLint uniformLocation(const std::string& name) const;

    GLuint m_id{0};
    mutable std::unordered_map<std::string, GLint> m_uniformCache;
};

} // namespace Ludo
