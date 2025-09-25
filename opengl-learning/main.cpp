/*
 * OpenGL Fixed Pipeline Learning Project - Points, Lines, and Polygons
 * 
 * This project is designed to learn 3D graphics step by step using
 * OpenGL fixed pipeline: points, lines, polygons, 3D objects, and lighting.
 * 
 * Stage 1: Point Rendering
 * Stage 2: Line Rendering
 * Stage 3: Polygon Rendering (Current)
 * - GL_TRIANGLES: Independent triangles
 * - GL_TRIANGLE_STRIP: Connected triangle strip
 * - GL_TRIANGLE_FAN: Triangle fan from center
 * - GL_QUADS: Quadrilaterals
 * - GL_POLYGON: Arbitrary polygons
 * 
 * Controls:
 * - Press 1: Points mode
 * - Press 2: Lines mode (GL_LINES)
 * - Press 3: Line Strip mode (GL_LINE_STRIP)
 * - Press 4: Line Loop mode (GL_LINE_LOOP)
 * - Press 5: Triangles mode (GL_TRIANGLES)
 * - Press 6: Triangle Strip mode (GL_TRIANGLE_STRIP)
 * - Press 7: Triangle Fan mode (GL_TRIANGLE_FAN)
 * - Press 8: Quads mode (GL_QUADS)
 * - Press 9: Polygon mode (GL_POLYGON)
 * - Press ESC: Exit
 */

#include <iostream>
#include <cmath>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

// Window size constants
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Rendering modes
enum RenderMode {
    POINTS = 0,
    LINES = 1,
    LINE_STRIP = 2,
    LINE_LOOP = 3,
    TRIANGLES = 4,
    TRIANGLE_STRIP = 5,
    TRIANGLE_FAN = 6,
    QUADS = 7,
    POLYGON = 8
};

// Current rendering mode
RenderMode currentMode = POINTS;

// Wireframe mode flag
bool wireframeMode = false;

// Polygon culling flag
bool cullingEnabled = false;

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
    
    // Switch rendering modes with number keys
    if (action == GLFW_PRESS)
    {
        switch (key)
        {
        case GLFW_KEY_1:
            currentMode = POINTS;
            std::cout << "Mode: Points" << std::endl;
            break;
        case GLFW_KEY_2:
            currentMode = LINES;
            std::cout << "Mode: Lines" << std::endl;
            break;
        case GLFW_KEY_3:
            currentMode = LINE_STRIP;
            std::cout << "Mode: Line Strip" << std::endl;
            break;
        case GLFW_KEY_4:
            currentMode = LINE_LOOP;
            std::cout << "Mode: Line Loop" << std::endl;
            break;
        case GLFW_KEY_5:
            currentMode = TRIANGLES;
            std::cout << "Mode: Triangles" << std::endl;
            break;
        case GLFW_KEY_6:
            currentMode = TRIANGLE_STRIP;
            std::cout << "Mode: Triangle Strip" << std::endl;
            break;
        case GLFW_KEY_7:
            currentMode = TRIANGLE_FAN;
            std::cout << "Mode: Triangle Fan" << std::endl;
            break;
        case GLFW_KEY_8:
            currentMode = QUADS;
            std::cout << "Mode: Quads" << std::endl;
            break;
        case GLFW_KEY_9:
            currentMode = POLYGON;
            std::cout << "Mode: Polygon" << std::endl;
            break;
        case GLFW_KEY_W:
            wireframeMode = !wireframeMode;
            std::cout << "Wireframe Mode: " << (wireframeMode ? "ON" : "OFF") << std::endl;
            break;
        case GLFW_KEY_C:
            cullingEnabled = !cullingEnabled;
            std::cout << "Culling: " << (cullingEnabled ? "ON" : "OFF") << std::endl;
            break;
        }
    }
}

/*
 * Function to render points using OpenGL fixed pipeline
 */
void renderPoints()
{
    // Set point size
    glPointSize(10.0f);
    
    // Begin point rendering
    glBegin(GL_POINTS);
    
    // Red point (center)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    
    // Green point (top right)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.5f, 0.5f, 0.0f);
    
    // Blue point (bottom left)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-0.5f, -0.5f, 0.0f);
    
    // White point (top left)
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-0.5f, 0.5f, 0.0f);
    
    // Yellow point (bottom right)
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f(0.5f, -0.5f, 0.0f);
    
    glEnd();
}

/*
 * Function to render lines using GL_LINES
 * GL_LINES: Each pair of vertices defines an independent line segment
 */
void renderLines()
{
    // Set line width
    glLineWidth(3.0f);
    
    // Begin line rendering with GL_LINES
    glBegin(GL_LINES);
    
    // First line: Red horizontal line
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-0.8f, 0.3f, 0.0f);
    glVertex3f(0.8f, 0.3f, 0.0f);
    
    // Second line: Green vertical line
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, -0.8f, 0.0f);
    glVertex3f(0.0f, 0.8f, 0.0f);
    
    // Third line: Blue diagonal line
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-0.6f, -0.6f, 0.0f);
    glVertex3f(0.6f, 0.6f, 0.0f);
    
    glEnd();
}

/*
 * Function to render connected lines using GL_LINE_STRIP
 * GL_LINE_STRIP: Vertices define a connected series of line segments
 */
void renderLineStrip()
{
    // Set line width
    glLineWidth(4.0f);
    
    // Begin line strip rendering
    glBegin(GL_LINE_STRIP);
    
    // Create a zigzag pattern
    glColor3f(1.0f, 0.5f, 0.0f); // Orange
    glVertex3f(-0.8f, -0.4f, 0.0f);
    
    glColor3f(1.0f, 0.0f, 0.5f); // Pink
    glVertex3f(-0.4f, 0.4f, 0.0f);
    
    glColor3f(0.5f, 0.0f, 1.0f); // Purple
    glVertex3f(0.0f, -0.4f, 0.0f);
    
    glColor3f(0.0f, 0.5f, 1.0f); // Light Blue
    glVertex3f(0.4f, 0.4f, 0.0f);
    
    glColor3f(0.5f, 1.0f, 0.0f); // Light Green
    glVertex3f(0.8f, -0.4f, 0.0f);
    
    glEnd();
}

/*
 * Function to render closed line loop using GL_LINE_LOOP
 * GL_LINE_LOOP: Like LINE_STRIP, but automatically closes the loop
 */
void renderLineLoop()
{
    // Set line width
    glLineWidth(5.0f);
    
    // Begin line loop rendering (creates a closed shape)
    glBegin(GL_LINE_LOOP);
    
    // Create a pentagon shape with different colors at each vertex
    glColor3f(1.0f, 0.0f, 0.0f); // Red
    glVertex3f(0.0f, 0.6f, 0.0f);
    
    glColor3f(1.0f, 0.5f, 0.0f); // Orange
    glVertex3f(0.57f, 0.18f, 0.0f);
    
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    glVertex3f(0.35f, -0.48f, 0.0f);
    
    glColor3f(0.0f, 1.0f, 0.0f); // Green
    glVertex3f(-0.35f, -0.48f, 0.0f);
    
    glColor3f(0.0f, 0.0f, 1.0f); // Blue
    glVertex3f(-0.57f, 0.18f, 0.0f);
    
    glEnd();
}

/*
 * Function to render triangles using GL_TRIANGLES
 * GL_TRIANGLES: Each set of 3 vertices defines an independent triangle
 */
void renderTriangles()
{
    // Begin triangle rendering with GL_TRIANGLES
    glBegin(GL_TRIANGLES);
    
    // First triangle: Red triangle (top)
    glColor3f(1.0f, 0.0f, 0.0f); // Red
    glVertex3f(0.0f, 0.6f, 0.0f);
    glColor3f(1.0f, 0.5f, 0.5f); // Light red
    glVertex3f(-0.3f, 0.2f, 0.0f);
    glColor3f(0.8f, 0.0f, 0.0f); // Dark red
    glVertex3f(0.3f, 0.2f, 0.0f);
    
    // Second triangle: Green triangle (bottom left)
    glColor3f(0.0f, 1.0f, 0.0f); // Green
    glVertex3f(-0.6f, -0.2f, 0.0f);
    glColor3f(0.5f, 1.0f, 0.5f); // Light green
    glVertex3f(-0.3f, -0.6f, 0.0f);
    glColor3f(0.0f, 0.8f, 0.0f); // Dark green
    glVertex3f(0.0f, -0.2f, 0.0f);
    
    // Third triangle: Blue triangle (bottom right)
    glColor3f(0.0f, 0.0f, 1.0f); // Blue
    glVertex3f(0.6f, -0.2f, 0.0f);
    glColor3f(0.5f, 0.5f, 1.0f); // Light blue
    glVertex3f(0.3f, -0.6f, 0.0f);
    glColor3f(0.0f, 0.0f, 0.8f); // Dark blue
    glVertex3f(0.0f, -0.2f, 0.0f);
    
    glEnd();
}

/*
 * Function to render connected triangles using GL_TRIANGLE_STRIP
 * GL_TRIANGLE_STRIP: Vertices define a connected strip of triangles
 */
void renderTriangleStrip()
{
    // Begin triangle strip rendering
    glBegin(GL_TRIANGLE_STRIP);
    
    // Create a zigzag strip of connected triangles
    glColor3f(1.0f, 0.0f, 0.0f); // Red
    glVertex3f(-0.8f, 0.4f, 0.0f);
    
    glColor3f(0.0f, 1.0f, 0.0f); // Green
    glVertex3f(-0.8f, -0.4f, 0.0f);
    
    glColor3f(0.0f, 0.0f, 1.0f); // Blue
    glVertex3f(-0.2f, 0.4f, 0.0f);
    
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    glVertex3f(-0.2f, -0.4f, 0.0f);
    
    glColor3f(1.0f, 0.0f, 1.0f); // Magenta
    glVertex3f(0.4f, 0.4f, 0.0f);
    
    glColor3f(0.0f, 1.0f, 1.0f); // Cyan
    glVertex3f(0.4f, -0.4f, 0.0f);
    
    glColor3f(1.0f, 0.5f, 0.0f); // Orange
    glVertex3f(0.8f, 0.4f, 0.0f);
    
    glColor3f(0.5f, 0.0f, 1.0f); // Purple
    glVertex3f(0.8f, -0.4f, 0.0f);
    
    glEnd();
}

/*
 * Function to render triangle fan using GL_TRIANGLE_FAN
 * GL_TRIANGLE_FAN: Triangles share a common center vertex
 */
void renderTriangleFan()
{
    // Begin triangle fan rendering
    glBegin(GL_TRIANGLE_FAN);
    
    // Center vertex (all triangles share this vertex)
    glColor3f(1.0f, 1.0f, 1.0f); // White center
    glVertex3f(0.0f, 0.0f, 0.0f);
    
    // Create a circular fan with 8 triangles
    const float PI = 3.14159f;
    const int numSegments = 8;
    const float radius = 0.6f;
    
    for (int i = 0; i <= numSegments; i++)
    {
        float angle = 2.0f * PI * i / numSegments;
        float r = (i % 2 == 0) ? 1.0f : 0.5f; // Alternate intensity
        float g = (i % 3 == 0) ? 1.0f : 0.3f;
        float b = (i % 4 == 0) ? 1.0f : 0.2f;
        
        glColor3f(r, g, b);
        glVertex3f(radius * cosf(angle), radius * sinf(angle), 0.0f);
    }
    
    glEnd();
}

/*
 * Function to render quadrilaterals using GL_QUADS
 * GL_QUADS: Each set of 4 vertices defines a quadrilateral
 */
void renderQuads()
{
    // Begin quad rendering with GL_QUADS
    glBegin(GL_QUADS);
    
    // First quad: Gradient square (top left)
    glColor3f(1.0f, 0.0f, 0.0f); // Red (top left)
    glVertex3f(-0.8f, 0.8f, 0.0f);
    glColor3f(0.0f, 1.0f, 0.0f); // Green (top right)
    glVertex3f(-0.2f, 0.8f, 0.0f);
    glColor3f(0.0f, 0.0f, 1.0f); // Blue (bottom right)
    glVertex3f(-0.2f, 0.2f, 0.0f);
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow (bottom left)
    glVertex3f(-0.8f, 0.2f, 0.0f);
    
    // Second quad: Another gradient square (top right)
    glColor3f(1.0f, 0.0f, 1.0f); // Magenta
    glVertex3f(0.2f, 0.8f, 0.0f);
    glColor3f(0.0f, 1.0f, 1.0f); // Cyan
    glVertex3f(0.8f, 0.8f, 0.0f);
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    glVertex3f(0.8f, 0.2f, 0.0f);
    glColor3f(1.0f, 0.5f, 0.0f); // Orange
    glVertex3f(0.2f, 0.2f, 0.0f);
    
    // Third quad: Diamond shape (bottom center)
    glColor3f(1.0f, 1.0f, 1.0f); // White
    glVertex3f(0.0f, -0.1f, 0.0f);
    glColor3f(0.8f, 0.2f, 0.2f); // Dark red
    glVertex3f(0.3f, -0.4f, 0.0f);
    glColor3f(0.2f, 0.8f, 0.2f); // Dark green
    glVertex3f(0.0f, -0.7f, 0.0f);
    glColor3f(0.2f, 0.2f, 0.8f); // Dark blue
    glVertex3f(-0.3f, -0.4f, 0.0f);
    
    glEnd();
}

/*
 * Function to render arbitrary polygon using GL_POLYGON
 * GL_POLYGON: Vertices define a single convex polygon
 */
void renderPolygon()
{
    // Begin polygon rendering with GL_POLYGON
    glBegin(GL_POLYGON);
    
    // Create an octagon (8-sided polygon) with gradient colors
    const float PI = 3.14159f;
    const int numVertices = 8;
    const float radius = 0.7f;
    
    for (int i = 0; i < numVertices; i++)
    {
        float angle = 2.0f * PI * i / numVertices;
        
        // Create a rainbow gradient
        float r = (sinf(angle) + 1.0f) * 0.5f;
        float g = (sinf(angle + 2.0f * PI / 3.0f) + 1.0f) * 0.5f;
        float b = (sinf(angle + 4.0f * PI / 3.0f) + 1.0f) * 0.5f;
        
        glColor3f(r, g, b);
        glVertex3f(radius * cosf(angle), radius * sinf(angle), 0.0f);
    }
    
    glEnd();
}

/*
 * Main render function that switches between different rendering modes
 */
void render()
{
    // Clear screen (fill with background color)
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Set polygon mode (wireframe or filled)
    if (wireframeMode)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glLineWidth(2.0f);
    }
    else
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    
    // Set backface culling
    if (cullingEnabled)
    {
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW); // Counter-clockwise is front-facing
    }
    else
    {
        glDisable(GL_CULL_FACE);
    }
    
    // Enable anti-aliasing for smoother rendering
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_POLYGON_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Render based on current mode
    switch (currentMode)
    {
    case POINTS:
        renderPoints();
        break;
    case LINES:
        renderLines();
        break;
    case LINE_STRIP:
        renderLineStrip();
        break;
    case LINE_LOOP:
        renderLineLoop();
        break;
    case TRIANGLES:
        renderTriangles();
        break;
    case TRIANGLE_STRIP:
        renderTriangleStrip();
        break;
    case TRIANGLE_FAN:
        renderTriangleFan();
        break;
    case QUADS:
        renderQuads();
        break;
    case POLYGON:
        renderPolygon();
        break;
    }
}

/*
 * Function to perform OpenGL initial setup
 */
void initializeOpenGL()
{
    // Set background color to dark gray (R, G, B, Alpha)
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    
    // Set default point size (in pixels)
    glPointSize(10.0f);
    
    // Set default line width (in pixels)
    glLineWidth(2.0f);
    
    // Enable anti-aliasing for smoother points and lines
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    
    // Enable blending for anti-aliasing
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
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
    std::cout << "OpenGL Fixed Pipeline Learning Project - Points, Lines, and Polygons" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  1 - Points mode" << std::endl;
    std::cout << "  2 - Lines mode (GL_LINES)" << std::endl;
    std::cout << "  3 - Line Strip mode (GL_LINE_STRIP)" << std::endl;
    std::cout << "  4 - Line Loop mode (GL_LINE_LOOP)" << std::endl;
    std::cout << "  5 - Triangles mode (GL_TRIANGLES)" << std::endl;
    std::cout << "  6 - Triangle Strip mode (GL_TRIANGLE_STRIP)" << std::endl;
    std::cout << "  7 - Triangle Fan mode (GL_TRIANGLE_FAN)" << std::endl;
    std::cout << "  8 - Quads mode (GL_QUADS)" << std::endl;
    std::cout << "  9 - Polygon mode (GL_POLYGON)" << std::endl;
    std::cout << "  W - Toggle Wireframe mode" << std::endl;
    std::cout << "  C - Toggle Backface Culling" << std::endl;
    std::cout << "  ESC - Exit" << std::endl;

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
        "OpenGL Fixed Pipeline - Points, Lines, and Polygons", 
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

        // Render based on current mode
        render();

        // Swap front and back buffers
        glfwSwapBuffers(window);
    }

    // Cleanup
    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "Program terminated successfully." << std::endl;
    return 0;
}