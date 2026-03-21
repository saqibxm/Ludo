#include "Shader.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

namespace Ludo {

static GLuint compileShader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(static_cast<size_t>(len));
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        std::cerr << "[Shader] Compile error:\n" << log.data() << "\n";
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool Shader::compileFromSource(const char* vertSrc, const char* fragSrc) {
    GLuint vs = compileShader(GL_VERTEX_SHADER,   vertSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragSrc);
    if (!vs || !fs) { glDeleteShader(vs); glDeleteShader(fs); return false; }

    m_id = glCreateProgram();
    glAttachShader(m_id, vs);
    glAttachShader(m_id, fs);
    glLinkProgram(m_id);

    GLint ok;
    glGetProgramiv(m_id, GL_LINK_STATUS, &ok);
    if (!ok) {
        GLint len = 0;
        glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(static_cast<size_t>(len));
        glGetProgramInfoLog(m_id, len, nullptr, log.data());
        std::cerr << "[Shader] Link error:\n" << log.data() << "\n";
        glDeleteProgram(m_id);
        m_id = 0;
    }
    glDetachShader(m_id, vs);
    glDetachShader(m_id, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return m_id != 0;
}

bool Shader::compileFromFiles(const std::string& vertPath, const std::string& fragPath) {
    auto readFile = [](const std::string& p) -> std::string {
        std::ifstream f(p);
        if (!f) { std::cerr << "[Shader] Cannot open: " << p << "\n"; return ""; }
        std::ostringstream ss;
        ss << f.rdbuf();
        return ss.str();
    };
    std::string vs = readFile(vertPath);
    std::string fs = readFile(fragPath);
    if (vs.empty() || fs.empty()) return false;
    return compileFromSource(vs.c_str(), fs.c_str());
}

void Shader::destroy() {
    if (m_id) { glDeleteProgram(m_id); m_id = 0; }
    m_uniformCache.clear();
}

GLint Shader::uniformLocation(const std::string& name) const {
    auto it = m_uniformCache.find(name);
    if (it != m_uniformCache.end()) return it->second;
    GLint loc = glGetUniformLocation(m_id, name.c_str());
    m_uniformCache[name] = loc;
    return loc;
}

void Shader::setInt  (const std::string& n, int v)             const { glUniform1i(uniformLocation(n), v); }
void Shader::setFloat(const std::string& n, float v)           const { glUniform1f(uniformLocation(n), v); }
void Shader::setVec2 (const std::string& n, const glm::vec2& v)const { glUniform2fv(uniformLocation(n),1,glm::value_ptr(v)); }
void Shader::setVec3 (const std::string& n, const glm::vec3& v)const { glUniform3fv(uniformLocation(n),1,glm::value_ptr(v)); }
void Shader::setVec4 (const std::string& n, const glm::vec4& v)const { glUniform4fv(uniformLocation(n),1,glm::value_ptr(v)); }
void Shader::setMat3 (const std::string& n, const glm::mat3& m)const { glUniformMatrix3fv(uniformLocation(n),1,GL_FALSE,glm::value_ptr(m)); }
void Shader::setMat4 (const std::string& n, const glm::mat4& m)const { glUniformMatrix4fv(uniformLocation(n),1,GL_FALSE,glm::value_ptr(m)); }

} // namespace Ludo
