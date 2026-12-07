#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include "cs3113.h"

// Shader class from lecture
class ShaderProgram
{
private:
    Shader mShader;
    bool   mIsLoaded = false;

    static constexpr int NOT_LOADED = -1;   // Uniform not found

public:
    ShaderProgram();
    ~ShaderProgram();

    bool load(const std::string &vertexPath, const std::string &fragmentPath);
    void unload();

    void begin();   // Start drawing with the shader
    void end();     // Stop drawing with the shader

    void setVector2(const std::string &name, Vector2 value);
    void setFloat(const std::string &name, float value);
    void setInt(const std::string &name, int value);

    Shader &getShader() { return mShader; }
    bool    isLoaded() const { return mIsLoaded; }
};

#endif // SHADER_PROGRAM_H
