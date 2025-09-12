#include "cad/mesh.hpp"
#include "cad/transform.hpp"
#include <tiny_obj_loader.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

namespace cad {
namespace mesh_loader {

std::unique_ptr<Mesh> load_obj(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return nullptr;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return load_obj_from_memory(buffer.str());
}

std::unique_ptr<Mesh> load_obj_from_memory(const std::string& obj_data) {
    tinyobj::ObjReader reader;
    tinyobj::ObjReaderConfig config;
    
    if (!reader.ParseFromString(obj_data, "", config)) {
        if (!reader.Error().empty()) {
            std::cerr << "TinyObjReader error: " << reader.Error() << std::endl;
        }
        return nullptr;
    }
    
    auto& attrib = reader.GetAttrib();
    auto& shapes = reader.GetShapes();
    
    auto mesh = std::make_unique<Mesh>();
    
    // Reserve space
    mesh->reserve_vertices(attrib.vertices.size() / 3);
    mesh->reserve_indices(shapes[0].mesh.indices.size());
    
    // Load vertices
    for (std::size_t i = 0; i < attrib.vertices.size(); i += 3) {
        Vec3f position{
            attrib.vertices[i],
            attrib.vertices[i + 1],
            attrib.vertices[i + 2]
        };
        
        Vec2f texcoord{0, 0};
        if (i / 3 < attrib.texcoords.size() / 2) {
            texcoord = {
                attrib.texcoords[i / 3 * 2],
                attrib.texcoords[i / 3 * 2 + 1]
            };
        }
        
        mesh->add_vertex(Vertex{position, Vec3f{}, texcoord});
    }
    
    // Load indices
    for (const auto& shape : shapes) {
        for (const auto& index : shape.mesh.indices) {
            mesh->add_triangle(index.vertex_index, index.vertex_index, index.vertex_index);
        }
    }
    
    // Compute normals and tangents
    mesh->compute_normals();
    mesh->compute_tangents();
    mesh->compute_bounds();
    
    return mesh;
}

std::unique_ptr<Mesh> create_cube(float size) {
    auto mesh = std::make_unique<Mesh>();
    
    float half = size * 0.5f;
    
    // 8 vertices
    std::vector<Vec3f> positions = {
        {-half, -half, -half}, {half, -half, -half}, {half, half, -half}, {-half, half, -half},
        {-half, -half, half}, {half, -half, half}, {half, half, half}, {-half, half, half}
    };
    
    std::vector<Vec2f> texcoords = {
        {0, 0}, {1, 0}, {1, 1}, {0, 1}
    };
    
    // Add vertices
    for (const auto& pos : positions) {
        mesh->add_vertex(Vertex{pos, Vec3f{}, Vec2f{0, 0}});
    }
    
    // Add faces (12 triangles)
    std::vector<uint32_t> indices = {
        // Front face
        0, 1, 2, 2, 3, 0,
        // Back face
        4, 7, 6, 6, 5, 4,
        // Left face
        0, 3, 7, 7, 4, 0,
        // Right face
        1, 5, 6, 6, 2, 1,
        // Top face
        3, 2, 6, 6, 7, 3,
        // Bottom face
        0, 4, 5, 5, 1, 0
    };
    
    for (uint32_t index : indices) {
        mesh->add_triangle(index, index, index);
    }
    
    mesh->compute_normals();
    mesh->compute_tangents();
    mesh->compute_bounds();
    
    return mesh;
}

std::unique_ptr<Mesh> create_sphere(float radius, int segments) {
    auto mesh = std::make_unique<Mesh>();
    
    int rings = segments;
    int sectors = segments;
    
    // Generate vertices
    for (int i = 0; i <= rings; ++i) {
        float v = static_cast<float>(i) / rings;
        float phi = v * M_PI;
        
        for (int j = 0; j <= sectors; ++j) {
            float u = static_cast<float>(j) / sectors;
            float theta = u * 2.0f * M_PI;
            
            float x = std::cos(theta) * std::sin(phi);
            float y = std::cos(phi);
            float z = std::sin(theta) * std::sin(phi);
            
            Vec3f position{x * radius, y * radius, z * radius};
            Vec3f normal{x, y, z};
            Vec2f texcoord{u, v};
            
            mesh->add_vertex(Vertex{position, normal, texcoord});
        }
    }
    
    // Generate indices
    for (int i = 0; i < rings; ++i) {
        for (int j = 0; j < sectors; ++j) {
            int first = i * (sectors + 1) + j;
            int second = first + sectors + 1;
            
            mesh->add_triangle(first, second, first + 1);
            mesh->add_triangle(second, second + 1, first + 1);
        }
    }
    
    mesh->compute_bounds();
    return mesh;
}

std::unique_ptr<Mesh> create_plane(float width, float height, int segments_x, int segments_y) {
    auto mesh = std::make_unique<Mesh>();
    
    float half_width = width * 0.5f;
    float half_height = height * 0.5f;
    
    // Generate vertices
    for (int y = 0; y <= segments_y; ++y) {
        for (int x = 0; x <= segments_x; ++x) {
            float u = static_cast<float>(x) / segments_x;
            float v = static_cast<float>(y) / segments_y;
            
            Vec3f position{
                -half_width + u * width,
                0,
                -half_height + v * height
            };
            Vec3f normal{0, 1, 0};
            Vec2f texcoord{u, v};
            
            mesh->add_vertex(Vertex{position, normal, texcoord});
        }
    }
    
    // Generate indices
    for (int y = 0; y < segments_y; ++y) {
        for (int x = 0; x < segments_x; ++x) {
            int i = y * (segments_x + 1) + x;
            
            mesh->add_triangle(i, i + 1, i + segments_x + 1);
            mesh->add_triangle(i + 1, i + segments_x + 2, i + segments_x + 1);
        }
    }
    
    mesh->compute_bounds();
    return mesh;
}

std::unique_ptr<Mesh> create_cylinder(float radius, float height, int segments) {
    auto mesh = std::make_unique<Mesh>();
    
    float half_height = height * 0.5f;
    
    // Generate vertices
    // Top and bottom centers
    mesh->add_vertex(Vertex{Vec3f{0, half_height, 0}, Vec3f{0, 1, 0}, Vec2f{0.5f, 0.5f}});
    mesh->add_vertex(Vertex{Vec3f{0, -half_height, 0}, Vec3f{0, -1, 0}, Vec2f{0.5f, 0.5f}});
    
    // Side vertices
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * M_PI * i / segments;
        float x = std::cos(angle) * radius;
        float z = std::sin(angle) * radius;
        
        Vec3f top_pos{x, half_height, z};
        Vec3f bottom_pos{x, -half_height, z};
        Vec3f normal{x / radius, 0, z / radius};
        
        float u = static_cast<float>(i) / segments;
        
        mesh->add_vertex(Vertex{top_pos, normal, Vec2f{u, 0}});
        mesh->add_vertex(Vertex{bottom_pos, normal, Vec2f{u, 1}});
    }
    
    // Generate indices
    // Top cap
    for (int i = 0; i < segments; ++i) {
        int top_center = 0;
        int v1 = 2 + i * 2;
        int v2 = 2 + ((i + 1) % (segments + 1)) * 2;
        mesh->add_triangle(top_center, v1, v2);
    }
    
    // Bottom cap
    for (int i = 0; i < segments; ++i) {
        int bottom_center = 1;
        int v1 = 3 + i * 2;
        int v2 = 3 + ((i + 1) % (segments + 1)) * 2;
        mesh->add_triangle(bottom_center, v2, v1);
    }
    
    // Side faces
    for (int i = 0; i < segments; ++i) {
        int v1 = 2 + i * 2;
        int v2 = 2 + ((i + 1) % (segments + 1)) * 2;
        int v3 = 3 + i * 2;
        int v4 = 3 + ((i + 1) % (segments + 1)) * 2;
        
        mesh->add_triangle(v1, v2, v3);
        mesh->add_triangle(v2, v4, v3);
    }
    
    mesh->compute_bounds();
    return mesh;
}

} // namespace mesh_loader
} // namespace cad
