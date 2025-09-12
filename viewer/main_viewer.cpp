#include "gl_utils.hpp"
#include "cad/mesh.hpp"
#include "cad/transform.hpp"
#include "cad/vec.hpp"
#include "cad/mat.hpp"
#include <GLFW/glfw3.h>
#include <OpenGL/gl.h>
#include <iostream>
#include <chrono>
#include <memory>
#include <cmath>

class Viewer {
public:
    Viewer() = default;
    ~Viewer() = default;
    
    bool initialize(int width, int height, const std::string& title) {
        // Initialize GLFW
        if (!glfwInit()) {
            std::cerr << "Failed to initialize GLFW" << std::endl;
            return false;
        }
        
        // Configure GLFW
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        
        // Create window
        window_ = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
        if (!window_) {
            std::cerr << "Failed to create GLFW window" << std::endl;
            glfwTerminate();
            return false;
        }
        
        glfwMakeContextCurrent(window_);
        
        // OpenGL is already available on macOS
        
        // Set callbacks
        glfwSetWindowUserPointer(window_, this);
        glfwSetFramebufferSizeCallback(window_, framebuffer_size_callback);
        glfwSetCursorPosCallback(window_, cursor_pos_callback);
        glfwSetScrollCallback(window_, scroll_callback);
        glfwSetMouseButtonCallback(window_, mouse_button_callback);
        
        // Enable depth testing
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        
        // Enable face culling
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);
        
        // Print OpenGL info
        cad::viewer::print_gl_info();
        
        // Load shader
        try {
            std::string vertex_source = cad::viewer::load_file("shaders/basic.vert.glsl");
            std::string fragment_source = cad::viewer::load_file("shaders/basic.frag.glsl");
            shader_ = std::make_unique<cad::viewer::Shader>(vertex_source, fragment_source);
        } catch (const std::exception& e) {
            std::cerr << "Failed to load shaders: " << e.what() << std::endl;
            return false;
        }
        
        // Load mesh
        try {
            mesh_ = cad::mesh_loader::create_cube(1.0f);
            if (!mesh_) {
                std::cerr << "Failed to create cube mesh" << std::endl;
                return false;
            }
        } catch (const std::exception& e) {
            std::cerr << "Failed to load mesh: " << e.what() << std::endl;
            return false;
        }
        
        // Setup OpenGL objects
        setup_geometry();
        
        // Setup camera
        camera_ = std::make_unique<cad::viewer::Camera>(
            cad::Vec3f{0, 0, 5},
            cad::Vec3f{0, 0, 0},
            cad::Vec3f{0, 1, 0}
        );
        
        // Setup lighting
        light_pos_ = cad::Vec3f{2, 2, 2};
        light_color_ = cad::Vec3f{1, 1, 1};
        object_color_ = cad::Vec3f{0.7f, 0.3f, 0.3f};
        
        return true;
    }
    
    void run() {
        auto last_time = std::chrono::high_resolution_clock::now();
        int frame_count = 0;
        
        while (!glfwWindowShouldClose(window_)) {
            auto current_time = std::chrono::high_resolution_clock::now();
            auto delta_time = std::chrono::duration<float>(current_time - last_time).count();
            last_time = current_time;
            
            // Update
            update(delta_time);
            
            // Render
            render();
            
            // Swap buffers and poll events
            glfwSwapBuffers(window_);
            glfwPollEvents();
            
            // FPS counter
            frame_count++;
            if (frame_count % 60 == 0) {
                float fps = 1.0f / delta_time;
                std::cout << "FPS: " << fps << std::endl;
            }
        }
    }
    
    void cleanup() {
        if (window_) {
            glfwDestroyWindow(window_);
        }
        glfwTerminate();
    }
    
private:
    void setup_geometry() {
        // Create vertex buffer
        vbo_.create(GL_ARRAY_BUFFER);
        vbo_.bind();
        vbo_.upload_data(mesh_->position_data(), 
                        mesh_->vertex_count() * sizeof(cad::Vertex), 
                        GL_STATIC_DRAW);
        
        // Create index buffer
        ebo_.create(GL_ELEMENT_ARRAY_BUFFER);
        ebo_.bind();
        ebo_.upload_data(mesh_->index_data(), 
                        mesh_->index_count() * sizeof(uint32_t), 
                        GL_STATIC_DRAW);
        
        // Create vertex array
        vao_.create();
        vao_.bind();
        
        // Position attribute
        vao_.set_vertex_buffer(vbo_, 0, 3, GL_FLOAT, sizeof(cad::Vertex), 
                              (void*)mesh_->position_offset());
        
        // Normal attribute
        vao_.set_vertex_buffer(vbo_, 1, 3, GL_FLOAT, sizeof(cad::Vertex), 
                              (void*)mesh_->normal_offset());
        
        // Tangent attribute
        vao_.set_vertex_buffer(vbo_, 2, 3, GL_FLOAT, sizeof(cad::Vertex), 
                              (void*)mesh_->tangent_offset());
        
        // Texture coordinate attribute
        vao_.set_vertex_buffer(vbo_, 3, 2, GL_FLOAT, sizeof(cad::Vertex), 
                              (void*)mesh_->texcoord_offset());
        
        vao_.set_index_buffer(ebo_);
        vao_.unbind();
    }
    
    void update(float delta_time) {
        // Rotate the model
        rotation_angle_ += rotation_speed_ * delta_time;
        
        // Update model matrix
        model_matrix_ = cad::Mat4f::identity();
        model_matrix_ = cad::Mat4f::translation(translation_) * 
                       cad::Quatf::from_axis_angle(cad::Vec3f{0, 1, 0}, rotation_angle_).to_mat4() *
                       cad::Mat4f::scaling(scale_);
    }
    
    void render() {
        // Clear screen
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Use shader
        shader_->use();
        
        // Set uniforms
        shader_->set_uniform("uModel", model_matrix_.data.data());
        shader_->set_uniform("uView", camera_->view_matrix().data.data());
        shader_->set_uniform("uProjection", camera_->projection_matrix(aspect_ratio_).data.data());
        
        shader_->set_uniform("uViewPos", camera_->position().x, camera_->position().y, camera_->position().z);
        shader_->set_uniform("uLightPos", light_pos_.x, light_pos_.y, light_pos_.z);
        shader_->set_uniform("uLightColor", light_color_.x, light_color_.y, light_color_.z);
        shader_->set_uniform("uObjectColor", object_color_.x, object_color_.y, object_color_.z);
        shader_->set_uniform("uAmbientStrength", 0.3f);
        shader_->set_uniform("uSpecularStrength", 0.5f);
        shader_->set_uniform("uShininess", 32.0f);
        
        // Draw mesh
        vao_.bind();
        glDrawElements(GL_TRIANGLES, mesh_->index_count(), GL_UNSIGNED_INT, 0);
        vao_.unbind();
    }
    
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
        glViewport(0, 0, width, height);
        Viewer* viewer = static_cast<Viewer*>(glfwGetWindowUserPointer(window));
        if (viewer) {
            viewer->aspect_ratio_ = static_cast<float>(width) / height;
        }
    }
    
    static void cursor_pos_callback(GLFWwindow* window, double xpos, double ypos) {
        Viewer* viewer = static_cast<Viewer*>(glfwGetWindowUserPointer(window));
        if (!viewer) return;
        
        if (viewer->mouse_pressed_) {
            float delta_x = static_cast<float>(xpos - viewer->last_mouse_x_) * 0.01f;
            float delta_y = static_cast<float>(ypos - viewer->last_mouse_y_) * 0.01f;
            
            if (viewer->mouse_button_ == GLFW_MOUSE_BUTTON_LEFT) {
                viewer->camera_->orbit(delta_x, delta_y, 5.0f);
            } else if (viewer->mouse_button_ == GLFW_MOUSE_BUTTON_RIGHT) {
                viewer->camera_->pan(delta_x * 0.1f, delta_y * 0.1f);
            }
        }
        
        viewer->last_mouse_x_ = xpos;
        viewer->last_mouse_y_ = ypos;
    }
    
    static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
        Viewer* viewer = static_cast<Viewer*>(glfwGetWindowUserPointer(window));
        if (viewer) {
            viewer->camera_->zoom(static_cast<float>(yoffset) * 0.5f);
        }
    }
    
    static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
        Viewer* viewer = static_cast<Viewer*>(glfwGetWindowUserPointer(window));
        if (!viewer) return;
        
        if (action == GLFW_PRESS) {
            viewer->mouse_pressed_ = true;
            viewer->mouse_button_ = button;
        } else if (action == GLFW_RELEASE) {
            viewer->mouse_pressed_ = false;
        }
    }
    
    GLFWwindow* window_ = nullptr;
    std::unique_ptr<cad::viewer::Shader> shader_;
    std::unique_ptr<cad::Mesh> mesh_;
    std::unique_ptr<cad::viewer::Camera> camera_;
    
    cad::viewer::Buffer vbo_;
    cad::viewer::Buffer ebo_;
    cad::viewer::VertexArray vao_;
    
    cad::Mat4f model_matrix_ = cad::Mat4f::identity();
    cad::Vec3f translation_{0, 0, 0};
    cad::Vec3f scale_{1, 1, 1};
    float rotation_angle_ = 0.0f;
    float rotation_speed_ = 1.0f;
    
    cad::Vec3f light_pos_;
    cad::Vec3f light_color_;
    cad::Vec3f object_color_;
    
    float aspect_ratio_ = 16.0f / 9.0f;
    
    bool mouse_pressed_ = false;
    int mouse_button_ = 0;
    double last_mouse_x_ = 0.0;
    double last_mouse_y_ = 0.0;
};

int main(int argc, char* argv[]) {
    // Parse command line arguments
    bool benchmark_mode = false;
    int iterations = 1000;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--bench") {
            benchmark_mode = true;
        } else if (arg == "--iters" && i + 1 < argc) {
            iterations = std::atoi(argv[++i]);
        }
    }
    
    Viewer viewer;
    
    if (!viewer.initialize(1280, 720, "CAD Tools Viewer")) {
        std::cerr << "Failed to initialize viewer" << std::endl;
        return -1;
    }
    
    if (benchmark_mode) {
        std::cout << "Running benchmark for " << iterations << " iterations..." << std::endl;
        
        auto start_time = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < iterations; ++i) {
            viewer.run();
        }
        
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        std::cout << "Benchmark completed in " << duration.count() << " ms" << std::endl;
        std::cout << "Average time per frame: " << duration.count() / static_cast<float>(iterations) << " ms" << std::endl;
    } else {
        viewer.run();
    }
    
    viewer.cleanup();
    return 0;
}
