#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "QtNoidUiCommon/QtNoidUiCommon"
#include <QtNoidCommon/QtNoidCommon>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->actionSave_YAML_FIle, &QAction::triggered, this, &MainWindow::onActionSave_YAML_FileTriggered);
    connect(ui->actionLoad_YAML_File, &QAction::triggered, this, &MainWindow::onActionLoad_YAML_FileTriggered);
    connect(ui->actionSave_YAML_File_As, &QAction::triggered, this, &MainWindow::onActionSave_YAML_File_AsTriggered);
    connect(ui->cmdShowSettings, &QPushButton::clicked, this, &MainWindow::onCmdShowSettingsClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onCmdShowSettingsClicked()
{
    qDebug() << __func__ ;
    QtNoid::UiCommon::Settings frm;
    frm.exec();
}


void MainWindow::onActionSave_YAML_File_AsTriggered()
{
    const QString fileName = QFileDialog::getSaveFileName(this,
                                                          tr("Save as YAML File"),
                                                          m_currentFilePath,
                                                          tr("YAML Files (*.yml *.yaml);;All Files (*)"));
    if (fileName.isEmpty())
        return;

    saveFile(fileName);
}


void MainWindow::onActionLoad_YAML_FileTriggered()
{
    // qDebug() << __func__ << "currentPath" << currentPath;
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Load YAML File"), m_currentFilePath,
                                                    tr("YAML Files (*.yml *.yaml);;All Files (*)"));

    if (fileName.isEmpty())
        return;

    loadFile(fileName);
}


void MainWindow::onActionSave_YAML_FileTriggered()
{
    saveFile(m_currentFilePath);
}

void MainWindow::saveFile(const QString &fileName)
{
    const QString yaml = ui->txtYAML->toPlainText();
    const QString savedFile = QtNoid::Common::File::saveAsTextFile(yaml, fileName);
    if(savedFile.isEmpty()){
        QMessageBox::warning(this, tr("Save YAML File"),
                             tr("Cannot open %1:\n%2").arg(QDir::toNativeSeparators(fileName)));
        return;
    }
}

void MainWindow::loadFile(const QString &fileName)
{
    QString content = QtNoid::Common::File::readAsString(fileName);
    ui->txtYAML->setPlainText(content);
}

QString MainWindow::currentFilePath() const
{
    return m_currentFilePath;
}

void MainWindow::setCurrentFilePath(const QString &newCurrentFilePath)
{
    m_currentFilePath = newCurrentFilePath;
}

