#pragma once

#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stb_image.h"


typedef struct Shader {
    uint32_t ID;
} Shader;


// Function declarations
Shader createShader(const char* vertexPath, const char* fragmentPath);
void shaderUse(const Shader* ID);
void shaderSetBool(const Shader* ID, const char* name, int value);
void shaderSetInt(const Shader* ID, const char* name, int value);
void shaderSetFloat1f(const Shader* ID, const char* name, float value);
void shaderSetFloat4f(const Shader* shader, const char* name, float value1, float value2, float value3, float value4);
void loadTextureJPG(uint32_t* textureID, const char* path);
void loadTexturePNG(uint32_t* textureID, const char* path);
