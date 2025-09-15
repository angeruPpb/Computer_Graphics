#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

// settings
const unsigned int SCR_WIDTH = 600;
const unsigned int SCR_HEIGHT = 600;

const char *vertexShaderSource = 
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";
const char *fragmentShaderSource = 
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec3 color;\n" // Color como uniforme
    "void main()\n"
    "{\n"
    "   FragColor = vec4(color, 1.0);\n" // Color Naranja
    "}\n\0";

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
    if (!success)
    {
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
    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
    // --- Attributes --- //
    /*
    float vertices[] = {
         0.5f,  0.5f, 0.0f,  // top right
         0.5f, -0.5f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f,  // bottom left
        -0.5f,  0.5f, 0.0f   // top left 
    };
    float vertices[] = {
        -0.5f, -0.5f, 0.0f, // left  
         0.5f, -0.5f, 0.0f, // right 
         0.0f,  0.5f, 0.0f  // top   
    };*/ 

   float vertices[] = {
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

/*    float vertices[] = {
        -0.67f,  0.00f, 0.0f,
        -1.00f,  0.50f, 0.0f,
        -0.33f,  0.50f, 0.0f,

        -0.33f,  0.50f, 0.0f,
        0.00f,  1.00f, 0.0f,
        0.33f,  0.50f, 0.0f,
        
        0.33f,  0.50f, 0.0f,
        1.00f,  0.50f, 0.0f,
        0.67f,  0.00f, 0.0f,
        
        0.67f,  0.00f, 0.0f,
        1.00f, -0.50f, 0.0f,
        0.33f, -0.50f, 0.0f,

        0.33f, -0.50f, 0.0f,
        0.00f, -1.00f, 0.0f,
        -0.33f, -0.50f, 0.0f,

        -0.33f, -0.50f, 0.0f,
        -1.00f, -0.50f, 0.0f,
        -0.67f,  0.00f, 0.0f
    };
*/
float vertices2[] = {

};

unsigned int indices[] = {
    0, 1, 2,
    2, 3, 4,
    4, 5, 6,
    6, 7, 8,
    8, 9,10,
    10,11, 0,

    0,4,8,
    2,6,10
};


unsigned int indices_lines[] = {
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

unsigned int indices_triangles_outline[] = {
    0, 1,
    1,2,
    2,3,
    3,4,
    4,5,
    5,6,
    6,7,
    7,8,
    8,9,
    9,10,
    10,11,
    11,0
};
unsigned int indices_inner_lines[] = {
    0,2,
    2,4,
    4,6,
    6,8,
    8,10,
    10,0
};

unsigned int indices_inside[] = { 
    0,4,
    4,8,
    8,0,
    2,6,
    6,10,
    10,2
};
    /*
    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO); // Objeto de vertices, puede enviar muchos datos a la vez a la GPU
    glGenBuffers(1, &EBO);
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    
    //--- VAO Configuration ---//
    glBindVertexArray(VAO); // Contenedor de configuracion

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_lines), indices_lines, GL_STATIC_DRAW); // Envia datos a la Gpu

    // Configura cómo leer los datos:
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterwards we can safely unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0); 

    // remember: do NOT unbind the EBO while a VAO is active as the bound element buffer object IS stored in the VAO; keep the EBO bound.
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    // VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0); 
    */
    unsigned int VBO, VAO_outline, VAO_inner, VAO_inside, EBO_outline, EBO_inner, EBO_inside;

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Configurar VAO para contornos
    glGenVertexArrays(1, &VAO_outline);
    glGenBuffers(1, &EBO_outline);
    glBindVertexArray(VAO_outline);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_outline);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_triangles_outline), 
                indices_triangles_outline, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Configurar VAO para líneas internas
    glGenVertexArrays(1, &VAO_inner);
    glGenBuffers(1, &EBO_inner);
    glBindVertexArray(VAO_inner);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_inner);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_inner_lines), 
                indices_inner_lines, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Configurar VAO para triangulos internos
    glGenVertexArrays(1, &VAO_inside);
    glGenBuffers(1, &EBO_inside);
    glBindVertexArray(VAO_inside);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_inside);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices_inside), 
                indices_inside, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);
        
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        glUseProgram(shaderProgram);
        
        glUniform3f(colorLocation, 0.0f, 0.0f, 0.0f); // Color negro
        glBindVertexArray(VAO_outline);
        glDrawElements(GL_LINES, 24, GL_UNSIGNED_INT, 0); 
        
        glUniform3f(colorLocation, 0.0f, 1.0f, 0.0f); // Color verde
        glBindVertexArray(VAO_inner);
        glDrawElements(GL_LINES, 12, GL_UNSIGNED_INT, 0); 

        glUniform3f(colorLocation, 1.0f, 0.0f, 0.0f); // Color rojo
        glBindVertexArray(VAO_inside);
        glDrawElements(GL_LINES, 12, GL_UNSIGNED_INT, 0); 
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &VAO_outline);
    glDeleteVertexArrays(1, &VAO_inner);
    glDeleteVertexArrays(1, &VAO_inside);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO_outline);
    glDeleteBuffers(1, &EBO_inner);
    glDeleteBuffers(1, &EBO_inside);
    glDeleteProgram(shaderProgram);

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}