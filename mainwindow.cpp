#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFile>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->graphicsView->setInteractive(true);
    scene=new Graph();
    ui->graphicsView->setScene(scene);
    ui->graphicsView->setDragMode(QGraphicsView::NoDrag);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionAdd_new_vertex_triggered()
{
    scene->addVertex(new Vertex(10,10,scene));
}


void MainWindow::on_pushButton_clicked()
{
    int a = ui->lineEdit->text().toInt();
    int b = ui->lineEdit_2->text().toInt();
    if(a<scene->size()&&b<scene->size()&&a!=b){
    scene->setStartRouteVertex (a);
    scene->setEndRouteVertex (b);
    scene->autoRecalculateRoute();
    qDebug()<<"AAAAA"<<scene->getStartRouteVertex()<<' '<<scene->getEndRouteVertex();
    } else{
        scene->clearPathColoring();
        scene->setStartRouteVertex (-1);
        scene->setEndRouteVertex (-1);
    }

}


void MainWindow::on_pushButton_2_clicked()
{
    int a = ui->lineEdit->text().toInt();
    int b = ui->lineEdit_2->text().toInt();
    int d=0;
    if(a<scene->size()&&b<scene->size()&&a!=b){
        if (d!=-1){scene->startCarMovement(scene->finWay(a,b,d));}
    }

}


void MainWindow::on_action_triggered()
{
    QString fileName= QFileDialog::getSaveFileName(this,tr("Выберите файл"),"",tr("Текстовый файл (*.txt)"));
    if(fileName.isEmpty()){
        return;
    }
    QFile save (fileName);
    QTextStream out;
    if (save.open(QIODevice::WriteOnly | QIODevice::Text)) {
        out.setDevice(&save);
        scene->save(out);
    }
    else {
        qDebug()<<"cannot open this file";
    }
    save.close();
}


void MainWindow::on_action_2_triggered()
{

    QString fileName= QFileDialog::getOpenFileName(this,tr("Выберите файл"),"",tr("Текстовый файл (*.txt)"));
    if(fileName.isEmpty()){
        return;
    }
    QFile load (fileName);
    QTextStream in;
    if (load.open(QIODevice::ReadOnly | QIODevice::Text)) {
        in.setDevice(&load);
        scene->load(in);
    }
    else {
        qDebug()<<"cannot open this file";
    }
    load.close();
}
