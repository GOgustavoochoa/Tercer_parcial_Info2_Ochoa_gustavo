#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <math.h>
#include <QDebug>
#include <QTimer>
#include <cstdio>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    //funciones utiles:
    void Guardar_en();

public slots:
    void lectura_archivo();
    void ploteo();
    void guardar_prueba();


private:
    Ui::MainWindow *ui;
    //variables del programa:
    QVector<float> cordx2, cordy2, tiempo2, bateria2;
    QVector<double> cordx, cordy, tiempo, bateria;
    int n_lecturas=0;
};
#endif // MAINWINDOW_H
