#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "frmsavedataset.h"
#include "frmnewdataset.h"
#include "frmmanageprojectresources.h"
#include "testdatacollections.h"
#include "QtNoidJson/QtNoidJson"
#include "QtNoidCommon/QtNoidCommon"
#include "QtNoidApp/QtNoidApp"
#include "QtNoidUiCommon/QtNoidUiCommon"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDir>
#include <QFileInfo>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QUrl>

#include <QColorSpace>
#include <QSaveFile>
#include <QStringLiteral>



MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_screenshotShortcut = QtNoid::App::Development::initFullDialogGrabShortcut(this);
    setWindowTitle("QtNoid::Json::YamlToJson Test Suite");

    customizeUI();
    customizeUI_initDevelopment();

    initAppConfigFile();
    restoreFromAppConfig();

    // -> Must be AFTER restoreFromAppConfig
    m_recentFiles.setAction(ui->actionRecent_Files);
    connect(&m_recentFiles, &QtNoid::UiCommon::RecentFiles::fileSelected, this, [&](const QString& filePath){
        if(!confirmDiscardTestDatasetChanges()) {
            return;
        }
        setSingleFilePath(filePath);
        setCurrentSourceWidget(ui->tabSingleFile);
    });

    m_testDataCollections = new TestDataCollections(ui->actionGenerate_TestData_Collection, ":/TestData", this);
    connect(m_testDataCollections, &TestDataCollections::collectionSelected, this, [&](const QString& prefix){
        if(!generateTestDataFromResource(prefix)) {
            QMessageBox::warning(this, tr("Test Data"), tr("Error generating test data"));
        }
    });

    connect(ui->tabWidgetSource, &QTabWidget::currentChanged, this, [&](){
        tabWidgetSourceUiUpdate();
    });

    updateUI_recentFiles(QString());
    updateUI_txtCurrentFile();
    updateUI_cmdPrevNext();
}

MainWindow::~MainWindow()
{
    saveToAppConfig();
    delete ui;
}

void MainWindow::saveToAppConfig()
{
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);    
    appConfig->saveValue("geometry", saveGeometry(), pageName);
    appConfig->saveValue("splitter", ui->splitter->saveState(), pageName);
    auto comboJ = QtNoid::UiCommon::Core::saveComboBoxTextItems(ui->txtCollectionFolder);
    appConfig->saveValue("collectionFolderList", comboJ, pageName);
    appConfig->saveValue("yamlTestCollectionListCurrent", m_yamlTestCollectionListCurrent, pageName);
    appConfig->saveValue("sourceMode", ui->tabWidgetSource->currentWidget()->objectName(), pageName);
    appConfig->saveValue("singleFilePath", ui->txtSingleFilePath->text(), pageName);
    appConfig->saveValue("recentSingleFiles", m_recentFiles.files(), pageName);
}

void MainWindow::createNewFile()
{
    // qDebug() << __func__;
    if(!confirmDiscardTestDatasetChanges()) {
        return;
    }
    clearSingleFile();
}

void MainWindow::restoreFromAppConfig()
{
    // qDebug() << Q_FUNC_INFO;
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    restoreGeometry(appConfig->restoreAsByteArray("geometry", saveGeometry(), pageName));
    ui->splitter->restoreState(appConfig->restoreAsByteArray("splitter", ui->splitter->saveState(), pageName));

    // Load single file collection
    ui->txtSingleFilePath->setText(appConfig->restoreAsString("singleFilePath", {}, pageName));
    m_recentFiles.setFiles(appConfig->restoreAsStringList("recentSingleFiles", {}, pageName));

    // Load last collection configuration
    auto comboJ = appConfig->restoreAsJson("collectionFolderList", {}, pageName);

    ui->txtCollectionFolder->blockSignals(true); // To avoid multiple calls
    QtNoid::UiCommon::Core::restoreComboBoxTextItems(ui->txtCollectionFolder, comboJ);
    ui->txtCollectionFolder->blockSignals(false);
    updateUI_scanTestCollectionFolder(collectionFolderPath());
    setYamlTestCollectionListCurrent(appConfig->restoreAsQSizeType("yamlTestCollectionListCurrent", 0, pageName));

    // Restore tabWidgetSource configuration
    const QString mode = appConfig->restoreAsString("sourceMode", "tabSingleFile", pageName);
    if (auto page = ui->tabWidgetSource->findChild<QWidget*>(mode)) {
        ui->tabWidgetSource->setCurrentWidget(page);
    }
    tabWidgetSourceUiUpdate();
}

void MainWindow::customizeUI()
{
    // ui->cmdPrevious->setText("\u2B05");
    // ui->cmdNext->setText("\u27a1\ufe0f"); // ➡️
    const QIcon  save_icon = style()->standardIcon(QStyle::SP_DialogSaveButton);
    ui->cmdSaveTestDataset->setIcon(save_icon);
    ui->cmdSaveTestDataset->setIconSize({24,24});
    connect(ui->cmdSaveTestDataset, &QPushButton::clicked, this, &MainWindow::saveTestDataset);
    ui->cmdSaveSingleFile->setIcon(save_icon);
    ui->cmdSaveSingleFile->setIconSize({24,24});
    connect(ui->cmdSaveSingleFile, &QPushButton::clicked, this, [&](){
        if(ui->txtSingleFilePath->text().isEmpty()) saveAsSingleFile();
        else saveSingleFile();
    });

    const QIcon newFile_icon = style()->standardIcon(QStyle::SP_FileIcon);
    ui->cmdNewTestDataset->setIcon(newFile_icon);
    ui->cmdNewTestDataset->setIconSize({24,24});
    connect(ui->cmdNewTestDataset, &QToolButton::clicked, this, &MainWindow::createNewTestDataset);
    ui->cmdCreateNewFile->setIcon(newFile_icon);
    ui->cmdCreateNewFile->setIconSize({24,24});
    connect(ui->cmdCreateNewFile, &QToolButton::clicked, this, &MainWindow::createNewFile);

    const QIcon  iconArrowLeft = style()->standardIcon(QStyle::SP_ArrowLeft);
    ui->cmdPrevious->setIcon(iconArrowLeft);
    ui->cmdPrevious->setIconSize({32,32});
    ui->cmdPrevious->setText("");
    connect(ui->cmdPrevious, &QPushButton::clicked, this, &MainWindow::onPreviousTest);

    const QIcon  iconArrowRight = style()->standardIcon(QStyle::SP_ArrowRight);
    ui->cmdNext->setIcon(iconArrowRight);
    ui->cmdNext->setIconSize({32,32});
    ui->cmdNext->setText("");
    connect(ui->cmdNext, &QPushButton::clicked, this, &MainWindow::onNextTest);

    auto browseFolderIcon = style()->standardIcon(QStyle::SP_DialogOpenButton);
    ui->cmdBrowseFolder->setIcon(browseFolderIcon);
    ui->cmdBrowseFolder->setIconSize({24,24});

    const QIcon deleteFile_icon = style()->standardIcon(QStyle::SP_DialogDiscardButton);
    ui->cmdDeleteSingleFile->setIcon(deleteFile_icon);
    ui->cmdDeleteSingleFile->setIconSize({24,24});
    connect(ui->cmdDeleteSingleFile, &QToolButton::clicked, this, &MainWindow::deleteSingleFile);
    connect(ui->txtSingleFilePath, &QLineEdit::textChanged, this, [&](const QString& text){
        ui->cmdDeleteSingleFile->setEnabled(!text.isEmpty());
    });

    ui->cmdDeleteTestDataset->setIcon(deleteFile_icon);
    ui->cmdDeleteTestDataset->setIconSize({24,24});
    connect(ui->cmdDeleteTestDataset, &QToolButton::clicked, this, &MainWindow::deleteTestDataset);

    ui->cmdBrowseSingleFile->setText("...");
    ui->cmdBrowseSingleFile->setFixedSize(ui->cmdSaveSingleFile->sizeHint());
    connect(ui->cmdBrowseSingleFile, &QPushButton::clicked, this, [&](){
        if(!confirmDiscardTestDatasetChanges()) return;
        fileOpenSingleFile();
    });

    ui->cmdBrowseFolder->setText("...");
    connect(ui->cmdBrowseFolder, &QToolButton::clicked, ui->txtCollectionFolder, &FolderComboBox::selectFolder);
    connect(ui->cmdConvertToJson, &QPushButton::clicked, this, &MainWindow::updateUI_convertYamlToJson);
    connect(ui->cmdConvertToYAML, &QPushButton::clicked, this, &MainWindow::onCmdConvertToYAMLClicked);

    ui->tabWidgetSource->installEventFilter(this);
    ui->tabWidgetSource->tabBar()->installEventFilter(this);

    ui->txtDescription->clear();
    connect(ui->txtDescription, &QLineEdit::textEdited, this, [&](){
        updateUI_descriptionLabel();
    });
    connect(ui->txtYAML->document(), &QTextDocument::modificationChanged, this, [&](){
        //qDebug() << "QTextDocument::modificationChanged: " << changed;
        updateUI_tabInputYamlTitle();
    });
    connect(ui->txtJsonExpected->document(), &QTextDocument::modificationChanged, this, [&](){
        updateUI_tabExpectedJsonTitle();
    });
    connect(ui->txtErrorExpected->document(), &QTextDocument::modificationChanged, this, [&](){
        updateUI_tabExpectedErrorTitle();
    });
    connect(ui->txtTokensExpected->document(), &QTextDocument::modificationChanged, this, [&](){
        updateUI_tabExpectedTokensTitle();
    });

    ui->txtCollectionFolder->setConfirmDiscardChanges([&](){
        // qDebug() << "setConfirmDiscardChanges hook";
        return confirmDiscardTestDatasetChanges();
    });
    ui->txtCollectionFolder->setRefiner([&](const QString &folder){
        // qDebug() << "Refiner Hook" << folder;
        return collectionFolderRefine(folder);
    });
    connect(ui->txtCollectionFolder, &FolderComboBox::newFolderSelected, this, &MainWindow::setCollectionFolderPath);
    connect(ui->txtCollectionFolder, &FolderComboBox::currentTextChanged, this, [&](const QString& folder){
        if(!confirmDiscardTestDatasetChanges()) {
            return;
        }
        updateUI_scanTestCollectionFolder(collectionFolderPath());
        updateUI_loadCurrentTest();
    });

    connect(ui->txtCurrentFile, &QComboBox::currentIndexChanged, this, [&](int index){
        if(!confirmDiscardTestDatasetChanges()) {
            return;
        }
        m_yamlTestCollectionListCurrent = index;
        updateUI_loadCurrentTest();
    });

    // QAction
    connect(ui->actionManageProjectResources, &QAction::triggered, this, &MainWindow::onActionManageProjectResourcesTriggered);
    connect(ui->actionOpen_JsonYamlToJsonTestSuite_md, &QAction::triggered, this, &MainWindow::onActionOpen_JsonYamlToJsonTestSuite_mdTriggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onActionAboutTriggered);
    connect(ui->actionAboutQt, &QAction::triggered, qApp, &QApplication::aboutQt);

    connect(ui->actionConvert_To_Json, &QAction::triggered, this, &MainWindow::updateUI_convertYamlToJson);
    connect(ui->actionSave_As, &QAction::triggered, this, &MainWindow::saveAsSingleFile);
    connect(ui->actionLoadYAML, &QAction::triggered, this, &MainWindow::onActionLoadYAMLTriggered);

    connect(ui->actionOpenTestDataFolder, &QAction::triggered, this, [&](){
        const QString &testDataPath = QtNoid::App::Core::appExeOrAppBundlePathAsDir().absoluteFilePath("TestData");

        if(QDir().exists(testDataPath)){
            QDesktopServices::openUrl(QUrl::fromLocalFile(testDataPath));
            return;
        }
        // If fails, let's open the application folder
        QDesktopServices::openUrl(QUrl::fromLocalFile(QtNoid::App::Core::appExeOrAppBundleDirPath()));
    });

    connect(ui->actionSave_Dataset, &QAction::triggered, this, [&](){
        if(ui->tabWidgetSource->currentWidget() == ui->tabSingleFile) {
            if(ui->txtSingleFilePath->text().isEmpty()) {
                saveAsSingleFile();
            }
            else saveSingleFile();
        }
        else saveTestDataset();
    });

    connect(ui->actionNew_File_Dataset, &QAction::triggered, this, [&](){
        if(ui->tabWidgetSource->currentWidget() == ui->tabSingleFile) {
            createNewFile();
        }
        else createNewTestDataset();
    });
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


void MainWindow::tabWidgetSourceUiUpdate()
{
    if(ui->tabWidgetSource->currentWidget() == ui->tabSingleFile) {
        ui->verticalLayoutWidget->setVisible(false);
        QString singlePath = singleFilePath();
        updateUI_loadSingleYamlFile(singlePath);
        updateUI_tabInputYamlTitle();
        updateUI_convertYamlToJson();
        updateUI_statusBar(singlePath);
        // qDebug() << __func__ << "isModified:" << ui->txtYAML->document()->isModified();
    }
    else {
        ui->verticalLayoutWidget->setVisible(true);
        updateUI_convertYamlToJson();
        const QString &testPath = currentTestAbsolutePath();
        updateUI_loadDescription(testPath);
        updateUI_descriptionLabel();
        updateUI_loadYamlFile(testPath);
        updateUI_tabInputYamlTitle();
        updateUI_loadExpectedFiles(testPath);
        updateUI_tabExpectedJsonTitle();
        updateUI_tabExpectedErrorTitle();
        updateUI_tabExpectedTokensTitle();
        updateUI_progressBar();
        updateUI_statusBar(yamlStatusBarMsgFromCollectionList());
    }
}


void MainWindow::fileOpenSingleFile()
{
    QString currentPath = singleFilePath();

    // qDebug() << __func__ << "currentPath" << currentPath;

    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Load YAML File"), currentPath,
                                                    tr("YAML Files (*.yml *.yaml);;All Files (*)"));

    if (fileName.isEmpty())
        return;

    setSingleFilePath(fileName);
    setCurrentSourceWidget(ui->tabSingleFile);
}



void MainWindow::updateUI_recentFiles(QString fileName)
{
    m_recentFiles.addFile(fileName);
}


void MainWindow::updateUI_scanTestCollectionFolder(const QString& folder)
{
    // qDebug() <<__func__ << folder;

    m_yamlTestCollectionListCurrent = 0;
    m_yamlTestCollectionList.clear();
    ui->txtCurrentFile->clear();

    if(folder.isEmpty()) {
        return;
    }
    m_yamlTestCollectionList = QtNoid::Common::File::listSubPathRecursively(folder, {"in.yaml"});
    ui->txtCurrentFile->addItems(m_yamlTestCollectionList);
}

void MainWindow::updateUI_progressBar()
{
    // qDebug() << __func__;
    ui->cboCollectionProgress->setVisible(!m_yamlTestCollectionList.isEmpty());
    ui->cboCollectionProgress->setMinimum(0);
    ui->cboCollectionProgress->setMaximum(m_yamlTestCollectionList.count());
    ui->cboCollectionProgress->setValue(m_yamlTestCollectionListCurrent + 1);
    QString msg = QString("%1/%2").arg(m_yamlTestCollectionListCurrent+1).arg(m_yamlTestCollectionList.count());
    ui->cboCollectionProgress->setToolTip(msg);
}

void MainWindow::updateUI_cmdPrevNext()
{
    // qDebug() << __func__;
    // Set cmdPrevious enabled if I am not
    bool enabled = (!m_yamlTestCollectionList.isEmpty()) && (m_yamlTestCollectionListCurrent >0);
    ui->cmdPrevious->setEnabled(enabled);

    enabled = (!m_yamlTestCollectionList.isEmpty()) && (m_yamlTestCollectionListCurrent+1 < m_yamlTestCollectionList.count());
    ui->cmdNext->setEnabled(enabled);

    ui->cmdDeleteTestDataset->setEnabled(!m_yamlTestCollectionList.isEmpty());
}

void MainWindow::updateUI_txtCurrentFile()
{
    // qDebug() << __func__ << m_yamlTestCollectionListCurrent << m_yamlTestCollectionList.count();
    ui->txtCurrentFile->blockSignals(true);
    ui->txtCurrentFile->setCurrentIndex(m_yamlTestCollectionListCurrent);
    ui->txtCurrentFile->blockSignals(false);
}

void MainWindow::updateUI_statusBar(const QString& msg)
{
    // qDebug() << __func__ << msg;

    if(!msg.isEmpty()) {
        ui->statusbar->showMessage(msg);
        return;
    }
    ui->statusbar->clearMessage();
}

void MainWindow::updateUI_tabInputYamlTitle()
{
    bool changed = ui->txtYAML->document()->isModified();
    QString current = ui->tabWidgetInput->tabText(0);
    current = current.replace("[*]", "").simplified();
    if(changed) {
        // tabInputYAML->windowTitle();
        current += " [*]";
        ui->tabWidgetInput->setTabText(0, current);
    }
    else {
        ui->tabWidgetInput->setTabText(0, current.simplified());
    }
}

void MainWindow::updateUI_descriptionLabel()
{
    bool changed = ui->txtDescription->isModified();
    QString current = ui->lblDescription->text().replace("[*]", "").simplified();
    if (changed) {
        current += " [*]";
    }
    ui->lblDescription->setText(current);
}

void MainWindow::updateUI_tabExpectedJsonTitle()
{
    bool changed = ui->txtJsonExpected->document()->isModified();
    QString current = ui->tabWidgetExpected->tabText(0);
    current = current.replace("[*]", "").simplified();
    if(changed) {
        current += " [*]";
        ui->tabWidgetExpected->setTabText(0, current);
    }
    else {
        ui->tabWidgetExpected->setTabText(0, current.simplified());
    }
}

void MainWindow::updateUI_tabExpectedErrorTitle()
{
    bool changed = ui->txtErrorExpected->document()->isModified();
    QString current = ui->tabWidgetExpected->tabText(1);
    current = current.replace("[*]", "").simplified();
    if(changed) {
        current += " [*]";
        ui->tabWidgetExpected->setTabText(1, current);
    }
    else {
        ui->tabWidgetExpected->setTabText(1, current.simplified());
    }
}

void MainWindow::updateUI_tabExpectedTokensTitle()
{
    bool changed = ui->txtTokensExpected->document()->isModified();
    QString current = ui->tabWidgetExpected->tabText(2);
    current = current.replace("[*]", "").simplified();
    if(changed) {
        current += " [*]";
        ui->tabWidgetExpected->setTabText(2, current);
    }
    else {
        ui->tabWidgetExpected->setTabText(2, current.simplified());
    }
}

void MainWindow::onActionLoadYAMLTriggered()
{
    // qDebug()<< __func__;
    if(!confirmDiscardTestDatasetChanges()) {
        return;
    }
    fileOpenSingleFile();
}

bool MainWindow::generateTestDataFromResource(const QString& dataPrefix)
{
    // qDebug() << __func__ << dataPrefix;

    // Destination path is in CWD + dataPrefix
    QString baseOutputPath = dataPrefix;
    baseOutputPath.remove(":/"); // Make it a relative path
    // qDebug() << __func__ << baseOutputPath;
    // baseOutputPath = QtNoid::App::Core::appExeOrAppBundlePathAsDir().absoluteFilePath(baseOutputPath);
    baseOutputPath =QDir::cleanPath(QtNoid::App::Core::appExeOrAppBundleDirPath() + "/" + baseOutputPath);
    // qDebug() << __func__ << baseOutputPath;
    // qDebug() << __func__ << QtNoid::App::Core::appExeOrAppBundlePathAsDir();

    QDir(baseOutputPath).removeRecursively();

    QtNoid::Common::File QtNoidFile;
    const QStringList testDataFiles = QtNoidFile.listSubPathRecursively(dataPrefix);

    QtNoid::UiCommon::FileCopyProgressDlg dialog("Copying Test Data", this);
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


void MainWindow::onActionManageProjectResourcesTriggered()
{
    // qDebug() << __func__;
    frmManageProjectResources dialog(this);
    dialog.setSourceBasePath(QtNoid::App::Core::appExeOrAppBundlePathAsDir().absolutePath());
    dialog.setDestinationBasePath(SOURCE_FILES_PATH);
    dialog.setSourceFolder(QtNoid::App::Core::appExeOrAppBundlePathAsDir().absoluteFilePath("TestData"));
    dialog.setDestinationFolder(QDir(SOURCE_FILES_PATH).absoluteFilePath("resources/TestData"));

    // Restore Geometry
    auto pageName = QtNoid::App::Core::groupNameFromObjectOrClass(dialog);
    dialog.restoreGeometry(appConfig->restoreAsByteArray(
        "Geometry", dialog.saveGeometry(), pageName));

    dialog.exec();

    appConfig->saveValue("Geometry", dialog.saveGeometry(), pageName);
}


void MainWindow::setYamlTestCollectionListCurrent(qsizetype newYamlTestCollectionListCurrent)
{
    // qDebug() << __func__ <<"NewIndex:" << newYamlTestCollectionListCurrent << m_yamlTestCollectionList.count()
    //          << m_yamlTestCollectionListCurrent;

    if(newYamlTestCollectionListCurrent + 1 > m_yamlTestCollectionList.count()) {
        m_yamlTestCollectionListCurrent = m_yamlTestCollectionList.count() - 1;
    }
    else if(newYamlTestCollectionListCurrent < 0 ) {
        m_yamlTestCollectionListCurrent = 0;
    }
    else {
        m_yamlTestCollectionListCurrent = newYamlTestCollectionListCurrent;
    }
}

QString MainWindow::collectionFolderRefine(const QString &path) const
{
    // qDebug() << __func__ << path;

    QDir dir;
    QFileInfo FI(path);
    if(FI.isFile()) {
        // We need to move backward
        dir.setPath(FI.absolutePath());
        dir.cdUp();
        return dir.absolutePath();
    }
    else if(FI.isDir()) {
        dir.setPath(path);
        bool hasNoSubfolders = dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot).isEmpty();
        if(hasNoSubfolders){
            // We need to move upward since this is the last folder before files
            dir.cdUp();
        }
        else {
            // We need to move downward
            while(true) {
                const QStringList entries = dir.entryList(QDir::AllEntries | QDir::NoDotAndDotDot);
                if (entries.isEmpty()) {
                    // We get NO folders, let's stop
                    break;
                }
                if (entries.count() > 1) {
                    // We get multiple folders, let's stop
                    break;
                }
                dir.setPath(dir.absoluteFilePath(entries.first()));
                if(!dir.exists()){
                    // It's an error
                    qDebug() << Q_FUNC_INFO << "dir:" << dir.absolutePath();
                    break;
                }
            }
        }


        return dir.absolutePath();
    }
    // This is an error
    return {};
}

void MainWindow::saveTestDataset()
{
    frmSaveDataset dialog(this);
    dialog.setCollectionFolder(ui->txtCollectionFolder->currentText());
    QString yamlFilePath = ui->txtCurrentFile->currentText();
    if(!yamlFilePath.isEmpty()){
        QFileInfo fileInfo(yamlFilePath);
        yamlFilePath = fileInfo.path();
    }
    dialog.setDatasetFolder(yamlFilePath);
    dialog.setSaveDescription(ui->txtDescription->isModified());
    dialog.setSaveInputYAML(ui->txtYAML->document()->isModified());
    dialog.setSaveExpectedJSON(ui->txtJsonExpected->document()->isModified());
    dialog.setSaveExpectedTokens(ui->txtTokensExpected->document()->isModified());
    dialog.setSaveErrorFile(ui->txtErrorExpected->document()->isModified());

    if(dialog.exec() == 0) {
        // Request not accepted
        return;
    }

    // Create the collection folder if needed
    auto collectionFolder = dialog.collectionFolder();
    if(!QDir::isAbsolutePath(collectionFolder)) {
        collectionFolder = QtNoid::App::Core::appExeOrAppBundlePathAsDir().absoluteFilePath(collectionFolder);
    }
    QString outFolderPath(QDir::cleanPath(collectionFolder + QDir::separator() + dialog.datasetFolder()) + "/");

    auto res = QDir().mkpath(outFolderPath);
    if(!res) {
        qDebug() << __func__ << "Error creating subfolder" << outFolderPath;
    }

    // Update or save description
    do{
        if(!dialog.saveDescription())
            break;

        const QString description = ui->txtDescription->text();
        QSaveFile descriptionFile(outFolderPath + "===");
        if (!descriptionFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, tr("Error"),
                                 tr("Cannot open file %1: %2").arg(descriptionFile.fileName(),
                                                                   descriptionFile.errorString()));
            break;
        }
        QTextStream out(&descriptionFile);
        out << description;
        out.flush();
        if(!descriptionFile.commit()){
            QMessageBox::warning(this, tr("Error"),
                                 tr("Error saving file %1: %2").arg(descriptionFile.fileName(),
                                                                   descriptionFile.errorString()));
            break;
        }
        ui->txtDescription->setModified(false);
        updateUI_descriptionLabel();
    } while(false);


    // Update or save input YAML
    do{
        if(!dialog.saveInputYAML())
            break;

        const QString inYaml = ui->txtYAML->toPlainText();
        QSaveFile yamlFile(outFolderPath + "in.yaml");
        if (!yamlFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, tr("Error"),
                                 tr("Cannot open file %1: %2")
                                     .arg(yamlFile.fileName(),
                                          yamlFile.errorString()));
            break;
        }
        QTextStream out(&yamlFile);
        out << inYaml;
        out.flush();
        if(!yamlFile.commit()){
            QMessageBox::warning(this, tr("Error"),
                                 tr("Cannot save file %1: %2")
                                     .arg(yamlFile.fileName(),
                                          yamlFile.errorString()));
            break;
        }
        ui->txtYAML->document()->setModified(false);
        updateUI_tabInputYamlTitle();
    } while(false);


    // Update or save Expected JSON
    do{
        if(!dialog.saveExpectedJSON())
            break;

        const QString inJson = ui->txtJsonExpected->toPlainText();
        QSaveFile jsonFile(outFolderPath + "in.json");
        if (!jsonFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, tr("Error"),
                                 tr("Cannot open file %1: %2")
                                     .arg(jsonFile.fileName(),
                                          jsonFile.errorString()));
            break;
        }
        QTextStream out(&jsonFile);
        out << inJson;
        out.flush();
        if(!jsonFile.commit()){
            QMessageBox::warning(this, tr("Error"),
                                 tr("Cannot save file %1: %2")
                                     .arg(jsonFile.fileName(),
                                          jsonFile.errorString()));
            break;
        }
        ui->txtJsonExpected->document()->setModified(false);
        updateUI_tabExpectedJsonTitle();
    } while(false);

    // Update or save Expected TOKENS
    do{
        if(!dialog.saveExpectedTokens())
            break;

        const QString inTokens = ui->txtTokensExpected->toPlainText();
        QSaveFile tokensFile(outFolderPath + "test.event");
        if (!tokensFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, tr("Error"),
                                 tr("Cannot open file %1: %2")
                                     .arg(tokensFile.fileName(),
                                          tokensFile.errorString()));
            break;
        }
        QTextStream out(&tokensFile);
        out << inTokens;
        out.flush();

        if(!tokensFile.commit()){
            QMessageBox::warning(this, tr("Error"),
                                 tr("Cannot save file %1: %2")
                                     .arg(tokensFile.fileName(),
                                          tokensFile.errorString()));
            break;
        }
        ui->txtTokensExpected->document()->setModified(false);
        updateUI_tabExpectedTokensTitle();
    } while(false);

    do {
        if(!dialog.saveErrorFile())
            break;

        const QString inErrors = ui->txtErrorExpected->toPlainText();
        if(inErrors.isEmpty()){
            // Delete the file if exists
            QFile errorFile(outFolderPath + "error");
            if(errorFile.exists() && !errorFile.remove()){
                QMessageBox::warning(this, tr("Error"),
                                     tr("Cannot remove file %1: %2")
                                         .arg(errorFile.fileName(),
                                              errorFile.errorString()));
                break;
            }
        }
        else {
            QSaveFile errorFile(outFolderPath + "error");
            if (!errorFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QMessageBox::warning(this, tr("Error"),
                                     tr("Cannot open file %1: %2")
                                         .arg(errorFile.fileName(),
                                              errorFile.errorString()));
                break;
            }
            QTextStream out(&errorFile);
            out << inErrors;
            out.flush();
            if(!errorFile.commit()){
                QMessageBox::warning(this, tr("Error"),
                                     tr("Cannot save file %1: %2")
                                         .arg(errorFile.fileName(),
                                              errorFile.errorString()));
                break;
            }
        }
        ui->txtErrorExpected->document()->setModified(false);
        updateUI_tabExpectedErrorTitle();
    } while(false);

    // Did the user changed the folder or the test set?
    // Let's reload the dataset
    bool folderChanged = ui->txtCollectionFolder->currentText() !=  dialog.collectionFolder();
    folderChanged |= yamlFilePath !=  dialog.datasetFolder();
    // qDebug() << Q_FUNC_INFO << "folderChanged" << folderChanged;
    if(folderChanged) {
        saveTestDataset_updateCurrentSelectedFile(dialog.collectionFolder(), dialog.datasetFolder());
    }

}


void MainWindow::saveTestDataset_updateCurrentSelectedFile(const QString &collectionFolder,
                                                           const QString &datasetFolder)
{
    // qDebug() << Q_FUNC_INFO << collectionFolder;

    QSignalBlocker blocker(ui->txtCollectionFolder);
    setCollectionFolderPath(collectionFolder);
    updateUI_scanTestCollectionFolder(collectionFolderPath());

    // Now let's search the index of the current file using the dataset folder
    const QString target = QDir::cleanPath(datasetFolder);
    auto it = std::find_if(m_yamlTestCollectionList.cbegin(), m_yamlTestCollectionList.cend(),
                           [&](const QString& path) {
                               const QString folder = QDir::cleanPath(QFileInfo(path).path());
                               return folder == target || folder.endsWith('/' + target);
                           });

    if (it == m_yamlTestCollectionList.cend()) {
        // Dataset Folder not found
        return;
    }
    qsizetype index = std::distance(m_yamlTestCollectionList.cbegin(), it);
    // qDebug() << Q_FUNC_INFO << "index:" << index << "target:" << target;
    m_yamlTestCollectionListCurrent = index;
    updateUI_loadCurrentTest();
}

void MainWindow::saveSingleFile()
{
    const QString yaml = ui->txtYAML->toPlainText();
    // qDebug() << __func__<< yaml.size();

    const QString fileName = singleFilePath();
    if(QFileInfo::exists(fileName)) {
        const auto answer = QMessageBox::warning(this, tr("Save YAML File"),
                                                 tr("%1 already exists.\nDo you want to overwrite it?")
                                                     .arg(QDir::toNativeSeparators(fileName)),
                                                 QMessageBox::Yes | QMessageBox::No,
                                                 QMessageBox::No);
        if (answer != QMessageBox::Yes)
            return;
    }

    const QString savedFile = QtNoid::Common::File::saveAsTextFile(yaml, fileName);
    if(savedFile.isEmpty()){
        QMessageBox::warning(this, tr("Save YAML File"),
                             tr("Cannot open %1:\n%2").arg(QDir::toNativeSeparators(fileName)));
        return;
    }

    ui->txtYAML->document()->setModified(false);
    QFileInfo FI(savedFile);
    const QString bytes = QtNoid::Common::Scale::autoUpToExaByte(FI.size());
    updateUI_statusBar(tr("Saved %1 - %2").arg(QDir::toNativeSeparators(fileName), bytes));

}

void MainWindow::saveAsSingleFile()
{    
    // qDebug() << __func__;
    const QString currentPath = singleFilePath();

    const QString fileName = QFileDialog::getSaveFileName(this,
                                 tr("Save as YAML File"),
                                 currentPath,
                                 tr("YAML Files (*.yml *.yaml);;All Files (*)"));

    if (fileName.isEmpty())
        return;

    setSingleFilePath(fileName);
    saveSingleFile();
}

void MainWindow::updateUI_loadSingleYamlFile(const QString &yamlFile)
{
    // qDebug() << __func__ << yamlFile;
    QString yamlContent = QtNoid::Common::File::readAsString(yamlFile);
    ui->txtYAML->setPlainText(yamlContent);
    ui->txtYAML->setToolTip(yamlFile);
}


void MainWindow::updateUI_loadYamlFile(const QString &testPath)
{
    // qDebug() << __func__ << testPath;
    QString yamlFilePath;
    QString yamlContent = QtNoid::Common::File::readAsString("in.yaml", testPath, "*", nullptr, &yamlFilePath);
    ui->txtYAML->setPlainText(yamlContent);
    ui->txtYAML->setToolTip(yamlFilePath);
    return;
}

void MainWindow::updateUI_loadExpectedFiles(const QString& testPath)
{
    // qDebug() << __func__ << testPath;

    if(testPath.isEmpty())
        return;

    ui->txtTokensExpected->clear();

    // Load Expected JSON file
    QString jsonFilePath;
    ui->txtJsonExpected->setPlainText(
        QtNoid::Common::File::readAsString("in.json", testPath, "*", nullptr, &jsonFilePath));
    ui->txtJsonExpected->setToolTip(jsonFilePath);
    ui->tabWidgetExpected->setCurrentWidget(ui->tabJsonExpected);

    // Look for "error" file in the same folder and switch to page if present
    bool ok;
    QString errorFilePath;
    QString errorContent = QtNoid::Common::File::readAsString("error", testPath, "*", &ok, &errorFilePath);
    if(ok) {
        if(errorContent.isEmpty()){
            errorContent = "Error file is present but it is empty";
        }
        ui->txtErrorExpected->setToolTip(errorFilePath);
        ui->txtErrorExpected->setPlainText(errorContent);
        ui->tabWidgetExpected->setCurrentWidget(ui->tabErrorExpected);
    }
    else {
        ui->txtErrorExpected->clear();
    }

    // Look for "test.event" tokens file
    QString tokensFilePath;
    ui->txtTokensExpected->setPlainText(
        QtNoid::Common::File::readAsString("test.event", testPath, "*", nullptr, &tokensFilePath));
    ui->txtTokensExpected->setToolTip(tokensFilePath);

    return;
}

void MainWindow::updateUI_loadDescription(const QString &testPath)
{
    // qDebug() << __func__ << testPath;
    QString descriptionFilePath;
    ui->txtDescription->setText(
        QtNoid::Common::File::readAsString("===", testPath, "*", nullptr, &descriptionFilePath)
    );
    ui->txtDescription->setModified(false);
}


void MainWindow::updateUI_convertYamlToJson()
{
    QString yamlText = ui->txtYAML->toPlainText();

    if(yamlText.isEmpty()) {
        ui->txtJsonOutput->clear();
        ui->txtErrorOutput->clear();
        return;
    }


    QtNoid::Json::Yaml2Json converter(this);
    converter.setYaml(yamlText);
    ui->txtJsonOutput->setPlainText(converter.jsonAsString());
    ui->txtErrorOutput->setPlainText(converter.errorString());

    if(converter.errorString().isEmpty()) {
        ui->tabWidgetOutput->setCurrentWidget(ui->tabOutputJson);
    }
    else {
        ui->tabWidgetOutput->setCurrentWidget(ui->tabOutputErrors);
    }
}

void MainWindow::onPreviousTest()
{
    if(!confirmDiscardTestDatasetChanges()) {
        return;
    }
    auto current = m_yamlTestCollectionListCurrent;
    setYamlTestCollectionListCurrent(--current);
    updateUI_loadCurrentTest();
}


void MainWindow::onNextTest()
{
    if(!confirmDiscardTestDatasetChanges()) {
        return;
    }
    auto current = m_yamlTestCollectionListCurrent;
    setYamlTestCollectionListCurrent(++current);
    updateUI_loadCurrentTest();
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


void MainWindow::createNewTestDataset()
{
    if(!confirmDiscardTestDatasetChanges()) {
        return;
    }

    frmNewDataset dialog(this);
    dialog.setRootFolder(ui->txtCollectionFolder->currentText());
    if(dialog.exec() == 0) {
        // Request not accepted
        return;
    }

    // qDebug() << __func__ << dialog.rootFolder();
    // qDebug() << __func__ << dialog.datasetFolder();
    // qDebug() << __func__ << dialog.description();
    // qDebug() << __func__ << dialog.yamlInput();    
    QString collectionPath = QDir::cleanPath(dialog.rootFolder() + "/" + dialog.datasetFolder());
    const QDir collectionDir(collectionPath);

    // Save description as specified in the dialog
    const QString &description = dialog.description();
    QSaveFile descriptionFile(collectionDir.absoluteFilePath("==="));
    if (!descriptionFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << __func__ << "Error Opening" << descriptionFile.fileName() << descriptionFile.errorString();
    }
    QTextStream descriptionOut(&descriptionFile);
    descriptionOut << description;
    descriptionOut.flush();
    if(!descriptionFile.commit()){
        qDebug() << __func__ << "Error saving" << descriptionFile.fileName() << descriptionFile.errorString();
    }

    // Save YAML text as specified in the dialog
    QSaveFile yamlFile(collectionDir.absoluteFilePath("in.yaml"));
    if (!yamlFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << __func__ << "Error Opening" << yamlFile.fileName() << yamlFile.errorString();;
    }
    QTextStream yamlOut(&yamlFile);
    yamlOut << dialog.yamlInput();
    yamlOut.flush();
    if(!yamlFile.commit()){
        qDebug() << __func__ << "Error saving" << yamlFile.fileName() << yamlFile.errorString();
    }

    // Update the main folder if it is new
    saveTestDataset_updateCurrentSelectedFile(dialog.rootFolder(), dialog.datasetFolder());
}



void MainWindow::onActionOpen_JsonYamlToJsonTestSuite_mdTriggered()
{
    // User Guide embedded in the resources (resources/Help, prefix /Help)
    const QString userGuide = QStringLiteral(":/Help/JsonYamlToJsonTestSuiteUserGuide.md");

    const QString title = tr("%1: User Guide").arg(windowTitle().remove(QStringLiteral("[*]")));
    QtNoid::UiCommon::EmbeddedMdHelpDlg dialog(title, this);
    if (!dialog.setMdFile(userGuide)) {
        QMessageBox::warning(this, tr("Error"), tr("Unable to open: %1").arg(userGuide));
        return;
    }
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(&dialog);
    dialog.restoreGeometry(appConfig->restoreAsByteArray("geometry", dialog.saveGeometry(), pageName));
    dialog.exec();
    appConfig->saveValue("geometry", dialog.saveGeometry(), pageName);
}

void MainWindow::onActionAboutTriggered()
{
    const QString text = tr(
        "<h3>%1</h3>"
        "<p>Example application of the <b>QtNoid</b> libraries: it tests the YAML to JSON "
        "conversion of <code>QtNoid::Json::Yaml2Json</code> against collections of test data, "
        "such as the official YAML test suite.</p>"
        "<p>Built with Qt %2, running on Qt %3.</p>"
        "<p><a href=\"https://github.com/g-gualeni/QtNoid2\">github.com/g-gualeni/QtNoid2</a></p>")
        .arg(windowTitle().remove(QStringLiteral("[*]")), QStringLiteral(QT_VERSION_STR), QString::fromLatin1(qVersion()));

    QMessageBox::about(this, tr("About %1").arg(windowTitle().remove(QStringLiteral("[*]"))), text);
}

void MainWindow::setCollectionFolderPath(const QString& path)
{
    if(path.isEmpty()) {  // Set an empty path
        int index = ui->txtCollectionFolder->findText({});
        if (index == -1) {
            ui->txtCollectionFolder->addItem({});
        }
        ui->txtCollectionFolder->setCurrentText({});
        return;
    }

    // Remove root
    const QString &folderPath = QtNoid::App::Core::appExeOrAppBundlePathAsDir().relativeFilePath(path);

    // Add the folder to the comboBox if it's not already there
    int index = ui->txtCollectionFolder->findText(folderPath);

    if (index == -1) {
        ui->txtCollectionFolder->addItem(folderPath);
        ui->txtCollectionFolder->setCurrentIndex(ui->txtCollectionFolder->count() - 1);
    } else {
        ui->txtCollectionFolder->setCurrentIndex(index);
    }
}

QString MainWindow::collectionFolderPath() const
{
    auto collectionPath = ui->txtCollectionFolder->currentText();
    if(collectionPath.isEmpty()) {
        return {};
    }
    if(QDir::isAbsolutePath(collectionPath)) {
        return collectionPath;
    }

    const QString resPath = QDir::cleanPath(QtNoid::App::Core::appExeOrAppBundleDirPath() +
                                   QDir::separator() + collectionPath);

    return resPath;
}

void MainWindow::setSingleFilePath(const QString& path)
{
    const QString &rel = QtNoid::Common::File::tryToGetSubFolderOfAppFolder(path);
    ui->txtSingleFilePath->setText(rel);
}

QString MainWindow::singleFilePath() const
{
    QString current = ui->txtSingleFilePath->text();
    // qDebug() << __func__ << current <<"isRelativePath:" << QDir::isRelativePath(current);
    if(QDir::isRelativePath(current)){
        current = QtNoid::App::Core::appExeOrAppBundlePathAsDir().absoluteFilePath(current);
    }
    return current;
}

QString MainWindow::currentTestAbsolutePath() const
{
    const QString yamlFilePath = m_yamlTestCollectionList.value(m_yamlTestCollectionListCurrent, {});
    if(yamlFilePath.isEmpty()) {
        return {};
    }
    QFileInfo FI(yamlFilePath);

    const QString collectionFullPath = collectionFolderPath()
                                         + QDir::separator() + FI.path();

    return collectionFullPath;
}

QString MainWindow::yamlFullPathFromCollectionList() const
{
    const QString yamlFilePath = m_yamlTestCollectionList.value(m_yamlTestCollectionListCurrent, {});
    if(yamlFilePath.isEmpty()) {
        return {};
    }

    const QString absoluteYamlFilePath = collectionFolderPath()
                                         + QDir::separator() + yamlFilePath;

    return absoluteYamlFilePath;
}

QString MainWindow::yamlStatusBarMsgFromCollectionList() const
{
    const QString yamlFilePath = m_yamlTestCollectionList.value(m_yamlTestCollectionListCurrent, {});
    if(yamlFilePath.isEmpty()) {
        return {};
    }
    auto relPath = ui->txtCollectionFolder->currentText();

    const QString path = relPath + QDir::separator() + yamlFilePath;

    const QString msg = QString(" - %1/%2")
                            .arg(m_yamlTestCollectionListCurrent+1)
                            .arg(m_yamlTestCollectionList.count());


    return path + msg;
}

void MainWindow::setCurrentSourceWidget(QWidget* widget)
{
    if(ui->tabWidgetSource->currentWidget() == ui->tabSingleFile){
        // Single File Tab
        const QString fileName = singleFilePath();
        updateUI_loadSingleYamlFile(fileName);
        updateUI_tabInputYamlTitle();
        updateUI_convertYamlToJson();
        updateUI_recentFiles(fileName);
        updateUI_statusBar(fileName);
    }
    else {
        ui->tabWidgetSource->setCurrentWidget(ui->tabSingleFile);
    }


}

bool MainWindow::isSourceChangeRequest(QObject *watched, QEvent *event) const
{
    if (watched == ui->tabWidgetSource && event->type() == QEvent::KeyPress) {
        auto *key = static_cast<QKeyEvent*>(event);
        const bool ctrl = key->modifiers() & Qt::ControlModifier;
        return ctrl && (key->key() == Qt::Key_Tab    || key->key() == Qt::Key_Backtab ||
                        key->key() == Qt::Key_PageUp || key->key() == Qt::Key_PageDown);
    }

    QTabBar *bar = ui->tabWidgetSource->tabBar();
    if (watched == bar) {
        switch (event->type()) {
        case QEvent::MouseButtonPress: {
            auto *mouse = static_cast<QMouseEvent*>(event);
            const int index = bar->tabAt(mouse->position().toPoint());
            return mouse->button() == Qt::LeftButton && index >= 0 && index != bar->currentIndex();
        }
        case QEvent::Wheel:
        case QEvent::KeyPress:
            return true;
        default:
            break;
        }
    }
    return false;
}

bool MainWindow::confirmDiscardTestDatasetChanges()
{
    if (!isTestDatasetModified()) {
        // No need to ask the user
        return true;
    }

    const auto answer = QMessageBox::warning(this, tr("YAML modified"),
                                             tr("The test has been modified.\nShould we discard all the changes.\n\nContinue?"),
                                             QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    return answer == QMessageBox::Yes;
}


bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (isSourceChangeRequest(watched, event) && !confirmDiscardTestDatasetChanges())
        return true;                              // evento scartato: il tab non cambia
    return QMainWindow::eventFilter(watched, event);
}



void MainWindow::onActionTestFileListTriggered()
{
    qDebug() << __func__ << QDir(":TestData").entryList();


    const QStringList &resList = QtNoid::Common::File::listPathRecursively(":TestData");
    const QString &path = QtNoid::Common::File::saveAsTextFile(resList, "ResContent.txt");
    qDebug() << __func__ << path;


}

void MainWindow::onCmdConvertToYAMLClicked()
{
    qDebug() << __func__ << "Need to be implemented";
}




void MainWindow::deleteSingleFile()
{
    // singleFilePath() returns the application folder when the path is empty
    if(ui->txtSingleFilePath->text().isEmpty()) {
        return;
    }

    const QString fileName = singleFilePath();
    const QString nativeName = QDir::toNativeSeparators(fileName);

    if(!QFileInfo(fileName).isFile()) {
        QMessageBox::warning(this, tr("Delete YAML File"),
                             tr("%1 does not exist.").arg(nativeName));
        m_recentFiles.removeFile(fileName);
        clearSingleFile();
        return;
    }

    QString question = tr("Move %1 to the trash?").arg(nativeName);
    if(ui->txtYAML->document()->isModified()) {
        question += tr("\n\nThe unsaved changes will be lost.");
    }
    const auto answer = QMessageBox::question(this, tr("Delete YAML File"), question,
                                              QMessageBox::Yes | QMessageBox::No,
                                              QMessageBox::No);
    if(answer != QMessageBox::Yes) {
        return;
    }

    if(!QFile::moveToTrash(fileName)) {
        QMessageBox::warning(this, tr("Delete YAML File"),
                             tr("Cannot move %1 to the trash.").arg(nativeName));
        return;
    }

    m_recentFiles.removeFile(fileName);
    clearSingleFile();
    updateUI_statusBar(tr("Moved to the trash: %1").arg(nativeName));
}

void MainWindow::updateUI_loadCurrentTest()
{
    updateUI_txtCurrentFile();
    updateUI_progressBar();
    updateUI_cmdPrevNext();
    const QString &testPath = currentTestAbsolutePath();
    updateUI_loadDescription(testPath);
    updateUI_descriptionLabel();
    updateUI_loadYamlFile(testPath);
    updateUI_tabInputYamlTitle();
    updateUI_loadExpectedFiles(testPath);
    updateUI_tabExpectedJsonTitle();
    updateUI_tabExpectedErrorTitle();
    updateUI_tabExpectedTokensTitle();
    updateUI_convertYamlToJson();
    updateUI_statusBar(yamlStatusBarMsgFromCollectionList());
}


void MainWindow::deleteTestDataset()
{
    const QString yamlRelPath = m_yamlTestCollectionList.value(m_yamlTestCollectionListCurrent);
    if(yamlRelPath.isEmpty()) {
        return;
    }

    // Dataset folder relative to the collection, e.g. "Array-001"
    const QString datasetFolder = QDir::cleanPath(QFileInfo(yamlRelPath).path());

    // in.yaml directly in the collection folder: deleting its folder
    // would delete the whole collection
    if(datasetFolder == ".") {
        QMessageBox::warning(this, tr("Delete Dataset"),
                             tr("The test is in the root of the collection folder.\n"
                                "Delete it from the file manager."));
        return;
    }

    const QString datasetPath = currentTestAbsolutePath();
    const QString nativePath = QDir::toNativeSeparators(QDir::cleanPath(datasetPath));

    // Other tests inside the dataset folder (e.g. "UKK6/00/in.yaml") are deleted too
    const QString prefix = datasetFolder + '/';
    const auto nestedTests = std::count_if(m_yamlTestCollectionList.cbegin(), m_yamlTestCollectionList.cend(),
                                           [&](const QString& path) { return path.startsWith(prefix); });

    QString question = tr("Move the dataset folder to the trash?\n\n%1").arg(nativePath);
    if(nestedTests > 0) {
        question += tr("\n\nThe folder contains %1 other tests, they will be deleted too.").arg(nestedTests);
    }
    if(isTestDatasetModified()) {
        question += tr("\n\nThe unsaved changes will be lost.");
    }

    const auto answer = QMessageBox::question(this, tr("Delete Dataset"), question,
                                              QMessageBox::Yes | QMessageBox::No,
                                              QMessageBox::No);
    if(answer != QMessageBox::Yes) {
        return;
    }

    if(!QFile::moveToTrash(datasetPath)) {
        QMessageBox::warning(this, tr("Delete Dataset"),
                             tr("Cannot move %1 to the trash.").arg(nativePath));
        return;
    }

    // Rescan the collection and stay at the same position (or on the last test)
    const qsizetype oldIndex = m_yamlTestCollectionListCurrent;
    updateUI_scanTestCollectionFolder(collectionFolderPath());
    setYamlTestCollectionListCurrent(oldIndex);
    updateUI_loadCurrentTest();
    updateUI_statusBar(tr("%1 moved to trash").arg(nativePath));

}

bool MainWindow::isTestDatasetModified() const
{
    return ui->txtDescription->isModified()
        || ui->txtYAML->document()->isModified()
        || ui->txtJsonExpected->document()->isModified()
        || ui->txtErrorExpected->document()->isModified()
        || ui->txtTokensExpected->document()->isModified();
}


void MainWindow::clearSingleFile()
{
    ui->txtSingleFilePath->clear();
    ui->txtYAML->clear();
    ui->txtYAML->document()->setModified(false);
    updateUI_tabInputYamlTitle();
    ui->txtJsonOutput->clear();
    ui->txtErrorOutput->clear();
}


