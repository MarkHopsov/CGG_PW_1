#include "openglbase.h"
#include <QDebug>

OpenGLBase::OpenGLBase(QWidget *parent)
    : QOpenGLWidget(parent)
{
}

void OpenGLBase::initializeGL()
{
    initializeOpenGLFunctions();
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

    // Вершины для трех треугольников
    GLfloat points[] = {
        // Первый треугольник (верхний)
        -0.5f,  0.7f, 0.0f,
        0.0f,  0.7f, 0.0f,
        -0.25f, 0.9f, 0.0f,

        // Второй треугольник (левый нижний)
        -0.9f, -0.7f, 0.0f,
        -0.6f, -0.7f, 0.0f,
        -0.75f,-0.3f, 0.0f,

        // Третий треугольник (правый нижний)
        0.6f, -0.7f, 0.0f,
        0.9f, -0.7f, 0.0f,
        0.75f,-0.3f, 0.0f
    };

    // Создание VBO и загрузка данных
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);

    // Создание VAO
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

    // ===== ШЕЙДЕРЫ ДЛЯ ПЕРВОГО ТРЕУГОЛЬНИКА (бирюзовый) =====
    const char* vertex_shader1 =
        "#version 330 core\n"
        "in vec3 vp;"
        "void main() {"
        "   gl_Position = vec4(vp, 1.0);"
        "}";

    const char* fragment_shader1 =
        "#version 330 core\n"
        "out vec4 frag_colour;"
        "void main() {"
        "   frag_colour = vec4(0.19, 0.84, 0.78, 1.0);" // бирюзовый
        "}";

    GLuint vs1 = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs1, 1, &vertex_shader1, nullptr);
    glCompileShader(vs1);

    GLuint fs1 = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs1, 1, &fragment_shader1, nullptr);
    glCompileShader(fs1);

    shader_programme1 = glCreateProgram();
    glAttachShader(shader_programme1, fs1);
    glAttachShader(shader_programme1, vs1);
    glLinkProgram(shader_programme1);

    // ===== ШЕЙДЕРЫ ДЛЯ ВТОРОГО ТРЕУГОЛЬНИКА (красный) =====
    const char* fragment_shader2 =
        "#version 330 core\n"
        "out vec4 frag_colour;"
        "void main() {"
        "   frag_colour = vec4(1.0, 0.0, 0.0, 1.0);" // красный
        "}";

    GLuint vs2 = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs2, 1, &vertex_shader1, nullptr); // тот же вершинный шейдер
    glCompileShader(vs2);

    GLuint fs2 = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs2, 1, &fragment_shader2, nullptr);
    glCompileShader(fs2);

    shader_programme2 = glCreateProgram();
    glAttachShader(shader_programme2, fs2);
    glAttachShader(shader_programme2, vs2);
    glLinkProgram(shader_programme2);

    // ===== ШЕЙДЕРЫ ДЛЯ ТРЕТЬЕГО ТРЕУГОЛЬНИКА (зеленый) =====
    const char* fragment_shader3 =
        "#version 330 core\n"
        "out vec4 frag_colour;"
        "void main() {"
        "   frag_colour = vec4(0.0, 1.0, 0.0, 1.0);" // зеленый
        "}";

    GLuint vs3 = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs3, 1, &vertex_shader1, nullptr); // тот же вершинный шейдер
    glCompileShader(vs3);

    GLuint fs3 = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs3, 1, &fragment_shader3, nullptr);
    glCompileShader(fs3);

    shader_programme3 = glCreateProgram();
    glAttachShader(shader_programme3, fs3);
    glAttachShader(shader_programme3, vs3);
    glLinkProgram(shader_programme3);

    // Удаляем шейдеры после линковки
    glDeleteShader(vs1);
    glDeleteShader(fs1);
    glDeleteShader(vs2);
    glDeleteShader(fs2);
    glDeleteShader(vs3);
    glDeleteShader(fs3);

    qDebug() << "OpenGL initialized successfully with three triangles";
}

void OpenGLBase::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Рисуем первый треугольник (бирюзовый)
    glUseProgram(shader_programme1);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // Рисуем второй треугольник (красный)
    glUseProgram(shader_programme2);
    glDrawArrays(GL_TRIANGLES, 3, 3);

    // Рисуем третий треугольник (зеленый)
    glUseProgram(shader_programme3);
    glDrawArrays(GL_TRIANGLES, 6, 3);
}

void OpenGLBase::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}
