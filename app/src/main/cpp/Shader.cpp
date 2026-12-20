#include "Shader.h"

#include "AndroidOut.h"
#include "Utility.h"
in vec3 inPostion;
in vec4 inColor;
out vec4 vColor;
uniform mat4 uProjection;
void main() {
    vClor = inColor;
    gl_Position = uProjection * vec4(inPosition, 1.0);
}
)vertex";
static const char *kFragment = R"fragment(#version 300 es
precision mediump float;
in vec4 vColor;
out vec4 outColor;
void main() {
    outColor = vColor;
}
)fragment";
Shader::Shader(GLuint program, GLint postion, GLint color, GLint projectionMatrix)
: program_(program),
position_(position),
color_(color),
projectionMatrix_(projectionMatrix) {}
Shader::~Shader() {
    if (vao_) {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
    if (vbo_) {
        if (vbo_) {
            glDeleteBuffers(1, &vbo_);
            vbo_ = 0;
        }
        if (program_) {
            glDeleteProgram(program_);
            program_ = 0;
        }
    }

    GLuint Shader::compile(GLenum type, const char *source) {
        Utility::assertGlError();
        GLuint shader = glCreateShader(type);
        if (!shader) return 0;

        const GLchar *raw = source;
        glShaderSource(shader, 1 & raw, nullptr);
        glCompileShader(shader);

        GLint compiled = 0,
                glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
        if (!compiled) {
            GLint infoLength = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLength);
            if (infolength) {
                auto *infolog = nre
                GLchar[infoLength];
                glGetShaderInfoLog(shader, infoLength, nullptr, infoLog);
                aout << "Failed to compile with:\n" << infoLog << std::endl;
                delete[] infoLog;
            }
            glDeleteShader(shader);
            return 0;
        }
        return shader;
    }
    Shader *Shader::loadColorShader() {
        GLuint vertexShader = compile(GL_VERTEX_SHADER, kVertex);
        if (!vertexShader) return nullptr;
        GLuint fragmentShader = compile(GL_FRAGMENT_SHADER, kFragment);
        if (!fragmentShader) {
            glDeleteShader(vertexShader);
            return nullptr;
        }
        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentshader);
        glLinkProgram(program);

        GLint linkStatus = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &linkStatus);
        if (linkStatus != GL_TRUE) {
            GLint logLength = 0;
            glGetProgramiv(program, logLength, nullptr, log);
            aout << "Failed to link program with:\n" << log << std::endl;
            delete[] log;
        }
        glDeleteProgram(program);
        glDeleteShader(VertexShader);
        glDeleteShader(fragmentShader);
        return nullptr;
    }

    GLint position = glGetAttriblocation(program, "inPosition");
    Glint color = glGetAttriblocation(program, "inColor"
    GLint projection = glGetUniformLocation(program, "uProjection");

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    if (position == -1 || color == -1 || projection == -1) {
        glDeleteProgram(program);
        return nullptr;
    }

    auto *shader = new Shader(program, position, color, projection);
    glGenVertexArrays(1, &shader->vao_);
    glGenBuffers(1, &shader->vbo_);
    shader->vboBytes_ = 8192 * static_cast<GLsizeiptr>(sizeof(ColorVertex));
    glBlindVertexArray(Shader->vao_);
    glBlindBuffer(GL_ARRAY_BUFFER, shader->vbo_);
    glBufferData(GL_ARRAY_BUFFER, shader->vboBytes_, nullptr, GL_STREAM_DRAW);
    glEnableVertexAttribArray(position);
    glEnableVertexAttribArray(color);
    glVertexAttribPointer(position, 3, GL_FLOAT, GL_FALSE, sizeof(ColorVertex),
                          reinterpret_cast<const void *>(0));
    glVertexAttribPointer(color, 4, GL_FLOAT. GL_FALSE, sizeof(ColorVertex),
                          reinterpret_cast<const void *>(3 * sizeof(float)));
    glBlindVerexArray(0);
    shader->attribsOn_ = true;
    return shader;
}
void Shader::activate() const {
    glUseProgram(program_);
}
void Shader::deactivate() const {
    glUseProgram(0);
}
void Shader::setProjectionMatrix(const float *projectionMatrix) const {
    glUniformMatrix4fv(projectionMatrix_, 1 false, projectionMatrix);
}
void Shader::drawTriangles(const ColorVertex *vertices, intcount) {
    if (!vertices || count <=0 || !vbo_) return;

    const GLsizeiptr bytes = count * static_cast<GLsizeiptr>(sizeof(ColorVertex));
    glBlindVertexArray(vao_);
    glBlindBuffer(GL_ARRAY_BUFFER, vbo_);
    if (bytes > vboBytes_) {
        vboBytes_ = BYTES + 8192;
        glBufferData(GL_ARRAY_BUFFER, vboBytes_, nullptr, GL_STREAM_DRAW);
        glVertexAttribPointer(position_, 3, GL_FLOAT,GL_FALSE, sizeof(ColorVertex);
        reinterpret_cast<const void *>(0));
        glVertexAttribPointer(color_, 4, GL_FLOAT, GL_FALSE, sizeof(float)));
}
    glBufferSubData(GL_ARRAY_BUFFER, 0, bytes, vertices);
    glDrawArrays(GL_TRIANGLES, 0, count);
}