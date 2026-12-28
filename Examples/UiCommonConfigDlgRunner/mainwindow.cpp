#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "QtNoidUiCommon/QtNoidUiCommon"
#include <QtNoidCommon/QtNoidCommon>
#include <QtNoidApp/QtNoidApp>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>


MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    m_screenshotShortcut = QtNoid::App::Development::initFullDialogGrabShortcut(this);
    setWindowTitle("QtNoid::UiCommon::PrefDlgRunner");
    m_Yaml2JsonConverter = new QtNoid::Json::Yaml2Json(this);

    customizeUI();
    customizeUI_initDevelopment();

    initAppConfigFile();
    restoreFromAppConfig();

    // -> Must be AFTER restoreFromAppConfig
    m_recentFiles.setAction(ui->actionRecent_Files);
    connect(&m_recentFiles, &QtNoid::UiCommon::RecentFiles::fileSelected, this, [&](const QString& filePath){
        if(!confirmDiscardChanges()) {
            return;
        }
        loadFile(filePath);
        updateUI_tabYAMLTitle();
        updateUI_windowTitle();
    });

}

MainWindow::~MainWindow()
{
    saveToAppConfig();
    delete ui;
}

void MainWindow::onCmdShowPrefDlgClicked()
{
    qDebug() << __func__ ;
    // QtNoid::UiCommon::Settings frm;
    // frm.exec();
}


void MainWindow::onActionSave_YAML_File_AsTriggered()
{
    const QString fileName = QFileDialog::getSaveFileName(this,
                                                          tr("Save as YAML File"),
                                                          m_currentFilePath,
                                                          tr("YAML Files (*.yml *.yaml);;All Files (*)"));
    if (fileName.isEmpty())
        return;

    if(!saveFile(fileName)){
        QMessageBox::warning(this, tr("Save YAML File"),
                             tr("Cannot Save %1").arg(QDir::toNativeSeparators(fileName)));
        return;
    }
    updateUI_windowTitle();
}


void MainWindow::onActionLoad_YAML_FileTriggered()
{
    if(!confirmDiscardChanges()) {
        return;
    }

    // qDebug() << __func__ << "currentPath" << currentPath;
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Load YAML File"), m_currentFilePath,
                                                    tr("YAML Files (*.yml *.yaml);;All Files (*)"));

    if (fileName.isEmpty())
        return;

    loadFile(fileName);
    updateUI_tabYAMLTitle();
    updateUI_windowTitle();
}


void MainWindow::onActionSave_YAML_FileTriggered()
{
    if(m_currentFilePath.isEmpty()) {
        onActionSave_YAML_File_AsTriggered();
        return;
    }

    if(!saveFile(m_currentFilePath)) {
        updateUI_statusBar("Error Saving" + m_currentFilePath);
        return;
    }
}

bool MainWindow::saveFile(const QString &fileName)
{
    const QString yaml = ui->txtYAML->toPlainText();
    const QString savedFile = QtNoid::Common::File::saveAsTextFile(yaml, fileName);
    if(savedFile.isEmpty()) {
        return false;
    }

    ui->txtYAML->document()->setModified(false);
    updateUI_statusBar("Saved As " + fileName);
    m_currentFilePath = fileName;
    m_recentFiles.addFile(fileName);
    return true;
}

void MainWindow::loadFile(const QString &fileName)
{
    if(fileName.isEmpty())
        return;

    bool ok = false;
    QString content = QtNoid::Common::File::readAsString(fileName, "", "*", &ok);
    ui->txtYAML->setPlainText(content);
    m_currentFilePath = fileName;

    if(!ok){
        updateUI_statusBar(m_currentFilePath + " is invalid.");
        return;
    }
    if(content.isEmpty()) {
        updateUI_statusBar(m_currentFilePath + " is empty.");
    }
    else {
        const QString msg = QString("%1 loaded from %2.")
                                .arg(QtNoid::Common::Scale::autoUpToExaByte(content.size()),
                                     m_currentFilePath);
        updateUI_statusBar(msg);
    }
    ui->txtYAML->document()->setModified(false);
    m_recentFiles.addFile(fileName);
}

void MainWindow::newFile()
{
    ui->txtYAML->clear();
    m_currentFilePath.clear();
    updateUI_statusBar("New Empty file created");
    ui->txtYAML->document()->setModified(false);
    updateUI_tabYAMLTitle();
}

bool MainWindow::applyYaml()
{
    m_Yaml2JsonConverter->setYaml(ui->txtYAML->toPlainText());
    ui->txtJSON->setPlainText(m_Yaml2JsonConverter->jsonAsString());
    const QString &err =m_Yaml2JsonConverter->errorString();
    ui->txtErrors->setPlainText(err);
    if(!err.isEmpty()) {
        ui->ctrlTab->setCurrentWidget(ui->tabErrors);
        return false;
    }
    else {
        ui->ctrlTab->setCurrentWidget(ui->tabYAML);
    }

    return true;
}

bool MainWindow::confirmDiscardChanges()
{
    if (!isYAMLModified()) {
        // No need to ask the user
        return true;
    }

    const auto answer = QMessageBox::warning(this, tr("YAML modified"),
                                             tr("The text has been modified.\nShould we discard all the changes.\n\nContinue?"),
                                             QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    return answer == QMessageBox::Yes;
}

void MainWindow::updateUI_statusBar(const QString &msg)
{
    if(!msg.isEmpty()) {
        ui->statusbar->showMessage(msg);
        return;
    }
    ui->statusbar->clearMessage();
}

void MainWindow::updateUI_tabYAMLTitle()
{
    // qDebug() << __func__ << isYAMLModified();
    bool changed = isYAMLModified();
    QString current = ui->ctrlTab->tabText(0);
    current = current.replace("[*]", "").simplified();
    if(changed) {
        current += " [*]";
        ui->ctrlTab->setTabText(0, current);
    }
    else {
        ui->ctrlTab->setTabText(0, current);
    }
}

void MainWindow::updateUI_windowTitle()
{
    if(m_currentFilePath.isEmpty()) {
        return;
    }

    QString current = windowTitle();
    const QStringList splitList =  current.split("-");
    // qDebug() << __func__ << splitList;

    if(splitList.count()==0) {
        return;
    }

    current = splitList.first() + " - " + QFileInfo(m_currentFilePath).fileName();
    setWindowTitle(current);
}

void MainWindow::customizeUI()
{
    // Widgets Configuration
    ui->ctrlTab->setCurrentIndex(0);


    QFont codeFont;
    codeFont.setFamilies({"Cascadia Mono", "Consolas", "Menlo", "DejaVu Sans Mono"});
    codeFont.setStyleHint(QFont::Monospace);
    codeFont.setFixedPitch(true);
    codeFont.setPointSize(10);

    const qreal tabWidth = 2 * QFontMetricsF(codeFont).horizontalAdvance(' ');

    ui->txtYAML->setFont(codeFont);
    ui->txtYAML->setTabStopDistance(tabWidth);
    ui->txtJSON->setFont(codeFont);
    ui->txtJSON->setTabStopDistance(tabWidth);

    connect(ui->txtYAML->document(), &QTextDocument::modificationChanged, this, [&](){
        updateUI_tabYAMLTitle();
    });

    // Connect Buttons
    connect(ui->cmdApplyYAML, &QPushButton::clicked, this, &MainWindow::onCmdApplyYAMLClicked);
    connect(ui->cmdShowPrefDlg, &QPushButton::clicked, this, &MainWindow::onCmdShowPrefDlgClicked);


    // Init Actions
    connect(ui->actionNew_YAML_File, &QAction::triggered, this, &MainWindow::onActionNew_YAML_FileTriggered);
    connect(ui->actionSave_YAML_File, &QAction::triggered, this, &MainWindow::onActionSave_YAML_FileTriggered);
    connect(ui->actionLoad_YAML_File, &QAction::triggered, this, &MainWindow::onActionLoad_YAML_FileTriggered);
    connect(ui->actionSave_YAML_File_As, &QAction::triggered, this, &MainWindow::onActionSave_YAML_File_AsTriggered);
    connect(ui->actionApply_YAML_to_Pref_Dialog, &QAction::triggered, this, &MainWindow::onActionApply_YAML_to_Pref_DialogTriggered);
    connect(ui->actionManage_Project_Resources, &QAction::triggered, this, &MainWindow::onActionManage_Project_ResourcesTriggered);

    connect(ui->actionOpen_Samples_Folder, &QAction::triggered, this, &MainWindow::onActionOpen_Samples_FolderTriggered);
    connect(ui->actionGenerate_Samples, &QAction::triggered, this, &MainWindow::onActionGenerate_SamplesTriggered);
    connect(ui->actionInsert_Config, &QAction::triggered, this, &MainWindow::onActionInsert_ConfigTriggered);
    connect(ui->actionInsert_Page, &QAction::triggered, this, &MainWindow::onActionInsert_PageTriggered);

    connect(ui->actionUser_Guide, &QAction::triggered, this, &MainWindow::onActionUser_GuideTriggered);

}

void MainWindow::customizeUI_initDevelopment()
{
    // qDebug() << __func__;
    QMenu* developmentMenu = ui->menuDevelopment;
#ifdef QT_NO_DEBUG
    // Hide the menù Development when in release
    developmentMenu->menuAction()->setVisible(false);
    return;
#else
    connect(developmentMenu, &QMenu::aboutToShow, this, &MainWindow::saveToAppConfig);
    developmentMenu->addSeparator();
    QtNoid::App::Development::createInitConfigFromResourcesMenuAction(developmentMenu, ":/");
    QtNoid::App::Development::createSaveCurrentConfigToProjectMenuAction(developmentMenu, SOURCE_FILES_PATH);

    // Update the configuration if the config file is reloaded.
    connect(appConfig, &QtNoid::App::ConfigFile::fileLoaded, this, [&](const QString& fName){
        // qDebug() << "File Loaded" << Q_FUNC_INFO;
        restoreFromAppConfig();
    });
#endif


}

void MainWindow::initAppConfigFile()
{
    QString appConfigFile = appConfig->fileName();
    if(QFile::exists(appConfigFile)){
        return;
    }
    QFile newFile(":/" + QFileInfo(appConfigFile).fileName());
    if(!newFile.copy(appConfigFile)) {
        qDebug() << __func__ << "Fail to copy " << newFile.fileName();
        return;
    }
    QFile::setPermissions(appConfigFile, QFile::ReadOwner | QFile::WriteOwner);
    if(!appConfig->load()) {
        qDebug() << __func__ << "Fail to load " << appConfig->fileName();
    }
    appConfig->setName(windowTitle());
}

void MainWindow::restoreFromAppConfig()
{
    // qDebug() << Q_FUNC_INFO;
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    restoreGeometry(appConfig->restoreAsByteArray("geometry", saveGeometry(), pageName));

    m_currentFilePath = appConfig->restoreAsString("currentFilePath", {}, pageName);
    loadFile(m_currentFilePath);
    updateUI_tabYAMLTitle();
    updateUI_windowTitle();


    m_recentFiles.setFiles(appConfig->restoreAsStringList("recentSingleFiles", {}, pageName));

}

void MainWindow::saveToAppConfig()
{
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    appConfig->saveValue("geometry", saveGeometry(), pageName);
    appConfig->saveValue("currentFilePath", m_currentFilePath, pageName);
    appConfig->saveValue("recentSingleFiles", m_recentFiles.files(), pageName);
}

bool MainWindow::generateSamplesFromResource(const QString &dataPrefix)
{
    // qDebug() << __func__ << QtNoid::Common::File::listPathRecursively(dataPrefix);

    QString baseOutputPath = dataPrefix;
    baseOutputPath.remove(":/"); // Make it a relative path
    baseOutputPath =QDir::cleanPath(QtNoid::App::Core::appExeOrAppBundleDirPath() + "/" + baseOutputPath);
    QtNoid::Common::File QtNoidFile;
    const QStringList testDataFiles = QtNoidFile.listSubPathRecursively(dataPrefix);

    QtNoid::UiCommon::FileCopyProgressDlg dialog("Copying Sample Data", this);
    QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(&dialog);
    dialog.startCopy(dataPrefix, testDataFiles, baseOutputPath);
    dialog.restoreGeometry(appConfig->restoreAsByteArray("geometry", dialog.saveGeometry(), pageName));
    const bool accepted = dialog.exec() == QDialog::Accepted;
    appConfig->saveValue("geometry", dialog.saveGeometry(), pageName);

    // Show summary in status bar
    QString msg(
        tr("Generated %1 files (%2 errors) in %3")
            .arg(dialog.copiedCount())
            .arg(dialog.errorCount())
            .arg(baseOutputPath)
        );
    updateUI_statusBar(msg);

    return accepted && dialog.errorCount() == 0;
}

bool MainWindow::isYAMLModified()
{
    return ui->txtYAML->document()->isModified();
}

QString MainWindow::currentFilePath() const
{
    return m_currentFilePath;
}

void MainWindow::setCurrentFilePath(const QString &newCurrentFilePath)
{
    m_currentFilePath = newCurrentFilePath;
}


void MainWindow::onActionNew_YAML_FileTriggered()
{
    if(!confirmDiscardChanges()) {
        return;
    }
    newFile();
}


void MainWindow::onActionApply_YAML_to_Pref_DialogTriggered()
{
    if(!applyYaml()) {
        QMessageBox::warning(this, tr("Apply YAML"),
                             tr("Error converting YAML"));

    }
}


void MainWindow::onCmdApplyYAMLClicked()
{
    if(!applyYaml()) {
        QMessageBox::warning(this, tr("Apply YAML"),
                             tr("Error converting YAML"));

    }
}



void MainWindow::onActionManage_Project_ResourcesTriggered()
{
    // explicit Parameter(const QVariant& initialValue, const QString& name, const QString& description, QObject* parent = nullptr);
    QtNoid::App::Parameter par("InitialValue", "Name", "Description", this);
    par.setPreset("Default", "<DefaultValue>");
    QJsonDocument schemaDoc(par.toJsonSchema());
    QString schemaString = schemaDoc.toJson();  //
    ui->txtJSON->appendPlainText(schemaString);
}


void MainWindow::onActionInsert_PageTriggered()
{
    // explicit ParametersPage(const QString& name, QObject* parent = nullptr);
    QtNoid::App::ParametersPage page("PageName", this);
    QJsonDocument schemaDoc(page.toJsonSchema());
    QString schemaString = schemaDoc.toJson();
    ui->txtJSON->appendPlainText(schemaString);
}


void MainWindow::onActionInsert_ConfigTriggered()
{
    // explicit Config(const QString& name, QObject* parent = nullptr);
    QtNoid::App::Config config("AppName", this);
    QJsonDocument schemaDoc(config.toJsonSchema());
    QString schemaString = schemaDoc.toJson();
    ui->txtJSON->appendPlainText(schemaString);
}


void MainWindow::onActionGenerate_SamplesTriggered()
{
    if(!generateSamplesFromResource(":/samples")) {
        QMessageBox::warning(this, tr("Samples"), tr("Error generating samples"));
    }
}


void MainWindow::onActionOpen_Samples_FolderTriggered()
{
    const QString &samplesPath = QtNoid::App::Core::appExeOrAppBundlePathAsDir().absoluteFilePath("samples");

    if(QDir().exists(samplesPath)){
        QDesktopServices::openUrl(QUrl::fromLocalFile(samplesPath));
        return;
    }
    // If fails, let's open the application folder
    QDesktopServices::openUrl(QUrl::fromLocalFile(QtNoid::App::Core::appExeOrAppBundleDirPath()));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if(confirmDiscardChanges()) {
        event->accept();
    }
    else {
        event->ignore();
    }
}


void MainWindow::onActionUser_GuideTriggered()
{
    // User Guide embedded in the resources (resources/Help, prefix /Help)
    const QString userGuide = QStringLiteral(":/Help/QtNoidUiCommonConfigDlgRunnerUserGuide.md");

    QtNoid::UiCommon::EmbeddedMdHelpDlg dialog(tr("ConfigDlg Runner: User Guide"), this);
    if(!dialog.setMdFile(userGuide)) {
        QMessageBox::warning(this, tr("Error"), tr("Unable to open: %1").arg(userGuide));
        return;
    }

    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(&dialog);
    dialog.restoreGeometry(appConfig->restoreAsByteArray("geometry", dialog.saveGeometry(), pageName));
    dialog.exec();
    appConfig->saveValue("geometry", dialog.saveGeometry(), pageName);
}

