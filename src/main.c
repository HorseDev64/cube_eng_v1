#include <linux/limits.h>
#define WINDOW_IMPLEMENTATION
#define DIR_IMPLEMENT
#include <graphics.h>
#include <os/curdir.h>
#include <read_shader.h>
#include <stdbool.h>
#include <stdio.h>
#include <window.h>

void init_shader_dirs(char *result_shader_dir, const char *relative_dir)
{
    printf("root directory: %s \n", _root);
    int count = 0;

    for(int i = 0; i < path_count; i++)
    {

        if(!count && _root[i] == '\0')
        {
            result_shader_dir[i] = '/';
            printf("current character: %c || index: %i\n", result_shader_dir[i], i);
            count = i + 1;
            continue;
        }

        if(!count)
        {
            printf("count has NOT been activated current I: %i\n", i);
            result_shader_dir[i] = _root[i];
        }
        else
        {
            printf("count now its different\n");
            result_shader_dir[i] = relative_dir[i - count];
        }
        if(result_shader_dir[i] == '\0')
        {
            break;
        }
    }
    printf("vertex directory: %s \n", result_shader_dir);
}

void check_shader_compilation(unsigned int shader, char *name)
{
    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        printf("ERROR: compiling %s shader: \n %s\n", name, infoLog);
    }
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {

        glfwSetWindowShouldClose(window, true);
    }
}

int main()
{

    //================INITIAL CONFIG=======================
    //
    //
    initRoot();
    char vertex_dir[PATH_MAX];
    init_shader_dirs(vertex_dir, "src/shaders/vertex_shader.glsl\0");

    glfw_hints();
    GLFWwindow *window = genWindow(
        800, 600, "test"); // maybe this is a little too much
                           // abstraction but i wanted a clean main so yeah
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("failed to load opengl functions (glad is sad :(\n");
    }

    glViewport(0, 0, 800, 600);

    //=============================================

    // PENDINchar t_vertex_src[get_file_size()];
    // get_shader_code(t_vertex_src, get_file_size());
    const char *vertex_src = "a"; // t_vertex_src;

    float vertices[] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f,
                        0.0f,  0.0f,  0.5f, 0.0f};

    printf("CODE: %s\n", vertex_src);

    while(!glfwWindowShouldClose(window))
    {
        processInput(window);
        glClearColor(0.2f, 0.2f, 0.4f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
