#ifndef OPENGLBASE_H
#define OPENGLBASE_H

#include <QWidget>
#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>

class OpenGLBase : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT

public:
    explicit OpenGLBase(QWidget *parent = nullptr);

private:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;

    // Шейдерные программы для трех треугольников
    GLuint shader_programme1;
    GLuint shader_programme2;
    GLuint shader_programme3;

    GLuint vao;
    GLuint vbo;
};

#endif // OPENGLBASE_H
