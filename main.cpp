#include <iostream>
#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

float carPosition = 0.0f;

const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"uniform float xOffset;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x + xOffset, aPos.y, aPos.z, 1.0);\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"uniform vec4 ourColor;\n"
"void main()\n"
"{\n"
"   FragColor = ourColor;\n"
"}\0";

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        carPosition += 0.001f;

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        carPosition -= 0.001f;
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Car With Wheels", NULL, NULL);
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    glewInit();

    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);

    // Shader compilation
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // «·”Ì«—… + «·⁄Ã·« 
    float vertices[] = {
        // Ã”„ «·”Ì«—…
        -0.4f, -0.2f, 0.0f,
         0.4f, -0.2f, 0.0f,
         0.4f,  0.0f, 0.0f,

        -0.4f, -0.2f, 0.0f,
         0.4f,  0.0f, 0.0f,
        -0.4f,  0.0f, 0.0f,

        // «·⁄Ã·… «·Ì”—Ï
        -0.3f, -0.3f, 0.0f,
        -0.2f, -0.3f, 0.0f,
        -0.2f, -0.2f, 0.0f,

        -0.3f, -0.3f, 0.0f,
        -0.2f, -0.2f, 0.0f,
        -0.3f, -0.2f, 0.0f,

        // «·⁄Ã·… «·Ì„‰Ï
         0.2f, -0.3f, 0.0f,
         0.3f, -0.3f, 0.0f,
         0.3f, -0.2f, 0.0f,

         0.2f, -0.3f, 0.0f,
         0.3f, -0.2f, 0.0f,
         0.2f, -0.2f, 0.0f
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        int xLocation = glGetUniformLocation(shaderProgram, "xOffset");
        glUniform1f(xLocation, carPosition);

        int colorLocation = glGetUniformLocation(shaderProgram, "ourColor");

        glBindVertexArray(VAO);

        // Ã”„ «·”Ì«—… (√“—ﬁ)
        glUniform4f(colorLocation, 0.2f, 0.6f, 0.8f, 1.0f);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // «·⁄Ã·«  (√”Êœ)
        glUniform4f(colorLocation, 0.0f, 0.0f, 0.0f, 1.0f);
        glDrawArrays(GL_TRIANGLES, 6, 12);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}