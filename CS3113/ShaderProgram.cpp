#include "ShaderProgram.h"
#include <cstdio>

ShaderProgram::ShaderProgram() : mShader{}, mIsLoaded{ false } {}

ShaderProgram::~ShaderProgram() { unload(); }

bool ShaderProgram::load(const std::string &vertexPath, const std::string &fragmentPath)
{
    unload();   // In case one was already loaded

    mShader = LoadShader(vertexPath.c_str(), fragmentPath.c_str());

    // If the files don't load, raylib gives back its default shader
    mIsLoaded = mShader.id != rlGetShaderIdDefault();

    if (mIsLoaded) printf("Shader loaded: %s, %s\n", vertexPath.c_str(), fragmentPath.c_str());
    else           printf("Shader failed to load: %s, %s\n", vertexPath.c_str(), fragmentPath.c_str());

    return mIsLoaded;
}

void ShaderProgram::unload()
{
    if (mIsLoaded) UnloadShader(mShader);
    mShader   = {};
    mIsLoaded = false;
}

void ShaderProgram::begin()
{
    if (mIsLoaded) BeginShaderMode(mShader);
}

void ShaderProgram::end()
{
    if (mIsLoaded) EndShaderMode();
}

void ShaderProgram::setVector2(const std::string &name, Vector2 value)
{
    if (!mIsLoaded) return;
    int location = GetShaderLocation(mShader, name.c_str());
    if (location != NOT_LOADED) SetShaderValue(mShader, location, &value, SHADER_UNIFORM_VEC2);
}

void ShaderProgram::setFloat(const std::string &name, float value)
{
    if (!mIsLoaded) return;
    int location = GetShaderLocation(mShader, name.c_str());
    if (location != NOT_LOADED) SetShaderValue(mShader, location, &value, SHADER_UNIFORM_FLOAT);
}

void ShaderProgram::setInt(const std::string &name, int value)
{
    if (!mIsLoaded) return;
    int location = GetShaderLocation(mShader, name.c_str());
    if (location != NOT_LOADED) SetShaderValue(mShader, location, &value, SHADER_UNIFORM_INT);
}
