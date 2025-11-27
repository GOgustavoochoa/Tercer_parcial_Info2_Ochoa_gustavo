#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "muParser.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->plot_cordx->legend->setVisible(true);
    ui->plot_cordx->legend->setBrush(QBrush(QColor(255,255,255,200)));
    ui->plot_cordx->legend->setBorderPen(QPen(Qt::black));

    ui->plot_cordy->legend->setVisible(true);
    ui->plot_cordy->legend->setBrush(QBrush(QColor(255,255,255,200)));
    ui->plot_cordy->legend->setBorderPen(QPen(Qt::black));

    ui->plot_bateria->legend->setVisible(true);
    ui->plot_bateria->legend->setBrush(QBrush(QColor(255,255,255,200)));
    ui->plot_bateria->legend->setBorderPen(QPen(Qt::black));

    //connects:
    connect(ui->boton_read, SIGNAL(clicked()), this, SLOT(lectura_archivo()));
    connect(ui->boton_plot, SIGNAL(clicked()), this, SLOT(ploteo()));
    connect(ui->boton_guardar, SIGNAL(clicked()), this, SLOT(guardar_prueba()));

}

MainWindow::~MainWindow()
{
    delete ui;
}

////////////////
//funciones:
void MainWindow::Guardar_en(){
    QString nueva_ruta = QFileDialog::getSaveFileName(this, "Seleccionar nombre y ruta", QDir::currentPath(), "Archivos de datos (*.txt);;Todos los archivos(*.*)");

    if(nueva_ruta.isEmpty()){
        QMessageBox::warning(this,"Aviso","Guardado cancelado");
        return;
    }

    FILE *file_write = fopen(nueva_ruta.toStdString().c_str(),"w");
    if(file_write==NULL){
        QMessageBox::warning(this, "Error", "No se pudo abrir el archivo para escribir.");
        return;
    }

    //comienzo con la escritura requerida:
    //ejemplo:

    fprintf(file_write, "TIEMPO:\t\tcordenada x:\n");
    for (int i = 0; i < tiempo.size() ; i++){
        fprintf(file_write, "%f\t%f\n", tiempo[i], cordx[i]);
    }

    fclose(file_write);
    QMessageBox::information(this,"Aviso","Archivo guardado en: " + nueva_ruta);

    ////
    nueva_ruta = QFileDialog::getSaveFileName(this, "Seleccionar nombre y ruta", QDir::currentPath(), "Archivos de datos (*.txt);;Todos los archivos(*.*)");

    if(nueva_ruta.isEmpty()){
        QMessageBox::warning(this,"Aviso","Guardado cancelado");
        return;
    }

    file_write = fopen(nueva_ruta.toStdString().c_str(),"w");
    if(file_write==NULL){
        QMessageBox::warning(this, "Error", "No se pudo abrir el archivo para escribir.");
        return;
    }

    //comienzo con la escritura requerida:
    //ejemplo:

    fprintf(file_write, "TIEMPO:\t\tcordenada y:\n");
    for (int i = 0; i < tiempo.size() ; i++){
        fprintf(file_write, "%f\t%f\n", tiempo[i], cordy[i]);
    }

    fclose(file_write);
    QMessageBox::information(this,"Aviso","Archivo guardado en: " + nueva_ruta);

    ////
    nueva_ruta = QFileDialog::getSaveFileName(this, "Seleccionar nombre y ruta", QDir::currentPath(), "Archivos de datos (*.txt);;Todos los archivos(*.*)");

    if(nueva_ruta.isEmpty()){
        QMessageBox::warning(this,"Aviso","Guardado cancelado");
        return;
    }

    file_write = fopen(nueva_ruta.toStdString().c_str(),"w");
    if(file_write==NULL){
        QMessageBox::warning(this, "Error", "No se pudo abrir el archivo para escribir.");
        return;
    }

    //comienzo con la escritura requerida:
    //ejemplo:

    fprintf(file_write, "TIEMPO:\t\tbateria:\n");
    for (int i = 0; i < tiempo.size() ; i++){
        fprintf(file_write, "%f\t%f\n", tiempo[i], bateria[i]);
    }

    fclose(file_write);
    QMessageBox::information(this,"Aviso","Archivo guardado en: " + nueva_ruta);
}
////////////////
//slots:
void MainWindow::lectura_archivo(){

    FILE *file_selec = fopen("C:\\Users\\Intel\\OneDrive\\Documentos\\INFO2\\Parcial_27_11_25_Ochoa_Gustavo\\registro_dron.dat","rb");
    if(file_selec == NULL){
        QMessageBox::warning(this,"Alerta","Error al abrir el archivo");
        return;
    }

    //

    fseek(file_selec, 0, SEEK_END);
    int tamaño_bytes = ftell(file_selec);
    fseek(file_selec, 0, SEEK_SET);
    n_lecturas=0;
    while(ftell(file_selec) < tamaño_bytes){
        float cordx_aux, cordy_aux, tiempo_aux, bateria_aux;

        fread(&cordx_aux,    sizeof(float), 1, file_selec);
        fread(&cordy_aux,   sizeof(float), 1, file_selec);
        fread(&tiempo_aux, sizeof(float), 1, file_selec);
        fread(&bateria_aux, sizeof(float), 1, file_selec);

        cordx2.append(cordx_aux);
        cordy2.append(cordy_aux);
        tiempo2.append(tiempo_aux);
        bateria2.append(bateria_aux);
        n_lecturas++;
    }
    //
    qDebug()<<"Tamaño vectores: "<<n_lecturas;


    fclose(file_selec);
    //conversion de float a double cuando voy a plotearlo con conversion implicita
}

void MainWindow::ploteo(){
    //bucles de conversion de float a double para poder hacer el correcto ploteo
    cordx.resize(n_lecturas);
    cordy.resize(n_lecturas);
    tiempo.resize(n_lecturas);
    bateria.resize(n_lecturas);

    for(int i=0; i<n_lecturas; i++){
        cordx[i] = (double)cordx2[i];
        cordy[i] = (double)cordy2[i];
        tiempo[i] = (double)tiempo2[i];
        bateria[i] = (double)bateria2[i];
    }

    ui->plot_cordx->addGraph();
    ui->plot_cordx->graph(0)->setName("Cordenada x");
    ui->plot_cordx->graph(0)->setData(tiempo, cordx);
    ui->plot_cordx->graph(0)->setPen(QPen(Qt::green));

    ui->plot_cordy->addGraph();
    ui->plot_cordy->graph(0)->setName("Cordenada y");
    ui->plot_cordy->graph(0)->setData(tiempo, cordy);
    ui->plot_cordy->graph(0)->setPen(QPen(Qt::blue));

    ui->plot_bateria->addGraph();
    ui->plot_bateria->graph(0)->setName("Bateria");
    ui->plot_bateria->graph(0)->setData(tiempo, bateria);
    ui->plot_bateria->graph(0)->setPen(QPen(Qt::red));

    ui->plot_cordx->rescaleAxes();
    ui->plot_cordy->rescaleAxes();
    ui->plot_bateria->rescaleAxes();

    ui->plot_cordx->replot();
    ui->plot_cordy->replot();
    ui->plot_bateria->replot();
}

void MainWindow::guardar_prueba(){
    Guardar_en();
}
