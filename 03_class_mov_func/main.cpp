#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <vector>
#include <iostream>
using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

// settings
const unsigned int SCR_WIDTH = 600;
const unsigned int SCR_HEIGHT = 600;

// Variables globales para movimiento
float PosX_casa = -0.6f;
float PosY_casa = 0.6f;
float PosX_star = 0.0f;
float PosY_star = 0.0f;

vector<pair<int,int>> movements = {
    {0,20}, 
    {1,18},  
    {2,18},  
    {3,16},  
    {0,16},  
    {1,14},  
    {2,14},  
    {3,12},  
    {0,12},  
    {1,10},  
    {2,10},  
    {3,8},   
    {0,8},  
    {1,6},  
    {2,6},  
    {3,4},  
    {0,4},  
    {1,2},  
    {2,2},  
    {3,0},  
    {0,0}  
};

int currentIndex = 0;
pair<int,int> currentMovement = {-1, 0};
int frameCounter = 0;
int framesPerStep = 7;

void updateMovement() {
    frameCounter++;
    
    if (frameCounter < framesPerStep) {
        switch (currentMovement.first) {
            case 0: PosY_casa -= 0.01f; break; // Abajo
            case 1: PosX_casa += 0.01f; break; // Derecha
            case 2: PosY_casa += 0.01f; break; // Arriba
            case 3: PosX_casa -= 0.01f; break; // Izquierda
        }
    } else {
        frameCounter = 0;
        if (currentMovement.second > 0) { 
            currentMovement.second--;
        } else {
            if (currentIndex < movements.size()) {
                currentMovement = movements[currentIndex];
                currentIndex++;
            } else {
                currentIndex = 0;
                PosX_casa = -0.6f;
                PosY_casa = 0.6f;
                currentMovement = {-1, 0};
            }
        }
    }
}

const char *vertexShaderSource = 
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "uniform vec2 translation;\n"  // Vector de traslación
    "uniform float scale;\n"       // Factor de escala
    "void main()\n"
    "{\n"
    "   vec3 scaledPos = aPos * scale;\n"                    // Escalar primero
    "   vec3 finalPos = scaledPos + vec3(translation, 0.0);\n" // Luego trasladar
    "   gl_Position = vec4(finalPos.x, finalPos.y, finalPos.z, 1.0);\n"
    "}\0";

const char *fragmentShaderSource = 
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec3 color;\n" // Color como uniforme
    "void main()\n"
    "{\n"
    "   FragColor = vec4(color, 1.0);\n" // Color Naranja
    "}\n\0";

void normalizeCoordinates(float coords[], float normalizedCoords[], int vertexCount) {
    // Encontrar los valores mínimos y máximos
    float minX = coords[0], maxX = coords[0];
    float minY = coords[1], maxY = coords[1];
    
    for (int i = 0; i < vertexCount * 3; i += 3) {
        if (coords[i] < minX) minX = coords[i];
        if (coords[i] > maxX) maxX = coords[i];
        if (coords[i + 1] < minY) minY = coords[i + 1];
        if (coords[i + 1] > maxY) maxY = coords[i + 1];
    }
    
    // Calcular rangos
    float rangeX = maxX - minX;
    float rangeY = maxY - minY;
    float maxRange = (rangeX > rangeY) ? rangeX : rangeY;
    
    // Normalizar manteniendo proporción
    for (int i = 0; i < vertexCount * 3; i += 3) {
        // Centrar y escalar al rango [-0.8, +0.8] para dejar margen
        normalizedCoords[i] = ((coords[i] - (minX + maxX) / 2.0f) / maxRange) * 1.6f;
        normalizedCoords[i + 1] = ((coords[i + 1] - (minY + maxY) / 2.0f) / maxRange) * 1.6f;
        normalizedCoords[i + 2] = coords[i + 2]; // Z sin cambios
    }
}

int main()
{
    // --- glfw: initialize and configure --- //
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

    // --- glfw window creation --- //
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // --- glad: load all OpenGL function pointers --- //
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }


    // build and compile our shader program
    // ------------------------------------

    // --- Vertex shader -- //
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    // check for shader compile errors
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // --- Fragment shader -- //
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    // check for shader compile errors
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // --- Link shaders --- //
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    // check for linking errors
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int colorLocation = glGetUniformLocation(shaderProgram, "color");
    int translationLocation = glGetUniformLocation(shaderProgram, "translation"); 
    int scaleLocation = glGetUniformLocation(shaderProgram, "scale");

    float verticesStar[] = {
        -0.67f,  0.00f, 0.0f,
        -1.00f,  0.50f, 0.0f,
        -0.33f,  0.50f, 0.0f,
        0.00f,  1.00f, 0.0f,
        0.33f,  0.50f, 0.0f,
        1.00f,  0.50f, 0.0f,
        0.67f,  0.00f, 0.0f,
        1.00f, -0.50f, 0.0f,
        0.33f, -0.50f, 0.0f,
        0.00f, -1.00f, 0.0f,
        -0.33f, -0.50f, 0.0f,
        -1.00f, -0.50f, 0.0f
    };

    float verticesCasa[] = {
        // Triangulo superior (techo)
        -2.0f, 0.0f, 0.0f,
        0.0f, 2.0f, 0.0f,
        2.0f, 0.0f, 0.0f,
        // Cuadrado inferior (casa)
        1.0f, 0.0f, 0.0f,
        1.0f, -2.0f, 0.0f,
        -1.0f, -2.0f, 0.0f,
        -1.0f, 0.0f, 0.0f
    };

    float vertices_star[36];
    float vertices_casa[21];
    normalizeCoordinates(verticesStar, vertices_star, 12);
    normalizeCoordinates(verticesCasa, vertices_casa, 7);

    unsigned int indices_star[] = {
        0, 1, 
        1,2,
        2,0,

        2, 3,
        3,4,
        4,2,

        4, 5,
        5,6,
        6,4,

        6, 7,
        7,8,
        8,6,

        8, 9,
        9,10,
        10,8,

        10,11, 
        11,0,
        0, 10,

        0,4,
        4,8,
        8,0,

        2,6,
        6,10,
        10,2
    };

    unsigned int indices_casa[] = {
        // Contorno del techo
        0, 1,
        1, 2,
        2, 0,
        // Contorno de la casa
        3, 4,
        4, 5,
        5, 6,
        6, 3
    };

    unsigned int VBO_star, VAO_star, EBO_star;
    unsigned int VBO_casa, VAO_casa, EBO_casa;

    glGenBuffers(1, &VBO_star);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_star);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_star), vertices_star, GL_STATIC_DRAW);

    glGenBuffers(1, &VBO_casa);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_casa);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_casa), vertices_casa, GL_STATIC_DRAW);

    // Configurar VAO para estrella
    glGenVertexArrays(1, &VAO_star);
    glGenBuffers(1, &EBO_star);
    glBindVertexArray(VAO_star);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_star);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_star);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_star), indices_star, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Configurar VAO para casa
    glGenVertexArrays(1, &VAO_casa);
    glGenBuffers(1, &EBO_casa);
    glBindVertexArray(VAO_casa);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_casa);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_casa);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_casa), indices_casa, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    
    while (!glfwWindowShouldClose(window))
    {
        // processInput(window);

        updateMovement();   
        
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        glUseProgram(shaderProgram);

        // Dibujar estrella
        glUniform2f(translationLocation, PosX_star, PosY_star);  
        glUniform1f(scaleLocation, 0.2f); 
        
        glUniform3f(colorLocation, 1.0f, 0.5f, 0.0f); // Color naranja
        glBindVertexArray(VAO_star);
        glDrawElements(GL_LINES, 48, GL_UNSIGNED_INT, 0);
                 
        // Dibujar casa
        glUniform2f(translationLocation, PosX_casa, PosY_casa);  
        glUniform1f(scaleLocation, 0.2f); 

        glUniform3f(colorLocation, 1.0f, 0.0f, 0.0f); // Color rojo
        glBindVertexArray(VAO_casa);
        glDrawElements(GL_LINES, 14, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Limpieza
    glDeleteVertexArrays(1, &VAO_star);
    glDeleteVertexArrays(1, &VAO_casa);
    glDeleteBuffers(1, &VBO_star);
    glDeleteBuffers(1, &VBO_casa);
    glDeleteBuffers(1, &EBO_star);
    glDeleteBuffers(1, &EBO_casa);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}

// Eventos de teclado
void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    
    // Control de movimiento con WASD
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        PosY_casa += 0.01f;  // Arriba
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        PosY_casa -= 0.01f;  // Abajo
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        PosX_casa -= 0.01f;  // Izquierda
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        PosX_casa += 0.01f;  // Derecha

    // Control de movimiento con flechas
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        PosY_star += 0.01f;  // Arriba
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        PosY_star -= 0.01f;  // Abajo
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        PosX_star -= 0.01f;  // Izquierda
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        PosX_star += 0.01f;  // Derecha

    // Limitar dentro de la pantalla
    if (PosX_casa > 0.8f) PosX_casa = 0.8f;
    if (PosX_casa < -0.8f) PosX_casa = -0.8f;
    if (PosY_casa > 0.8f) PosY_casa = 0.8f;
    if (PosY_casa < -0.8f) PosY_casa = -0.8f;
    if (PosX_star > 0.8f) PosX_star = 0.8f;
    if (PosX_star < -0.8f) PosX_star = -0.8f;
    if (PosY_star > 0.8f) PosY_star = 0.8f;
    if (PosY_star < -0.8f) PosY_star = -0.8f;
}

// Redimensionar ventana
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}