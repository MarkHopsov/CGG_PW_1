#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "openglbase.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Практическая работа №1 - Три треугольника");
    resize(800, 600);

    // Создаем кастомный OpenGL виджет
    OpenGLBase *glWidget = new OpenGLBase(this);

    // Создаем layout и добавляем виджет
    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->addWidget(glWidget);

    setCentralWidget(central);
}

MainWindow::~MainWindow()
{
    delete ui;
}
