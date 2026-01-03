#include "shader.h"

// HELPER FUNCTION FOR READING FILE
static char* readFile(const char* path) {

    FILE* file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: %s\n", path);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    uint64_t length = ftell(file);
    rewind(file);

    char* buffer = (char*)malloc(length+1);
    if(!buffer) {
        fclose(file);
        fprintf(stderr, "ERROR::SHADER::MEMORY_ALLOCATION_FAILED\n");
        return NULL;
    }

    fread(buffer, 1, length, file);
    buffer[length] = '\0';
    fclose(file);

    return buffer;
}

// HELPER FUNCTION FOR CHECKING COMPILE ERRORS
static void checkCompileErrors(uint32_t shader, const char *type){
    int success;
    char infoLog[1024];
    if(type != "PROGRAM"){
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            fprintf(stderr, "ERROR::SHADER_COMPILATION_ERROR of type: %s\n%s\n", type, infoLog);
        }
    }
    else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            fprintf(stderr, "ERROR::PROGRAM_LINKING_ERROR of type: %s\n%s\n", type, infoLog);
        }
    }
};

// MAIN FUNCTION -- CREATING SHADER
Shader createShader(const char* vertexPath, const char* fragmentPath){
    
    Shader shader;
    
    char* vertexCode = readFile(vertexPath);
    char* fragmentCode = readFile(fragmentPath);

    if (!vertexCode || !fragmentCode){
        shader.ID = 0;
        free(vertexCode);
        free(fragmentCode);
        return shader;
    }

    uint32_t vertex, fragment;
    
    // VERTEX SHADER
    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, (const char**)&vertexCode, NULL);
    glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");

    // FRAGMENT SHADER
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, (const char**)&fragmentCode, NULL);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");

    // SHADER PROGRAM
    shader.ID = glCreateProgram();
    glAttachShader(shader.ID, vertex);
    glAttachShader(shader.ID, fragment);
    glLinkProgram(shader.ID);
    checkCompileErrors(shader.ID, "PROGRAM");

    // CLEANUP
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    free(vertexCode);
    free(fragmentCode);

    return shader;
}

// ACTIVATING THE SHADER (IN 4 WAYS)
void shaderUse(const Shader* shader){
    glUseProgram(shader->ID);
}

void shaderSetBool(const Shader* shader, const char* name, int value){
    glUniform1i(glGetUniformLocation(shader->ID, name), (int)value);
}

void shaderSetInt(const Shader* shader, const char* name, int value){
    glUniform1i(glGetUniformLocation(shader->ID, name), value);
}

void shaderSetFloat1f(const Shader* shader, const char* name, float value){
    glUniform1f(glGetUniformLocation(shader->ID, name), value);
}

void shaderSetFloat4f(const Shader* shader, const char* name, float value1, float value2, float value3, float value4){
    glUniform4f(glGetUniformLocation(shader->ID, name), value1, value2, value3, value4);
}

void loadTextureJPG(uint32_t* textureID, const char* path){
    
    stbi_set_flip_vertically_on_load(1); // tell stb_image.h to flip loaded texture's on the y-axis.
    glGenTextures(1, textureID);  
    glBindTexture(GL_TEXTURE_2D, *textureID); 

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char *data = stbi_load(path, &width, &height, &nrChannels, 0);
     
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        puts("Failed to load texture");
    }
    stbi_image_free(data);
}

void loadTexturePNG(uint32_t* textureID, const char* path){

    stbi_set_flip_vertically_on_load(1); // tell stb_image.h to flip loaded texture's on the y-axis.
    glGenTextures(1, textureID);  
    glBindTexture(GL_TEXTURE_2D, *textureID); 

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char *data = stbi_load(path, &width, &height, &nrChannels, 0);
     
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        puts("Failed to load texture");
    }
    stbi_image_free(data);
}