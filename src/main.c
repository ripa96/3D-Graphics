#define SDL_MAIN_USE_CALLBACKS 1
#define STB_IMAGE_IMPLEMENTATION

#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include "shader.h"
#include "data.h"


#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 768

static SDL_Window *window;
static SDL_GLContext gOpenGLContext;

uint32_t VBO2;
uint32_t VAO2;
uint32_t EBO;

Shader shaderProgram2;

typedef struct{
    uint32_t texture1;
    uint32_t texture2; 
} Container;

Container container;

float mixer = 0.0;



SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv){
    
    // SETUP

    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Error initializing SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);


    window = SDL_CreateWindow(
        "TutorialOpenGL",
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE
    );

    if(!window){
        SDL_Log("Error creating window: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    
    gOpenGLContext = SDL_GL_CreateContext(window);
    
    if(!gOpenGLContext){
        SDL_Log("OpenGL context not available: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        SDL_Log("Failed to initialize GLAD");
        return SDL_APP_FAILURE;
    }

    // ---- FLAGS

    glEnable(GL_DEPTH_TEST);  


    // CREATE SHADER PROGRAM

    shaderProgram2 = createShader("shaders/vshader1.vs", "shaders/fshader2.fs");

 
    // SET UP VERTEX DATA AND BUFFERS AND CONFIGURE VERTEX ATTRIBUTES

    glGenBuffers(1, &VBO2);

    glGenVertexArrays(1, &VAO2);

    glGenBuffers(1, &EBO);


    //  For rectangle 

    glBindVertexArray(VAO2);

    glBindBuffer(GL_ARRAY_BUFFER, VBO2);  
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);


    // kinda useless but idk
    printf("%s\n", glGetString(GL_VERSION));
    printf("%s\n", glGetString(GL_RENDERER));

    int nrAttributes;
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
    printf("%d\n", nrAttributes);

    // TEXTURE LOADING

    loadTextureJPG(&container.texture1, "../container.jpg");
    loadTexturePNG(&container.texture2, "../awesomeface.png");

    shaderUse(&shaderProgram2);
    shaderSetInt(&shaderProgram2, "texture1", 0);
    shaderSetInt(&shaderProgram2, "texture2", 1);

    return SDL_APP_CONTINUE;
}

// ----------------------- EVENTS ---------------------------------------------

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    switch (event->type)
    {
    case SDL_EVENT_QUIT:
        return SDL_APP_SUCCESS;
        break;
    
    case SDL_EVENT_KEY_DOWN:
        if (event->key.scancode == SDL_SCANCODE_ESCAPE) return SDL_APP_SUCCESS;
        if (event->key.scancode == SDL_SCANCODE_UP){
            mixer += 0.1;  
            shaderSetFloat1f(&shaderProgram2, "mixer", mixer);
        }
        if (event->key.scancode == SDL_SCANCODE_DOWN){
            mixer -= 0.1;  
            shaderSetFloat1f(&shaderProgram2, "mixer", mixer);
        }
        break;

    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        glViewport(0, 0, w, h);
    }
    

    return SDL_APP_CONTINUE;
}

// ------------------------- MAIN ----------------------------------------------------------------


SDL_AppResult SDL_AppIterate(void *appstate){
    
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, container.texture1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, container.texture2);

    shaderUse(&shaderProgram2); 


    
    
    mat4 view;
    glm_mat4_identity(view);
    glm_translate(view, (vec3){0.0f, 0.0f, -3.0f});

    mat4 projection;
    glm_mat4_identity(projection);
    glm_perspective(glm_rad(45.0f), (float) WINDOW_WIDTH/ (float) WINDOW_HEIGHT, 0.1f, 100.0f, projection);


    
    uint32_t viewLoc = glGetUniformLocation(shaderProgram2.ID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, (float *)view);

    uint32_t projectionLoc = glGetUniformLocation(shaderProgram2.ID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, (float *)projection);


    // --- Render
    glBindVertexArray(VAO2);
   

    for(int i = 0; i < 10; i++){

        mat4 model; 
        glm_mat4_identity(model);

        glm_translate(model, cubePositions[i]);
        float angle = 20.0f * (i+1) * SDL_GetTicks() / 1000.0f; 

        glm_rotate(model, glm_rad(angle), (vec3){1.0f, 0.3f, 0.5f});
        
        uint32_t modelLoc = glGetUniformLocation(shaderProgram2.ID, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (float *)model);
        
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    
    
    SDL_GL_SwapWindow(window);


    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result){

    glDeleteVertexArrays(1, &VAO2);
    glDeleteBuffers(1, &VBO2);
    glDeleteBuffers(1, &EBO);
    SDL_GL_DestroyContext(gOpenGLContext);  
    SDL_DestroyWindow(window);
    window = NULL;
    SDL_Quit();
}
