#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "../Header/Util.h"
#include "../Header/Renderer.h"
#include "../Header/Track.h"
#include "../Header/Vehicle.h"

static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS) return;       // reaguj samo na pritisak, ne na drzanje
    if (key == GLFW_KEY_SPACE) addPassenger();
    if (key == GLFW_KEY_ENTER) startRide();
    if (key >= GLFW_KEY_1 && key <= GLFW_KEY_8) signalSick(key - GLFW_KEY_1);
}

static void mouseCallback(GLFWwindow* window, int button, int action, int mods)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return;

    double mx, my;
    int w, h;
    glfwGetCursorPos(window, &mx, &my);
    glfwGetWindowSize(window, &w, &h);
    handleClick((float)mx, (float)(h - my));
}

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

	// Registracija callback funkcija za tastaturu i mis
    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseCallback);

    if (glewInit() != GLEW_OK) return endProgram("GLEW initialization failed.");

    initRenderer(mode->width, mode->height);

	// Kreiranje pruge
    buildTrack(mode->width, mode->height);

	// Ucitavanje tekstura
    unsigned int passengerTex = loadImageToTexture("Textures/passenger.png");
    unsigned int beltTex = loadImageToTexture("Textures/seatbelt.png");
    unsigned int nameTex = loadImageToTexture("Textures/nametag.png");

    // Kursor sa slikom sina
    GLFWcursor* cursor = loadImageToCursor("Textures/cursor.png");
    if (cursor) glfwSetCursor(window, cursor);

	// Inicijalizacija vozila sa teksturama putnika i pojasa
    initVehicle(passengerTex, beltTex);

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
		if (dt > 0.05f) dt = 0.05f; // limit za izbjegnemo velike skokove ako je program bio pauziran ili je frejm trajao dugo
        lastTime = frameStart;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        updateVehicle(dt); 

        // update(dt) and draw calls will go here in the next steps
        glClear(GL_COLOR_BUFFER_BIT);

		// Crtanje pruge
        drawTrack();

		// Crtanje vozila sa putnicima i pojasevima
        drawVehicle();

        // Tabla sa imenom u gornjem desnom uglu, poluprovidna (alfa 0.5)
        drawTexturedRect(mode->width - 400 - 20, mode->height - 100 - 20, 400, 100, nameTex, 1, 1, 1, 0.5f);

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