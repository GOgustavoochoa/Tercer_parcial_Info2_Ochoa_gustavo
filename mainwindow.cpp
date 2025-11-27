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
    connect(ui->boton_area, SIGNAL(clicked()), this, SLOT(calculo_energia()));
    connect(ui->boton_calcTiempo, SIGNAL(clicked()), this, SLOT(calculo_imagenes()));

    reloj.start(1000);
    connect(&reloj, SIGNAL(timeout()), this, SLOT(updates_ui()));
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

double MainWindow::linealizar(QVector<double> *x, QVector<double> *y, int n, double x_obj){
    if (x_obj < (*x)[0] || x_obj > (*x)[n-1]) {
        QMessageBox::warning(nullptr, "Error", "El valor solicitado está fuera del dominio.");
        return NULL;
    }

    int i=0;
    for (i = 0; i<n-1; i++) {
        if (x_obj >= (*x)[i] && x_obj <= (*x)[i+1]){
            break;
        }
    }

    double x1 = (*x)[i];
    double x2 = (*x)[i+1];
    double y1 = (*y)[i];
    double y2 = (*y)[i+1];

    double pendiente = (y2 - y1) / (x2 - x1);
    double y_lin = y1 + pendiente * (x_obj - x1);

    return y_lin;
}

double MainWindow::integral_wvector_lim(QVector<double> *x_rec,
                                        QVector<double> *y_rec,
                                        double xmin, double xmax){

    int n = x_rec->size();

    //VerificaciOn de dominio
    if (xmin < (*x_rec)[0] || xmax > (*x_rec)[n-1] || xmin >= xmax) {
        QMessageBox::warning(nullptr, "Error", "Los límites están fuera del dominio.");
        return NULL;
    }

    //Encontrar indices
    int i_min = 0;
    while (i_min < n-1 && (*x_rec)[i_min+1] < xmin){
        i_min++;
    }

    int i_max = i_min;
    while (i_max < n-1 && (*x_rec)[i_max] < xmax){
        i_max++;
    }

    double y_xmin = linealizar(x_rec, y_rec, n, xmin);
    double y_xmax = linealizar(x_rec, y_rec, n, xmax);

    //Integral paralelogramo

    double area = 0.0;
    area += 0.5 * (y_xmin + (*y_rec)[i_min+1]) * ((*x_rec)[i_min+1] - xmin);

    for (int i = i_min+1; i < i_max-1; i++) {
        double dx = (*x_rec)[i+1] - (*x_rec)[i];
        area += 0.5 * dx * ((*y_rec)[i] + (*y_rec)[i+1]);
    }

    area += 0.5 * ( (*y_rec)[i_max-1] + y_xmax ) * (xmax - (*x_rec)[i_max-1]);

    return area;
}


////////////////
//slots:
void MainWindow::updates_ui(){
    if(bandera == 1){
        ui->boton_plot->setEnabled(false);
    }

}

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

    ui->boton_plot->setEnabled(true);
    ui->boton_guardar->setEnabled(true);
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

    //para evitar duplicaciones de las 3 funciones ya ploteadas.
    bandera=1;
}

void MainWindow::guardar_prueba(){
    Guardar_en();
}

void MainWindow::calculo_energia(){
    //faltaria agregar la verificacion de que esos textox no tengan basura, y que ademas se espere a que ambas funciones esten correctamente leidas
    double lim_inf = ui->text_t_min->text().toDouble();
    double lim_sup = ui->text_t_max->text().toDouble();
    double energia;
    energia = integral_wvector_lim(&tiempo, &bateria, lim_inf, lim_sup);
    ui->text_energy->setText(QString::number(energia));
}

void MainWindow::calculo_imagenes(){
    //aca faltaria verificar que x_obj no este vacio
    double imagen;
    double x_obj;
    x_obj = ui->text_tiempodom->text().toDouble();
    imagen = linealizar(&tiempo, &cordx, n_lecturas, x_obj);
    ui->text_cordx->setText(QString::number(imagen));

    imagen = linealizar(&tiempo, &cordy, n_lecturas, x_obj);
    ui->text_cordy->setText(QString::number(imagen));

    imagen = linealizar(&tiempo, &bateria, n_lecturas, x_obj);
    ui->text_bateria->setText(QString::number(imagen));
}
