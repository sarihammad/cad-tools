#include "gl_utils.hpp"
#include "cad/vec.hpp"
#include "cad/mat.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace cad {
namespace viewer {

// Shader implementation
Shader::Shader(const std::string& vertex_source, const std::string& fragment_source) {
    GLuint vertex_shader = compile_shader(GL_VERTEX_SHADER, vertex_source);
    GLuint fragment_shader = compile_shader(GL_FRAGMENT_SHADER, fragment_source);
    
    if (vertex_shader && fragment_shader) {
        link_program(vertex_shader, fragment_shader);
    }
    
    if (vertex_shader) glDeleteShader(vertex_shader);
    if (fragment_shader) glDeleteShader(fragment_shader);
}

Shader::~Shader() {
    if (program_id_) {
        glDeleteProgram(program_id_);
    }
}

Shader::Shader(Shader&& other) noexcept 
    : program_id_(other.program_id_) {
    other.program_id_ = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        if (program_id_) {
            glDeleteProgram(program_id_);
        }
        program_id_ = other.program_id_;
        other.program_id_ = 0;
    }
    return *this;
}

void Shader::use() const {
    glUseProgram(program_id_);
}

void Shader::set_uniform(const std::string& name, float value) const {
    GLint location = glGetUniformLocation(program_id_, name.c_str());
    if (location != -1) {
        glUniform1f(location, value);
    }
}

void Shader::set_uniform(const std::string& name, int value) const {
    GLint location = glGetUniformLocation(program_id_, name.c_str());
    if (location != -1) {
        glUniform1i(location, value);
    }
}

void Shader::set_uniform(const std::string& name, const float* matrix) const {
    GLint location = glGetUniformLocation(program_id_, name.c_str());
    if (location != -1) {
        glUniformMatrix4fv(location, 1, GL_FALSE, matrix);
    }
}

GLuint Shader::compile_shader(GLuint type, const std::string& source) {
    GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLchar info_log[1024];
        glGetShaderInfoLog(shader, sizeof(info_log), nullptr, info_log);
        std::cerr << "Shader compilation error: " << info_log << std::endl;
        glDeleteShader(shader);
        return 0;
    }
    
    return shader;
}

void Shader::link_program(GLuint vertex_shader, GLuint fragment_shader) {
    program_id_ = glCreateProgram();
    glAttachShader(program_id_, vertex_shader);
    glAttachShader(program_id_, fragment_shader);
    glLinkProgram(program_id_);
    
    GLint success;
    glGetProgramiv(program_id_, GL_LINK_STATUS, &success);
    if (!success) {
        GLchar info_log[1024];
        glGetProgramInfoLog(program_id_, sizeof(info_log), nullptr, info_log);
        std::cerr << "Program linking error: " << info_log << std::endl;
        glDeleteProgram(program_id_);
        program_id_ = 0;
    }
}

// Buffer implementation
Buffer::~Buffer() {
    if (buffer_id_) {
        glDeleteBuffers(1, &buffer_id_);
    }
}

Buffer::Buffer(Buffer&& other) noexcept 
    : buffer_id_(other.buffer_id_), target_(other.target_) {
    other.buffer_id_ = 0;
    other.target_ = 0;
}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
    if (this != &other) {
        if (buffer_id_) {
            glDeleteBuffers(1, &buffer_id_);
        }
        buffer_id_ = other.buffer_id_;
        target_ = other.target_;
        other.buffer_id_ = 0;
        other.target_ = 0;
    }
    return *this;
}

void Buffer::create(GLenum target) {
    target_ = target;
    glGenBuffers(1, &buffer_id_);
}

void Buffer::destroy() {
    if (buffer_id_) {
        glDeleteBuffers(1, &buffer_id_);
        buffer_id_ = 0;
    }
}

void Buffer::bind() const {
    glBindBuffer(target_, buffer_id_);
}

void Buffer::unbind() const {
    glBindBuffer(target_, 0);
}

void Buffer::upload_data(const void* data, std::size_t size, GLenum usage) {
    glBufferData(target_, size, data, usage);
}

// VertexArray implementation
VertexArray::~VertexArray() {
    if (vao_id_) {
        glDeleteVertexArrays(1, &vao_id_);
    }
}

VertexArray::VertexArray(VertexArray&& other) noexcept 
    : vao_id_(other.vao_id_) {
    other.vao_id_ = 0;
}

VertexArray& VertexArray::operator=(VertexArray&& other) noexcept {
    if (this != &other) {
        if (vao_id_) {
            glDeleteVertexArrays(1, &vao_id_);
        }
        vao_id_ = other.vao_id_;
        other.vao_id_ = 0;
    }
    return *this;
}

void VertexArray::create() {
    glGenVertexArrays(1, &vao_id_);
}

void VertexArray::destroy() {
    if (vao_id_) {
        glDeleteVertexArrays(1, &vao_id_);
        vao_id_ = 0;
    }
}

void VertexArray::bind() const {
    glBindVertexArray(vao_id_);
}

void VertexArray::unbind() const {
    glBindVertexArray(0);
}

void VertexArray::set_vertex_buffer(const Buffer& buffer, GLuint index, GLint size, 
                                   GLenum type, GLsizei stride, const void* offset) {
    buffer.bind();
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, offset);
    glEnableVertexAttribArray(index);
}

void VertexArray::set_index_buffer(const Buffer& buffer) {
    buffer.bind();
}

void VertexArray::enable_vertex_attrib(GLuint index) {
    glEnableVertexAttribArray(index);
}

void VertexArray::disable_vertex_attrib(GLuint index) {
    glDisableVertexAttribArray(index);
}

// Texture implementation
Texture::~Texture() {
    if (texture_id_) {
        glDeleteTextures(1, &texture_id_);
    }
}

Texture::Texture(Texture&& other) noexcept 
    : texture_id_(other.texture_id_) {
    other.texture_id_ = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept {
    if (this != &other) {
        if (texture_id_) {
            glDeleteTextures(1, &texture_id_);
        }
        texture_id_ = other.texture_id_;
        other.texture_id_ = 0;
    }
    return *this;
}

void Texture::create() {
    glGenTextures(1, &texture_id_);
}

void Texture::destroy() {
    if (texture_id_) {
        glDeleteTextures(1, &texture_id_);
        texture_id_ = 0;
    }
}

void Texture::bind(GLuint unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, texture_id_);
}

void Texture::unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::upload_data(GLint internal_format, GLsizei width, GLsizei height, 
                         GLenum format, GLenum type, const void* data) {
    glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height, 0, format, type, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

// Utility functions
std::string load_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string get_gl_error_string(GLenum error) {
    switch (error) {
        case GL_NO_ERROR: return "GL_NO_ERROR";
        case GL_INVALID_ENUM: return "GL_INVALID_ENUM";
        case GL_INVALID_VALUE: return "GL_INVALID_VALUE";
        case GL_INVALID_OPERATION: return "GL_INVALID_OPERATION";
        case GL_OUT_OF_MEMORY: return "GL_OUT_OF_MEMORY";
        case GL_INVALID_FRAMEBUFFER_OPERATION: return "GL_INVALID_FRAMEBUFFER_OPERATION";
        default: return "Unknown error";
    }
}

bool check_gl_error(const std::string& operation) {
    GLenum error = glGetError();
    if (error != GL_NO_ERROR) {
        std::cerr << "OpenGL error in " << operation << ": " << get_gl_error_string(error) << std::endl;
        return false;
    }
    return true;
}

void print_gl_info() {
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "OpenGL Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "OpenGL Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
}

// Camera implementation
Camera::Camera(const Vec3f& position, const Vec3f& target, const Vec3f& up)
    : position_(position), target_(target), up_(up) {}

Mat4f Camera::view_matrix() const {
    Vec3f forward = (target_ - position_).normalized();
    Vec3f right = forward.cross(up_).normalized();
    Vec3f up = right.cross(forward);
    
    Mat4f view;
    view(0, 0) = right.x; view(0, 1) = right.y; view(0, 2) = right.z;
    view(1, 0) = up.x; view(1, 1) = up.y; view(1, 2) = up.z;
    view(2, 0) = -forward.x; view(2, 1) = -forward.y; view(2, 2) = -forward.z;
    view(3, 0) = -right.dot(position_);
    view(3, 1) = -up.dot(position_);
    view(3, 2) = forward.dot(position_);
    
    return view;
}

Mat4f Camera::projection_matrix(float aspect_ratio, float fov, float near_plane, float far_plane) const {
    float f = 1.0f / std::tan(fov * M_PI / 360.0f);
    
    Mat4f proj;
    proj(0, 0) = f / aspect_ratio;
    proj(1, 1) = f;
    proj(2, 2) = (far_plane + near_plane) / (near_plane - far_plane);
    proj(2, 3) = -1;
    proj(3, 2) = (2 * far_plane * near_plane) / (near_plane - far_plane);
    proj(3, 3) = 0;
    
    return proj;
}

void Camera::orbit(float delta_x, float delta_y, float /*distance*/) {
    Vec3f forward = (target_ - position_).normalized();
    Vec3f right = forward.cross(up_).normalized();
    Vec3f up = right.cross(forward);
    
    // Rotate around target
    Mat4f rotation_x = Mat4f::identity();
    Mat4f rotation_y = Mat4f::identity();
    
    // Y rotation (horizontal)
    float cos_y = std::cos(delta_x);
    float sin_y = std::sin(delta_x);
    rotation_y(0, 0) = cos_y; rotation_y(0, 2) = sin_y;
    rotation_y(2, 0) = -sin_y; rotation_y(2, 2) = cos_y;
    
    // X rotation (vertical)
    float cos_x = std::cos(delta_y);
    float sin_x = std::sin(delta_y);
    rotation_x(1, 1) = cos_x; rotation_x(1, 2) = -sin_x;
    rotation_x(2, 1) = sin_x; rotation_x(2, 2) = cos_x;
    
    Vec3f offset = position_ - target_;
    Vec4f rotated_offset = rotation_y * rotation_x * Vec4f{offset, 1};
    position_ = target_ + Vec3f{rotated_offset.x, rotated_offset.y, rotated_offset.z};
}

void Camera::zoom(float delta) {
    Vec3f forward = (target_ - position_).normalized();
    position_ += forward * delta;
}

void Camera::pan(float delta_x, float delta_y) {
    Vec3f forward = (target_ - position_).normalized();
    Vec3f right = forward.cross(up_).normalized();
    Vec3f up = right.cross(forward);
    
    position_ += right * delta_x + up * delta_y;
    target_ += right * delta_x + up * delta_y;
}

} // namespace viewer
} // namespace cad
