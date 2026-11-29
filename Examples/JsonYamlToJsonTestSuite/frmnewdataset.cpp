#include "frmnewdataset.h"
#include "ui_frmnewdataset.h"
#include "QtNoidApp/QtNoidApp"
#include <QFileDialog>
#include <QDir>

frmNewDataset::frmNewDataset(QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::frmNewDataset)
{
    ui->setupUi(this);

    connect(ui->cmdBrowseRootFolder, &QToolButton::clicked, ui->txtRootFolder, &FolderComboBox::selectFolder);
    connect(ui->cmdBrowseDatasetFolder, &QToolButton::clicked, ui->txtDatasetFolder, &FolderComboBox::selectFolder);
    connect(ui->txtRootFolder, &FolderComboBox::newFolderSelected, ui->txtDatasetFolder, &FolderComboBox::setBasePath);

    ui->txtDatasetFolder->setValidator([this](const QString &folder, QString *error){
        // qDebug() << "VALIDATOR HOOK" << folder;
        *error = tr("Dataset Folder Cannot be Absolute");
        return QDir::isRelativePath(folder);
    });
}

frmNewDataset::~frmNewDataset()
{
    delete ui;
}


void frmNewDataset::setRootFolder(const QString& rootFolder)
{
    // qDebug() << __func__ << QtNoid::App::Core::groupNameFromObjectOrClass(this) << rootFolder;
    ui->txtRootFolder->setPath(rootFolder);
    ui->txtDatasetFolder->setBasePath(rootFolder);
}
QString frmNewDataset::rootFolder() const
{
    return ui->txtRootFolder->absolutePath();
}


QString frmNewDataset::description() const
{
    return ui->txtDescription->text();
}
void frmNewDataset::setDescription(const QString& description)
{
    ui->txtDescription->setText(description);
}


QString frmNewDataset::yamlInput() const
{
    return ui->txtYamlInput->toPlainText();
}
void frmNewDataset::setYamlInput(const QString& yaml)
{
    ui->txtYamlInput->setPlainText(yaml);
}


QString frmNewDataset::datasetFolder() const
{
    return ui->txtDatasetFolder->currentText();
}
void frmNewDataset::setDatasetFolder(const QString& datasetFolder)
{
    // ui->txtDatasetFolder->setText(datasetFolder);
}


void frmNewDataset::onTxtDatasetTextChanged(const QString& text)
{
    auto datasetFolderPath = rootFolder() + QDir::separator() + text;
    QDir dir(datasetFolderPath);
    if(!dir.exists()){
        ui->txtYamlInput->clear();
        ui->txtDescription->clear();
        return;
    }
    qDebug() << __func__ << text << "EXISTS";
    loadDescription(datasetFolderPath);
    loadYamlInput(datasetFolderPath);

}


void frmNewDataset::loadDescription(const QString& folder)
{
    auto filePath = folder + "/===";
    QFile file(filePath);
    QString descriptionContent;
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        descriptionContent = in.readAll();
        file.close();
        ui->txtDescription->setText(descriptionContent);
    }
    // qDebug() << __func__ ;
}


void frmNewDataset::loadYamlInput(const QString& folder)
{
    auto filePath = folder + "/in.yaml";
    QFile file(filePath);
    QString yamlContent;
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        yamlContent = in.readAll();
        file.close();
        ui->txtYamlInput->setPlainText(yamlContent);
    }
    // qDebug() << __func__ ;
}




