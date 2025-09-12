#pragma once

#include "vec.hpp"
#include "mat.hpp"
#include "transform.hpp"
#include "aabb.hpp"
#include <vector>
#include <span>
#include <string>
#include <memory>

namespace cad {

struct Vertex {
    Vec3f position;
    Vec3f normal;
    Vec3f tangent;
    Vec2f texcoord;
    
    constexpr Vertex() noexcept = default;
    constexpr Vertex(const Vec3f& pos) noexcept : position(pos) {}
    constexpr Vertex(const Vec3f& pos, const Vec3f& norm) noexcept : position(pos), normal(norm) {}
    constexpr Vertex(const Vec3f& pos, const Vec3f& norm, const Vec2f& uv) noexcept 
        : position(pos), normal(norm), texcoord(uv) {}
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    AABBf bounds;
    
    Mesh() = default;
    explicit Mesh(std::vector<Vertex> verts) : vertices(std::move(verts)) {
        compute_bounds();
    }
    
    Mesh(std::vector<Vertex> verts, std::vector<uint32_t> inds) 
        : vertices(std::move(verts)), indices(std::move(inds)) {
        compute_bounds();
    }
    
    // Compute bounding box
    void compute_bounds() noexcept {
        bounds = AABBf{};
        for (const auto& vertex : vertices) {
            bounds.expand(vertex.position);
        }
    }
    
    // Compute normals from indices
    void compute_normals() noexcept {
        // Reset all normals
        for (auto& vertex : vertices) {
            vertex.normal = Vec3f{};
        }
        
        // Add face normals to vertex normals
        for (std::size_t i = 0; i < indices.size(); i += 3) {
            if (i + 2 < indices.size()) {
                uint32_t i0 = indices[i];
                uint32_t i1 = indices[i + 1];
                uint32_t i2 = indices[i + 2];
                
                if (i0 < vertices.size() && i1 < vertices.size() && i2 < vertices.size()) {
                    Vec3f v0 = vertices[i0].position;
                    Vec3f v1 = vertices[i1].position;
                    Vec3f v2 = vertices[i2].position;
                    
                    Vec3f face_normal = (v1 - v0).cross(v2 - v0);
                    float length = face_normal.length();
                    
                    if (length > 0) {
                        face_normal /= length;
                        vertices[i0].normal += face_normal;
                        vertices[i1].normal += face_normal;
                        vertices[i2].normal += face_normal;
                    }
                }
            }
        }
        
        // Normalize vertex normals
        for (auto& vertex : vertices) {
            vertex.normal.normalize();
        }
    }
    
    // Compute tangents from indices and texture coordinates
    void compute_tangents() noexcept {
        // Reset all tangents
        for (auto& vertex : vertices) {
            vertex.tangent = Vec3f{};
        }
        
        // Compute tangents for each triangle
        for (std::size_t i = 0; i < indices.size(); i += 3) {
            if (i + 2 < indices.size()) {
                uint32_t i0 = indices[i];
                uint32_t i1 = indices[i + 1];
                uint32_t i2 = indices[i + 2];
                
                if (i0 < vertices.size() && i1 < vertices.size() && i2 < vertices.size()) {
                    Vertex& v0 = vertices[i0];
                    Vertex& v1 = vertices[i1];
                    Vertex& v2 = vertices[i2];
                    
                    Vec3f pos1 = v1.position - v0.position;
                    Vec3f pos2 = v2.position - v0.position;
                    
                    Vec2f uv1 = v1.texcoord - v0.texcoord;
                    Vec2f uv2 = v2.texcoord - v0.texcoord;
                    
                    float r = uv1.x * uv2.y - uv2.x * uv1.y;
                    if (std::abs(r) > 1e-6f) {
                        float inv_r = 1.0f / r;
                        Vec3f tangent = (pos1 * uv2.y - pos2 * uv1.y) * inv_r;
                        
                        v0.tangent += tangent;
                        v1.tangent += tangent;
                        v2.tangent += tangent;
                    }
                }
            }
        }
        
        // Orthogonalize tangents with respect to normals
        for (auto& vertex : vertices) {
            if (vertex.tangent.length_squared() > 0) {
                // Gram-Schmidt orthogonalization
                vertex.tangent = (vertex.tangent - vertex.normal * vertex.tangent.dot(vertex.normal)).normalized();
            }
        }
    }
    
    // Apply transform to all vertices
    void apply_transform(const Transformf& transform) noexcept {
        for (auto& vertex : vertices) {
            vertex.position = transform.transform_point(vertex.position);
            vertex.normal = transform.transform_normal(vertex.normal);
            vertex.tangent = transform.transform_vector(vertex.tangent);
        }
        compute_bounds();
    }
    
    // Apply matrix transform to all vertices
    void apply_transform(const Mat4f& matrix) noexcept {
        for (auto& vertex : vertices) {
            vertex.position = (matrix * Vec4f{vertex.position, 1}).homogeneous();
            // For normals, use inverse transpose
            Mat3f normal_matrix = matrix.upper_left().inversed().transposed();
            vertex.normal = (normal_matrix * vertex.normal).normalized();
            vertex.tangent = (normal_matrix * vertex.tangent).normalized();
        }
        compute_bounds();
    }
    
    // Get vertex count
    std::size_t vertex_count() const noexcept { return vertices.size(); }
    
    // Get index count
    std::size_t index_count() const noexcept { return indices.size(); }
    
    // Get triangle count
    std::size_t triangle_count() const noexcept { return indices.size() / 3; }
    
    // Check if mesh is valid
    bool is_valid() const noexcept {
        return !vertices.empty() && (indices.empty() || indices.size() % 3 == 0);
    }
    
    // Clear mesh data
    void clear() noexcept {
        vertices.clear();
        indices.clear();
        bounds = AABBf{};
    }
    
    // Reserve space
    void reserve_vertices(std::size_t count) { vertices.reserve(count); }
    void reserve_indices(std::size_t count) { indices.reserve(count); }
    
    // Add vertex
    void add_vertex(const Vertex& vertex) {
        vertices.push_back(vertex);
    }
    
    void add_vertex(const Vec3f& position) {
        vertices.emplace_back(position);
    }
    
    // Add triangle
    void add_triangle(uint32_t i0, uint32_t i1, uint32_t i2) {
        indices.push_back(i0);
        indices.push_back(i1);
        indices.push_back(i2);
    }
    
    // Get vertex data as raw arrays (for OpenGL)
    const float* position_data() const noexcept { return &vertices[0].position.x; }
    const float* normal_data() const noexcept { return &vertices[0].normal.x; }
    const float* tangent_data() const noexcept { return &vertices[0].tangent.x; }
    const float* texcoord_data() const noexcept { return &vertices[0].texcoord.x; }
    const uint32_t* index_data() const noexcept { return indices.data(); }
    
    // Get stride information
    std::size_t position_stride() const noexcept { return sizeof(Vertex); }
    std::size_t normal_stride() const noexcept { return sizeof(Vertex); }
    std::size_t tangent_stride() const noexcept { return sizeof(Vertex); }
    std::size_t texcoord_stride() const noexcept { return sizeof(Vertex); }
    
    // Get offsets
    std::size_t position_offset() const noexcept { return offsetof(Vertex, position); }
    std::size_t normal_offset() const noexcept { return offsetof(Vertex, normal); }
    std::size_t tangent_offset() const noexcept { return offsetof(Vertex, tangent); }
    std::size_t texcoord_offset() const noexcept { return offsetof(Vertex, texcoord); }
};

// Mesh loading functions
namespace mesh_loader {

// Load mesh from OBJ file
std::unique_ptr<Mesh> load_obj(const std::string& filename);

// Load mesh from memory (OBJ data)
std::unique_ptr<Mesh> load_obj_from_memory(const std::string& obj_data);

// Create primitive meshes
std::unique_ptr<Mesh> create_cube(float size = 1.0f);
std::unique_ptr<Mesh> create_sphere(float radius = 1.0f, int segments = 32);
std::unique_ptr<Mesh> create_plane(float width = 1.0f, float height = 1.0f, int segments_x = 1, int segments_y = 1);
std::unique_ptr<Mesh> create_cylinder(float radius = 1.0f, float height = 1.0f, int segments = 32);

} // namespace mesh_loader

} // namespace cad
