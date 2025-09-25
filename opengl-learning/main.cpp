/*
 * OpenGL Fixed Pipeline Learning Project - Point Rendering
 * 
 * This project is designed to learn 3D graphics step by step using
 * OpenGL fixed pipeline: points, lines, polygons, 3D objects, and lighting.
 * 
 * Stage 1: Point Rendering
 * - Window creation with GLFW
 * - OpenGL context initialization
 * - Point rendering with fixed pipeline
 */

#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

// Window size constants
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

/*
 * Error callback function
 * Callback function to handle GLFW errors
 */
void errorCallback(int error, const char* description)
{
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

/*
 * Keyboard input callback function
 * Close window when ESC key is pressed
 */
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

/*
 * Function to render points using OpenGL fixed pipeline
 * 
 * Fixed pipeline rendering flow:
 * 1. glBegin() - specify the primitive type to render
 * 2. glVertex*() - specify vertex coordinates
 * 3. glEnd() - notify end of rendering
 */
void renderPoint()
{
    // Clear screen (fill with background color)
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Begin point rendering
    // GL_POINTS is the primitive type for rendering points
    glBegin(GL_POINTS);
    
    // Set point color (red in RGB values)
    glColor3f(1.0f, 0.0f, 0.0f);
    
    // Specify point coordinates (screen center)
    // OpenGL uses Normalized Device Coordinates (NDC) from -1.0 to 1.0
    // (0.0, 0.0) = screen center
    glVertex3f(0.0f, 0.0f, 0.0f);
    
    // Render additional points
    glColor3f(0.0f, 1.0f, 0.0f); // Green
    glVertex3f(0.5f, 0.5f, 0.0f);
    
    glColor3f(0.0f, 0.0f, 1.0f); // Blue
    glVertex3f(-0.5f, -0.5f, 0.0f);
    
    // End point rendering
    glEnd();
}

/*
 * Function to perform OpenGL initial setup
 */
void initializeOpenGL()
{
    // Set background color to black (R, G, B, Alpha)
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    
    // Set point size (in pixels)
    glPointSize(10.0f);
    
    // Enable depth testing
    glEnable(GL_DEPTH_TEST);
    
    // Set viewport (use entire window)
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
}

/*
 * Main function
 */
int main()
{
    std::cout << "OpenGL Fixed Pipeline Learning Project - Point Rendering" << std::endl;
    std::cout << "Press ESC to exit." << std::endl;

    // Initialize GLFW
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW." << std::endl;
        return -1;
    }

    // Set error callback
    glfwSetErrorCallback(errorCallback);

    // Set OpenGL version (for fixed pipeline)
    // Specify OpenGL 2.1 (fixed pipeline available)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    // Create window
    GLFWwindow* window = glfwCreateWindow(
        WINDOW_WIDTH, 
        WINDOW_HEIGHT, 
        "OpenGL Fixed Pipeline - Point Rendering", 
        nullptr, 
        nullptr
    );

    if (!window)
    {
        std::cerr << "Failed to create window." << std::endl;
        glfwTerminate();
        return -1;
    }

    // Set OpenGL context to current thread
    glfwMakeContextCurrent(window);

    // Set keyboard callback
    glfwSetKeyCallback(window, keyCallback);

    // Initialize GLEW (OpenGL extension loading)
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "Failed to initialize GLEW." << std::endl;
        glfwTerminate();
        return -1;
    }

    // Display OpenGL information
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "OpenGL Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "OpenGL Vendor: " << glGetString(GL_VENDOR) << std::endl;

    // Initialize OpenGL settings
    initializeOpenGL();

    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        // Process events
        glfwPollEvents();

        // Render
        renderPoint();

        // Swap front and back buffers
        glfwSwapBuffers(window);
    }

    // Cleanup
    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "Program terminated successfully." << std::endl;
    return 0;
}