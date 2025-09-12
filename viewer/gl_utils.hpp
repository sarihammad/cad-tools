#pragma once

#include <string>
#include <vector>
#include <memory>
#include <OpenGL/gl.h>
#include <GLFW/glfw3.h>

namespace cad {
namespace viewer {

class Shader {
public:
    Shader() = default;
    Shader(const std::string& vertex_source, const std::string& fragment_source);
    ~Shader();
    
    // Non-copyable, movable
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;
    
    bool is_valid() const noexcept { return program_id_ != 0; }
    GLuint program_id() const noexcept { return program_id_; }
    
    void use() const;
    void set_uniform(const std::string& name, float value) const;
    void set_uniform(const std::string& name, int value) const;
    void set_uniform(const std::string& name, const float* matrix) const;
    
private:
    GLuint program_id_ = 0;
    GLuint compile_shader(GLuint type, const std::string& source);
    void link_program(GLuint vertex_shader, GLuint fragment_shader);
};

class Buffer {
public:
    Buffer() = default;
    ~Buffer();
    
    // Non-copyable, movable
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;
    Buffer(Buffer&& other) noexcept;
    Buffer& operator=(Buffer&& other) noexcept;
    
    bool is_valid() const noexcept { return buffer_id_ != 0; }
    GLuint buffer_id() const noexcept { return buffer_id_; }
    
    void create(GLenum target);
    void destroy();
    void bind() const;
    void unbind() const;
    void upload_data(const void* data, std::size_t size, GLenum usage = GL_STATIC_DRAW);
    
private:
    GLuint buffer_id_ = 0;
    GLenum target_ = 0;
};

class VertexArray {
public:
    VertexArray() = default;
    ~VertexArray();
    
    // Non-copyable, movable
    VertexArray(const VertexArray&) = delete;
    VertexArray& operator=(const VertexArray&) = delete;
    VertexArray(VertexArray&& other) noexcept;
    VertexArray& operator=(VertexArray&& other) noexcept;
    
    bool is_valid() const noexcept { return vao_id_ != 0; }
    GLuint vao_id() const noexcept { return vao_id_; }
    
    void create();
    void destroy();
    void bind() const;
    void unbind() const;
    
    void set_vertex_buffer(const Buffer& buffer, GLuint index, GLint size, 
                          GLenum type, GLsizei stride, const void* offset);
    void set_index_buffer(const Buffer& buffer);
    void enable_vertex_attrib(GLuint index);
    void disable_vertex_attrib(GLuint index);
    
private:
    GLuint vao_id_ = 0;
};

class Texture {
public:
    Texture() = default;
    ~Texture();
    
    // Non-copyable, movable
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;
    
    bool is_valid() const noexcept { return texture_id_ != 0; }
    GLuint texture_id() const noexcept { return texture_id_; }
    
    void create();
    void destroy();
    void bind(GLuint unit = 0) const;
    void unbind() const;
    
    void upload_data(GLint internal_format, GLsizei width, GLsizei height, 
                    GLenum format, GLenum type, const void* data);
    
private:
    GLuint texture_id_ = 0;
};

// Utility functions
std::string load_file(const std::string& filename);
std::string get_gl_error_string(GLenum error);
bool check_gl_error(const std::string& operation);
void print_gl_info();

// Camera class
class Camera {
public:
    Camera() = default;
    Camera(const Vec3f& position, const Vec3f& target, const Vec3f& up);
    
    void set_position(const Vec3f& position) { position_ = position; }
    void set_target(const Vec3f& target) { target_ = target; }
    void set_up(const Vec3f& up) { up_ = up; }
    
    const Vec3f& position() const { return position_; }
    const Vec3f& target() const { return target_; }
    const Vec3f& up() const { return up_; }
    
    Mat4f view_matrix() const;
    Mat4f projection_matrix(float aspect_ratio, float fov = 45.0f, 
                           float near_plane = 0.1f, float far_plane = 1000.0f) const;
    
    void orbit(float delta_x, float delta_y, float distance);
    void zoom(float delta);
    void pan(float delta_x, float delta_y);
    
private:
    Vec3f position_{0, 0, 5};
    Vec3f target_{0, 0, 0};
    Vec3f up_{0, 1, 0};
};

} // namespace viewer
} // namespace cad
