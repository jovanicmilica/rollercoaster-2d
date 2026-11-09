#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "../Header/Util.h"
#include "../Header/Renderer.h"

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Fullscreen: pass the monitor to glfwCreateWindow and use its resolution
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Roller Coaster", monitor, NULL);
    if (window == NULL) return endProgram("Window creation failed.");
    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK) return endProgram("GLEW initialization failed.");

    initRenderer(mode->width, mode->height);

    glfwSwapInterval(0); // turn off vsync, our own limiter controls the frame rate

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.2f, 0.8f, 0.6f, 1.0f);

    const double targetFrameTime = 1.0 / 75.0;
    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        double frameStart = glfwGetTime();
        float dt = (float)(frameStart - lastTime); // seconds since previous frame
        lastTime = frameStart;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        // update(dt) and draw calls will go here in the next steps
        glClear(GL_COLOR_BUFFER_BIT);

        drawRect(100, 100, 300, 200, 1.0f, 0.0f, 0.0f, 1.0f);   // crveni, neprovidan
        drawRect(250, 150, 300, 200, 0.0f, 0.0f, 1.0f, 0.5f);   // plavi, poluprovidan

        glfwSwapBuffers(window);
        glfwPollEvents();

        // Frame limiter: wait until 1/75 s has passed since the frame started
        while (glfwGetTime() - frameStart < targetFrameTime) {}
    }

    glfwDestroyWindow(window);
    destroyRenderer();
    glfwTerminate();
    return 0;
}