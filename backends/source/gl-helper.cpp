/*
MIT License
Copyright (c) 2024 - 2027 René Amthor (tobid7)

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
 */

#if defined(PD_ENABLE_OPENGL2) || defined(PD_ENABLE_OPENGL3)
#include <glad/glad.h>

#include <pd_system/gl-helper.hpp>

namespace PD {
namespace GL {
static GLuint compileShader(const char* src, GLenum type) {
  GLuint shader = glCreateShader(type);
  glShaderSource(shader, 1, &src, nullptr);
  glCompileShader(shader);

  GLint success;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(shader, 512, nullptr, infoLog);
    PD::Log(PD::LogLevel::Error, "Shader Compilation Error: {}", infoLog);
  }

  return shader;
}
u32 CreateShaderProgram(const char* vert, const char* frag) {
  GLuint vertexShader = compileShader(vert, GL_VERTEX_SHADER);
  GLuint fragmentShader = compileShader(frag, GL_FRAGMENT_SHADER);

  GLuint shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);

  GLint success;
  glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
    PD::Log(PD::LogLevel::Error, "Shader Program Linking Error: {}", infoLog);
  }

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  if (success) PDLOG("Shader [{}] compiled successfully", shaderProgram);

  return shaderProgram;
}
static std::string __gl_getstring(GLenum e) {
  auto s = glGetString(e);
  return s ? std::string((const char*)s) : "Unknown";
}
void BuildDeviceInfo(PD::GfxDeviceInfo& info) {
  info.Vendor = __gl_getstring(GL_VENDOR);
  info.Renderer = __gl_getstring(GL_RENDERER);
  info.Version = __gl_getstring(GL_VERSION);
}
}  // namespace GL
}  // namespace PD
#endif
