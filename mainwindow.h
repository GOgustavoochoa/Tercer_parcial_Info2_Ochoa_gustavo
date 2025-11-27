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
    double integral_wvector_lim(QVector<double> *x_rec,
                              QVector<double> *y_rec,
                              double xmin, double xmax);
    double linealizar(QVector<double> *x, QVector<double> *y, int n, double x_obj);

public slots:
    void lectura_archivo();
    void ploteo();
    void guardar_prueba();
    void calculo_energia();
    void calculo_imagenes();
    void updates_ui();


private:
    Ui::MainWindow *ui;
    //variables del programa:
    QTimer reloj;
    QVector<float> cordx2, cordy2, tiempo2, bateria2;
    QVector<double> cordx, cordy, tiempo, bateria;
    int n_lecturas=0;
    int bandera=0;
};
#endif // MAINWINDOW_H
