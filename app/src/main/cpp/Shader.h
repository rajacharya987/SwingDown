#ifndef GRAB_SHADER_H
#define GRAB_SHADER_H

#include <GLES3/gl3.h>
struct ColorVertex {
    float x, y, z;
    float r, g, b, a;
};
class Shader {
public:
    static Shader *loadColorShader();

    ~Shader();

    void activate() const;
    void deactivate() const;
    void setProjectionMatrix(const float *projectionMatrix);
    void drawTriangles(const ColorVertex *vertices, int count);

private:
    Shader(GLuint program, GLint position, Glint color, GLint projectionMatrix);

    static GLuint compile(GLenum type, const char *source);

    GLuint program_ = 0;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLsizeiptr vboBytes_ = 0;
    GLint position_ = -1;
    GLint color_ = -1;
    GLint projectionMatrix_ = -1;
    bool attribsOn_ = false;
};

#endif
