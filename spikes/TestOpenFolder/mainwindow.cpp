#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QFileDialog>
#include "QtNoidApp/QtNoidApp"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QString newPath = QFileDialog::getExistingDirectory(
        this,
        tr("Select Destination Folder"),
        QtNoid::App::Core::appExeOrAppBundleDirPath()
        );

    qDebug() << __func__ << newPath;

}

MainWindow::~MainWindow()
{
    delete ui;
}
