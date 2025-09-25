/*
 * OpenGL Fixed Pipeline Learning Project - Points, Lines, Polygons, and 3D Objects
 * 
 * This project is designed to learn 3D graphics step by step using
 * OpenGL fixed pipeline: points, lines, polygons, 3D objects, and lighting.
 * 
 * Stage 1: Point Rendering
 * Stage 2: Line Rendering
 * Stage 3: Polygon Rendering
 * Stage 4: 3D Object Rendering (Current)
 * - 3D Transformations: Translation, Rotation, Scaling
 * - Projection: Perspective and Orthographic
 * - 3D Shapes: Cube, Sphere, Cylinder, Torus
 * - Depth Buffer and Z-coordinate handling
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
 * - Press Q: 3D Cube
 * - Press E: 3D Sphere
 * - Press R: 3D Cylinder
 * - Press T: 3D Torus
 * - Press W: Toggle Wireframe
 * - Press C: Toggle Culling
 * - Press A: Toggle Animation
 * - Press +/-: Zoom in/out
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
    POLYGON = 8,
    CUBE_3D = 9,
    SPHERE_3D = 10,
    CYLINDER_3D = 11,
    TORUS_3D = 12
};

// Current rendering mode
RenderMode currentMode = POINTS;

// Wireframe mode flag
bool wireframeMode = false;

// Polygon culling flag
bool cullingEnabled = false;

// 3D animation variables
float rotationAngle = 0.0f;
bool animationEnabled = true;
float cameraDistance = 5.0f;

// Camera angle variables
float cameraAngleX = 20.0f;  // Vertical angle
float cameraAngleY = 45.0f;  // Horizontal angle
bool mousePressed = false;
double lastMouseX = 0.0;
double lastMouseY = 0.0;

// Lighting variables
bool lightingEnabled = true;
float lightPosition[4] = { 2.0f, 2.0f, 2.0f, 1.0f }; // Point light
float lightRotation = 0.0f;

// Lighting modes
enum LightingMode {
    BASIC_LIGHTING = 0,
    DIRECTIONAL_LIGHT = 1,
    POINT_LIGHT = 2,
    SPOT_LIGHT = 3
};
LightingMode currentLighting = BASIC_LIGHTING;

/*
 * Error callback function
 * Callback function to handle GLFW errors
 */
void errorCallback(int error, const char* description)
{
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

/*
 * Mouse button callback function
 */
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS)
        {
            mousePressed = true;
            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
        }
        else if (action == GLFW_RELEASE)
        {
            mousePressed = false;
        }
    }
}

/*
 * Mouse movement callback function
 */
void mouseMoveCallback(GLFWwindow* window, double xpos, double ypos)
{
    if (mousePressed)
    {
        double deltaX = xpos - lastMouseX;
        double deltaY = ypos - lastMouseY;
        
        // Update camera angles
        cameraAngleY += deltaX * 0.5f;  // Horizontal rotation
        cameraAngleX += deltaY * 0.5f;  // Vertical rotation
        
        // Limit vertical angle to prevent flipping
        if (cameraAngleX > 89.0f) cameraAngleX = 89.0f;
        if (cameraAngleX < -89.0f) cameraAngleX = -89.0f;
        
        lastMouseX = xpos;
        lastMouseY = ypos;
    }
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
        case GLFW_KEY_Q:
            currentMode = CUBE_3D;
            std::cout << "Mode: 3D Cube (Camera Distance: " << cameraDistance << ")" << std::endl;
            break;
        case GLFW_KEY_E:
            currentMode = SPHERE_3D;
            std::cout << "Mode: 3D Sphere (Camera Distance: " << cameraDistance << ")" << std::endl;
            break;
        case GLFW_KEY_R:
            currentMode = CYLINDER_3D;
            std::cout << "Mode: 3D Cylinder (Camera Distance: " << cameraDistance << ")" << std::endl;
            break;
        case GLFW_KEY_T:
            currentMode = TORUS_3D;
            std::cout << "Mode: 3D Torus (Camera Distance: " << cameraDistance << ")" << std::endl;
            break;
        case GLFW_KEY_W:
            wireframeMode = !wireframeMode;
            std::cout << "Wireframe Mode: " << (wireframeMode ? "ON" : "OFF") << std::endl;
            break;
        case GLFW_KEY_L:
            lightingEnabled = !lightingEnabled;
            std::cout << "Lighting: " << (lightingEnabled ? "ON" : "OFF") << std::endl;
            break;
        case GLFW_KEY_1:
            if (currentMode >= CUBE_3D && currentMode <= TORUS_3D) {
                currentLighting = BASIC_LIGHTING;
                std::cout << "Lighting Mode: Basic Lighting" << std::endl;
            } else {
                currentMode = POINTS;
                std::cout << "Mode: Points" << std::endl;
            }
            break;
        case GLFW_KEY_2:
            if (currentMode >= CUBE_3D && currentMode <= TORUS_3D) {
                currentLighting = DIRECTIONAL_LIGHT;
                std::cout << "Lighting Mode: Directional Light" << std::endl;
            } else {
                currentMode = LINES;
                std::cout << "Mode: Lines" << std::endl;
            }
            break;
        case GLFW_KEY_3:
            if (currentMode >= CUBE_3D && currentMode <= TORUS_3D) {
                currentLighting = POINT_LIGHT;
                std::cout << "Lighting Mode: Point Light" << std::endl;
            } else {
                currentMode = LINE_STRIP;
                std::cout << "Mode: Line Strip" << std::endl;
            }
            break;
        case GLFW_KEY_4:
            if (currentMode >= CUBE_3D && currentMode <= TORUS_3D) {
                currentLighting = SPOT_LIGHT;
                std::cout << "Lighting Mode: Spot Light" << std::endl;
            } else {
                currentMode = LINE_LOOP;
                std::cout << "Mode: Line Loop" << std::endl;
            }
            break;
        case GLFW_KEY_C:
            cullingEnabled = !cullingEnabled;
            std::cout << "Culling: " << (cullingEnabled ? "ON" : "OFF") << std::endl;
            break;
        case GLFW_KEY_A:
            animationEnabled = !animationEnabled;
            std::cout << "Animation: " << (animationEnabled ? "ON" : "OFF") << std::endl;
            break;
        case GLFW_KEY_EQUAL: // '+' key
            cameraDistance -= 0.5f;
            if (cameraDistance < 1.0f) cameraDistance = 1.0f;
            std::cout << "Zoom In - Distance: " << cameraDistance << std::endl;
            break;
        case GLFW_KEY_MINUS: // '-' key
            cameraDistance += 0.5f;
            if (cameraDistance > 15.0f) cameraDistance = 15.0f;
            std::cout << "Zoom Out - Distance: " << cameraDistance << std::endl;
            break;
        case GLFW_KEY_UP: // Arrow up - rotate camera up
            cameraAngleX += 5.0f;
            if (cameraAngleX > 89.0f) cameraAngleX = 89.0f;
            std::cout << "Camera Angle X: " << cameraAngleX << std::endl;
            break;
        case GLFW_KEY_DOWN: // Arrow down - rotate camera down
            cameraAngleX -= 5.0f;
            if (cameraAngleX < -89.0f) cameraAngleX = -89.0f;
            std::cout << "Camera Angle X: " << cameraAngleX << std::endl;
            break;
        case GLFW_KEY_LEFT: // Arrow left - rotate camera left
            cameraAngleY -= 5.0f;
            std::cout << "Camera Angle Y: " << cameraAngleY << std::endl;
            break;
        case GLFW_KEY_RIGHT: // Arrow right - rotate camera right
            cameraAngleY += 5.0f;
            std::cout << "Camera Angle Y: " << cameraAngleY << std::endl;
            break;
        case GLFW_KEY_SPACE: // Space - reset camera
            cameraAngleX = 20.0f;
            cameraAngleY = 45.0f;
            cameraDistance = 5.0f;
            std::cout << "Camera Reset" << std::endl;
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
 * Function to render a 3D cube using GL_QUADS
 */
void renderCube3D()
{
    glBegin(GL_QUADS);
    
    const float size = 0.8f;
    
    // Front face (Red)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-size, -size,  size);
    glVertex3f( size, -size,  size);
    glVertex3f( size,  size,  size);
    glVertex3f(-size,  size,  size);
    
    // Back face (Green)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-size, -size, -size);
    glVertex3f(-size,  size, -size);
    glVertex3f( size,  size, -size);
    glVertex3f( size, -size, -size);
    
    // Top face (Blue)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-size,  size, -size);
    glVertex3f(-size,  size,  size);
    glVertex3f( size,  size,  size);
    glVertex3f( size,  size, -size);
    
    // Bottom face (Yellow)
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f(-size, -size, -size);
    glVertex3f( size, -size, -size);
    glVertex3f( size, -size,  size);
    glVertex3f(-size, -size,  size);
    
    // Right face (Magenta)
    glColor3f(1.0f, 0.0f, 1.0f);
    glVertex3f( size, -size, -size);
    glVertex3f( size,  size, -size);
    glVertex3f( size,  size,  size);
    glVertex3f( size, -size,  size);
    
    // Left face (Cyan)
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex3f(-size, -size, -size);
    glVertex3f(-size, -size,  size);
    glVertex3f(-size,  size,  size);
    glVertex3f(-size,  size, -size);
    
    glEnd();
}

/*
 * Function to render a 3D sphere using GL_TRIANGLE_STRIP
 */
void renderSphere3D()
{
    const int slices = 20;   // Number of longitude divisions
    const int stacks = 20;   // Number of latitude divisions
    const float radius = 0.8f;
    
    for (int i = 0; i < stacks; i++)
    {
        float lat0 = 3.14159f * (-0.5f + (float)i / stacks);
        float z0 = radius * sinf(lat0);
        float zr0 = radius * cosf(lat0);
        
        float lat1 = 3.14159f * (-0.5f + (float)(i + 1) / stacks);
        float z1 = radius * sinf(lat1);
        float zr1 = radius * cosf(lat1);
        
        glBegin(GL_TRIANGLE_STRIP);
        for (int j = 0; j <= slices; j++)
        {
            float lng = 2.0f * 3.14159f * (float)j / slices;
            float x = cosf(lng);
            float y = sinf(lng);
            
            // Calculate vertex positions
            float x0 = x * zr0, y0 = y * zr0, z0_pos = z0;
            float x1 = x * zr1, y1 = y * zr1, z1_pos = z1;
            
            // Normals for sphere are the same as normalized vertex positions
            float len0 = sqrtf(x0*x0 + y0*y0 + z0_pos*z0_pos);
            float len1 = sqrtf(x1*x1 + y1*y1 + z1_pos*z1_pos);
            
            // Color based on position (softer colors for lighting)
            float r = 0.6f + 0.3f * (sinf(lat0) + 1.0f) * 0.5f;
            float g = 0.6f + 0.3f * (cosf(lng) + 1.0f) * 0.5f;
            float b = 0.6f + 0.3f * (sinf(lng) + 1.0f) * 0.5f;
            
            glColor3f(r, g, b);
            glNormal3f(x0/len0, y0/len0, z0_pos/len0);
            glVertex3f(x0, y0, z0_pos);
            
            glNormal3f(x1/len1, y1/len1, z1_pos/len1);
            glVertex3f(x1, y1, z1_pos);
        }
        glEnd();
    }
}

/*
 * Function to render a 3D cylinder using GL_TRIANGLE_STRIP with normals
 */
void renderCylinder3D()
{
    const int slices = 24;
    const float radius = 0.6f;
    const float height = 1.6f;
    
    // Cylinder body - side surface
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= slices; i++)
    {
        float angle = 2.0f * 3.14159f * i / slices;
        float x = cosf(angle);
        float y = sinf(angle);
        
        // Normal for cylindrical surface (pointing outward)
        glNormal3f(x, y, 0.0f);
        
        // Color gradient along height
        glColor3f(0.8f, 0.4f, 0.1f); // Orange
        glVertex3f(radius * x, radius * y, height / 2.0f);
        
        glColor3f(0.4f, 0.1f, 0.8f); // Purple
        glVertex3f(radius * x, radius * y, -height / 2.0f);
    }
    glEnd();
    
    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow center
    glVertex3f(0.0f, 0.0f, height / 2.0f);
    for (int i = 0; i <= slices; i++)
    {
        float angle = 2.0f * 3.14159f * i / slices;
        float x = radius * cosf(angle);
        float y = radius * sinf(angle);
        glColor3f(1.0f, 0.8f, 0.0f); // Light yellow
        glVertex3f(x, y, height / 2.0f);
    }
    glEnd();
    
    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.0f, 0.5f, 1.0f); // Light blue center
    glVertex3f(0.0f, 0.0f, -height / 2.0f);
    for (int i = slices; i >= 0; i--) // Reverse order for proper winding
    {
        float angle = 2.0f * 3.14159f * i / slices;
        float x = radius * cosf(angle);
        float y = radius * sinf(angle);
        glColor3f(0.0f, 0.3f, 0.8f); // Dark blue
        glVertex3f(x, y, -height / 2.0f);
    }
    glEnd();
}

/*
 * Function to render a 3D torus using GL_TRIANGLE_STRIP
 */
void renderTorus3D()
{
    const int majorSegments = 20;   // Number of segments around major radius
    const int minorSegments = 16;   // Number of segments around minor radius
    const float majorRadius = 0.6f; // Major radius (distance from center to tube center)
    const float minorRadius = 0.2f; // Minor radius (tube radius)
    
    for (int i = 0; i < majorSegments; i++)
    {
        glBegin(GL_TRIANGLE_STRIP);
        for (int j = 0; j <= minorSegments; j++)
        {
            for (int k = 0; k <= 1; k++)
            {
                float u = (i + k) % majorSegments;
                float v = j % minorSegments;
                
                float majorAngle = 2.0f * 3.14159f * u / majorSegments;
                float minorAngle = 2.0f * 3.14159f * v / minorSegments;
                
                float x = (majorRadius + minorRadius * cosf(minorAngle)) * cosf(majorAngle);
                float y = (majorRadius + minorRadius * cosf(minorAngle)) * sinf(majorAngle);
                float z = minorRadius * sinf(minorAngle);
                
                // Calculate normal for torus surface
                float nx = cosf(minorAngle) * cosf(majorAngle);
                float ny = cosf(minorAngle) * sinf(majorAngle);
                float nz = sinf(minorAngle);
                
                // Rainbow color based on angles (softer for lighting)
                float r = 0.4f + 0.4f * (sinf(majorAngle) + 1.0f) * 0.5f;
                float g = 0.4f + 0.4f * (cosf(majorAngle) + 1.0f) * 0.5f;
                float b = 0.4f + 0.4f * (sinf(minorAngle) + 1.0f) * 0.5f;
                
                glNormal3f(nx, ny, nz);
                glColor3f(r, g, b);
                glVertex3f(x, y, z);
            }
        }
        glEnd();
    }
}

/*
 * Function to set up 3D perspective projection
 */
void setup3DProjection()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    // Set up perspective projection using glFrustum
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    float fovy = 45.0f; // Field of view in Y direction (degrees)
    float near = 0.1f;  // Near clipping plane
    float far = 100.0f; // Far clipping plane
    
    // Convert field of view to frustum parameters
    float fH = tanf(fovy / 360.0f * 3.14159f) * near;
    float fW = fH * aspect;
    
    // Use glFrustum for perspective projection
    glFrustum(-fW, fW, -fH, fH, near, far);
    
    glMatrixMode(GL_MODELVIEW);
}

/*
 * Function to set up 2D orthographic projection (for 2D rendering modes)
 */
void setup2DProjection()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    // Set up orthographic projection for 2D rendering
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    
    glMatrixMode(GL_MODELVIEW);
}

/*
 * Function to set up camera position for 3D rendering with angle control
 */
void setupCamera()
{
    glLoadIdentity();
    
    // Calculate camera position based on spherical coordinates
    float radX = cameraAngleX * 3.14159f / 180.0f;
    float radY = cameraAngleY * 3.14159f / 180.0f;
    
    float eyeX = cameraDistance * cosf(radX) * sinf(radY);
    float eyeY = cameraDistance * sinf(radX);
    float eyeZ = cameraDistance * cosf(radX) * cosf(radY);
    
    // Manual lookAt implementation
    // Calculate forward vector (from eye to target)
    float forwardX = -eyeX;
    float forwardY = -eyeY;
    float forwardZ = -eyeZ;
    float forwardLength = sqrtf(forwardX*forwardX + forwardY*forwardY + forwardZ*forwardZ);
    forwardX /= forwardLength;
    forwardY /= forwardLength;
    forwardZ /= forwardLength;
    
    // Calculate right vector (cross product of forward and world up)
    float worldUpX = 0.0f, worldUpY = 1.0f, worldUpZ = 0.0f;
    float rightX = forwardY * worldUpZ - forwardZ * worldUpY;
    float rightY = forwardZ * worldUpX - forwardX * worldUpZ;
    float rightZ = forwardX * worldUpY - forwardY * worldUpX;
    float rightLength = sqrtf(rightX*rightX + rightY*rightY + rightZ*rightZ);
    rightX /= rightLength;
    rightY /= rightLength;
    rightZ /= rightLength;
    
    // Calculate up vector (cross product of right and forward)
    float upX = rightY * forwardZ - rightZ * forwardY;
    float upY = rightZ * forwardX - rightX * forwardZ;
    float upZ = rightX * forwardY - rightY * forwardX;
    
    // Create view matrix
    float viewMatrix[16] = {
        rightX, upX, -forwardX, 0,
        rightY, upY, -forwardY, 0,
        rightZ, upZ, -forwardZ, 0,
        -(rightX*eyeX + rightY*eyeY + rightZ*eyeZ),
        -(upX*eyeX + upY*eyeY + upZ*eyeZ),
        forwardX*eyeX + forwardY*eyeY + forwardZ*eyeZ,
        1
    };
    
    glMultMatrixf(viewMatrix);
}

/*
 * Setup basic ambient and diffuse lighting
 */
void setupBasicLighting()
{
    // Light colors
    float ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };  // Low ambient
    float diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };  // White diffuse
    float specular[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // White specular
    
    // Fixed light position
    float position[] = { 2.0f, 2.0f, 2.0f, 1.0f };
    
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, position);
}

/*
 * Setup directional lighting (like sunlight)
 */
void setupDirectionalLighting()
{
    // Light colors
    float ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    float diffuse[] = { 1.0f, 1.0f, 0.8f, 1.0f };  // Warm sunlight
    float specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    // Directional light (w = 0 means directional)
    float direction[] = { -1.0f, -1.0f, -0.5f, 0.0f };
    
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, direction);
}

/*
 * Setup point lighting with animated position
 */
void setupPointLighting()
{
    // Light colors
    float ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    float diffuse[] = { 0.8f, 0.4f, 0.2f, 1.0f };  // Orange light
    float specular[] = { 1.0f, 0.5f, 0.3f, 1.0f };
    
    // Animated point light position
    float radius = 3.0f;
    float x = radius * cosf(lightRotation * 3.14159f / 180.0f);
    float z = radius * sinf(lightRotation * 3.14159f / 180.0f);
    float position[] = { x, 2.0f, z, 1.0f };
    
    // Light attenuation
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.1f);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.02f);
    
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, position);
}

/*
 * Setup spot lighting with focus direction
 */
void setupSpotLighting()
{
    // Light colors
    float ambient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };  // White spotlight
    float specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    // Spotlight position and direction
    float position[] = { 0.0f, 3.0f, 3.0f, 1.0f };
    float direction[] = { 0.0f, -1.0f, -1.0f };     // Point toward origin
    
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, position);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, direction);
    glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 30.0f);      // 30 degree cone
    glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 2.0f);     // Soft edges
}

/*
 * Function to setup basic OpenGL lighting
 */
void setupLighting()
{
    if (!lightingEnabled) {
        glDisable(GL_LIGHTING);
        return;
    }
    
    // Enable lighting
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    
    // Update light rotation for animation
    if (animationEnabled) {
        lightRotation += 2.0f;
        if (lightRotation > 360.0f) lightRotation -= 360.0f;
    }
    
    // Setup different lighting modes
    switch (currentLighting) {
    case BASIC_LIGHTING:
        setupBasicLighting();
        break;
    case DIRECTIONAL_LIGHT:
        setupDirectionalLighting();
        break;
    case POINT_LIGHT:
        setupPointLighting();
        break;
    case SPOT_LIGHT:
        setupSpotLighting();
        break;
    }
    
    // Enable color material so glColor affects material
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

/*
 * Setup material properties for different objects
 */
void setupMaterial(RenderMode mode)
{
    float shininess = 64.0f;
    float specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    switch (mode) {
    case CUBE_3D:
        // Plastic-like material
        shininess = 32.0f;
        break;
    case SPHERE_3D:
        // Metallic material
        shininess = 128.0f;
        break;
    case CYLINDER_3D:
        // Ceramic material
        shininess = 64.0f;
        break;
    case TORUS_3D:
        // Glossy material
        shininess = 256.0f;
        break;
    default:
        break;
    }
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
}

/*
 * Main render function that switches between different rendering modes
 */
void render()
{
    // Clear screen and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Update animation
    if (animationEnabled)
    {
        rotationAngle += 1.0f;
        if (rotationAngle > 360.0f) rotationAngle -= 360.0f;
    }
    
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
    
    // Determine if we need 3D or 2D projection
    bool is3D = (currentMode >= CUBE_3D && currentMode <= TORUS_3D);
    
    // Configure rendering options based on 2D or 3D mode
    if (is3D)
    {
        // Disable anti-aliasing for 3D objects to avoid rendering issues
        glDisable(GL_LINE_SMOOTH);
        glDisable(GL_POLYGON_SMOOTH);
        glDisable(GL_BLEND);
    }
    else
    {
        // Enable anti-aliasing for smoother 2D rendering
        glEnable(GL_LINE_SMOOTH);
        glEnable(GL_POLYGON_SMOOTH);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    
    if (is3D)
    {
        // Set up 3D projection and camera
        setup3DProjection();
        setupCamera();
        
        // Setup lighting for 3D objects
        setupLighting();
        
        // Setup material properties
        setupMaterial(currentMode);
        
        // Apply rotation animation for 3D objects
        glRotatef(rotationAngle, 1.0f, 1.0f, 0.5f);
    }
    else
    {
        // Disable lighting for 2D rendering
        glDisable(GL_LIGHTING);
        
        // Set up 2D projection for flat rendering
        setup2DProjection();
        glLoadIdentity();
    }
    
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
    case CUBE_3D:
        renderCube3D();
        break;
    case SPHERE_3D:
        renderSphere3D();
        break;
    case CYLINDER_3D:
        renderCylinder3D();
        break;
    case TORUS_3D:
        renderTorus3D();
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
    
    // Enable depth testing for 3D rendering
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    
    // Set viewport (use entire window)
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
}

/*
 * Main function
 */
int main()
{
    std::cout << "OpenGL Fixed Pipeline Learning Project - Points, Lines, Polygons, and 3D Objects" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  2D Rendering:" << std::endl;
    std::cout << "    1 - Points mode" << std::endl;
    std::cout << "    2 - Lines mode (GL_LINES)" << std::endl;
    std::cout << "    3 - Line Strip mode (GL_LINE_STRIP)" << std::endl;
    std::cout << "    4 - Line Loop mode (GL_LINE_LOOP)" << std::endl;
    std::cout << "    5 - Triangles mode (GL_TRIANGLES)" << std::endl;
    std::cout << "    6 - Triangle Strip mode (GL_TRIANGLE_STRIP)" << std::endl;
    std::cout << "    7 - Triangle Fan mode (GL_TRIANGLE_FAN)" << std::endl;
    std::cout << "    8 - Quads mode (GL_QUADS)" << std::endl;
    std::cout << "    9 - Polygon mode (GL_POLYGON)" << std::endl;
    std::cout << "  3D Objects:" << std::endl;
    std::cout << "    Q - 3D Cube" << std::endl;
    std::cout << "    E - 3D Sphere" << std::endl;
    std::cout << "    R - 3D Cylinder" << std::endl;
    std::cout << "    T - 3D Torus" << std::endl;
    std::cout << "  Lighting (in 3D mode):" << std::endl;
    std::cout << "    L - Toggle Lighting ON/OFF" << std::endl;
    std::cout << "    1 - Basic Lighting" << std::endl;
    std::cout << "    2 - Directional Light (Sunlight)" << std::endl;
    std::cout << "    3 - Point Light (Animated)" << std::endl;
    std::cout << "    4 - Spot Light" << std::endl;
    std::cout << "  Camera Controls:" << std::endl;
    std::cout << "    Mouse drag - Rotate camera view" << std::endl;
    std::cout << "    Arrow keys - Rotate camera (5° steps)" << std::endl;
    std::cout << "    Space - Reset camera to default position" << std::endl;
    std::cout << "    +/- - Zoom in/out" << std::endl;
    std::cout << "  Options:" << std::endl;
    std::cout << "    W - Toggle Wireframe mode" << std::endl;
    std::cout << "    C - Toggle Backface Culling" << std::endl;
    std::cout << "    A - Toggle Animation" << std::endl;
    std::cout << "    ESC - Exit" << std::endl;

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
        "OpenGL Fixed Pipeline - Points, Lines, Polygons, and 3D Objects", 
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
    
    // Set mouse callbacks for camera control
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, mouseMoveCallback);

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