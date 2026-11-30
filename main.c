#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <stdlib.h>
#include <stdio.h>

static SDL_Window *window = NULL;
static SDL_Renderer* renderer = NULL;

GLuint gVBO;
GLuint gIBO;


SDL_AppResult SDL_AppInit(void **appState, int argc, char** argv) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, 2 );
    SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, 1 );
    
    if (!(window = SDL_CreateWindow("FrayA", 640, 480, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL))) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_GLContext glContext = SDL_GL_CreateContext(window);
    if (!glContext) {
        printf("OpenGL context can't be created! SDL error: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // TODO: implémenter VSync
    
    // Initialize Projection Matrix
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    // Initialize Modelview Matrix
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    //////// Create Geometry ////////
    // Clear color buffer
    glClearColor(0., 0., 0., 1.);

    // // VBO data
    // GLfloat vertexData[] = {
    //     -0.5f, -0.5f,
    //      0.5f, -0.5f,
    //      0.5f,  0.5f,
    //     -0.5f,  0.5f,
    // };

    // // IBO data
    // GLuint indexData[] = { 0, 1, 2, 3 };

    // // Create VBO
    // glGenBuffers(1, &gVBO);
    // glBindBuffer(GL_ARRAY_BUFFER, gVBO);
    // glBufferData(GL_ARRAY_BUFFER, 2 * 4 * sizeof(GLfloat), vertexData, GL_STATIC_DRAW);

    // // Create IBO
    // glGenBuffers(1, &gIBO);
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gIBO);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, 4 * sizeof(GLuint), indexData, GL_STATIC_DRAW);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appState) {

    const double now = ((double)SDL_GetTicks()) / 1000.0;  /* convert from milliseconds to seconds. */
    
    // Clear color buffer
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_QUADS);
        glVertex2f(-0.5f, -0.5f);
        glVertex2f(0.5f, -0.5f);
        glVertex2f(0.5f, 0.5f);
        glVertex2f(-0.5f, 0.5f);
    glEnd();

    // Set index data and render
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gIBO);
    // glDrawElements(GL_TRIANGLE_FAN, 4, GL_UNSIGNED_INT, NULL);
    
    SDL_GL_SwapWindow(window);
    
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

SDL_AppResult SDL_AppEvent(void *appState, SDL_Event *event) {

    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
    
}

void SDL_AppQuit(void *appState, SDL_AppResult result) {

}
