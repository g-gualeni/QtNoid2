#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QtNoidUiCommon/QtNoidUiCommon>
#include <QtNoidCommon/QtNoidCommon>
#include <QtNoidApp/QtNoidApp>
#include <QMessageBox>
#include <QFileInfo>
#include <QFileDialog>
#include <QStorageInfo>
#include <QProgressDialog>
#include <QStatusBar>
#include <QRandomGenerator>
#include <QDesktopServices>



MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->cmdStartWidget, &QPushButton::clicked, this, &MainWindow::onCmdStartWidgetClicked);
    m_screenshotShortcut = QtNoid::App::Development::initFullDialogGrabShortcut(this);
    setWindowTitle("QtNoid::UiCommon::FileCopyProgressDlg Basic Usage");

    customizeUI();
    customizeUI_initDevelopment();

    initAppConfigFile();
    restoreFromAppConfig();

    // -> Must be AFTER restoreFromAppConfig
    m_recentFiles.setAction(ui->actionRecent_Test_Folders);
    connect(&m_recentFiles, &QtNoid::UiCommon::RecentFiles::fileSelected, this, [&](const QString& folderPath){
        updateUI_TestFolder(folderPath);
    });

}

MainWindow::~MainWindow()
{
    saveToAppConfig();
    delete ui;
}

void MainWindow::updateUI_TestFolder(const QString &absolutePath)
{
    QString relPathFolder = QtNoid::Common::File::tryToGetSubFolderOfAppFolder(absolutePath);

    if(ui->txtTestFolder->findText(relPathFolder) == -1) {
        ui->txtTestFolder->addItem(relPathFolder);
    }
    ui->txtTestFolder->setCurrentIndex(ui->txtTestFolder->findText(relPathFolder));
}


void MainWindow::customizeUI()
{
    ui->ctrCopyProgress->setVisible(false);



    ui->txtFileSize->setRange(1, 1024 * 1024);      // File Size
    ui->txtFileSize->setSuffix(" kB");
    connect(ui->txtFileSize, &QSpinBox::valueChanged, this, &MainWindow::onTxtFileSizeValueChanged);

    ui->txtFileCount->setRange(1, 100*1000);         // File Count (total)
    connect(ui->txtFileCount, &QSpinBox::valueChanged, this, &MainWindow::onTxtFileCountValueChanged);

    ui->txtFoldersCount->setRange(1, 9999);           // Folders Count (total)
    connect(ui->txtFoldersCount, &QSpinBox::valueChanged, this, &MainWindow::onTxtFoldersCountValueChanged);

    ui->txtFoldersDepth->setRange(1, 10);             // Folders Depth
    connect(ui->txtFoldersDepth, &QSpinBox::valueChanged, this, &MainWindow::onTxtFoldersDepthValueChanged);

    ui->lblGenerateTestFolders->setVisible(false);

    // Cmd
    connect(ui->cmdSelectFolder, &QPushButton::clicked, this, &MainWindow::onCmdSelectFolderClicked);
    connect(ui->cmdGenerateTestFolder, &QPushButton::clicked, this, &MainWindow::onCmdGenerateTestFolderClicked);

    connect(ui->cmdStartWidget, &QPushButton::toggled, this, &MainWindow::onCmdStartWidgetToggled);
    connect(ui->cmdStartModal, &QPushButton::toggled, this, &MainWindow::onCmdStartModalToggled);
    connect(ui->cmdStartDialog, &QPushButton::toggled, this, &MainWindow::onCmdStartDialogToggled);



    // Actions
    connect(ui->actionStart_Copy_as_Widget, &QAction::triggered, this, &MainWindow::onActionStart_Copy_as_WidgetTriggered);
    connect(ui->actionStart_Copy_As_Dialog, &QAction::triggered, this, &MainWindow::onActionStart_Copy_As_DialogTriggered);
    connect(ui->actionStart_Copy_as_Modal, &QAction::triggered, this, &MainWindow::onActionStart_Copy_as_ModalTriggered);
    connect(ui->actionOpen_Test_Folder, &QAction::triggered, this, &MainWindow::onActionOpen_Test_FolderTriggered);
    connect(ui->actionHelp, &QAction::triggered, this, &MainWindow::onActionHelpTriggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onActionAboutTriggered);
    connect(ui->actionAbout_Qt, &QAction::triggered, qApp, &QApplication::aboutQt);

    // CTR Copy Progress
    connect(ui->ctrCopyProgress, &QtNoid::UiCommon::FileCopyProgressWidget::finished, this, [&](){
        qDebug() << "ui->ctrCopyProgress - finished" << ui->ctrCopyProgress->copiedCount();
    });
    connect(ui->ctrCopyProgress, &QtNoid::UiCommon::FileCopyProgressWidget::canceled, this, [&](){
        qDebug() << "ui->ctrCopyProgress - canceled" << ui->ctrCopyProgress->copiedCount();
    });

}



void MainWindow::customizeUI_initDevelopment()
{
    QMenu* developmentMenu = ui->menuDevelopment;
#ifdef QT_NO_DEBUG
    // Hide the Development menu when in release
    developmentMenu->menuAction()->setVisible(false);
    return;
#else
    connect(developmentMenu, &QMenu::aboutToShow, this, &MainWindow::saveToAppConfig);
    developmentMenu->addSeparator();
    // qDebug() << __func__ << SOURCE_FILES_PATH;
    QtNoid::App::Development::createInitConfigFromResourcesMenuAction(developmentMenu, ":/");
    QtNoid::App::Development::createSaveCurrentConfigToProjectMenuAction(developmentMenu, SOURCE_FILES_PATH);

    // Update the configuration if the config file is reloaded.
    connect(appConfig, &QtNoid::App::ConfigFile::fileLoaded, this, [this](){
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
    QFile newFile(":/" +  QFileInfo(appConfigFile).fileName());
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
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    restoreGeometry(appConfig->restoreAsByteArray("geometry", saveGeometry(), pageName));

    m_recentFiles.setFiles(appConfig->restoreAsStringList("recentTestFolders", {}, pageName));

    // Load last collection configuration
    auto comboJ = appConfig->restoreAsJson("txtTestFolder", {}, pageName);
    QtNoid::UiCommon::Core::restoreComboBoxTextItems(ui->txtTestFolder, comboJ);

    ui->txtFileSize->setValue(appConfig->restoreAsInt("txtFileSize", 0, pageName));
    ui->txtFileCount->setValue(appConfig->restoreAsInt("txtFileCount", 0, pageName));
    ui->txtFoldersDepth->setValue(appConfig->restoreAsInt("txtFoldersDepth", 0, pageName));
    ui->txtFoldersCount->setValue(appConfig->restoreAsInt("txtFoldersCount", 0, pageName));
}



void MainWindow::saveToAppConfig()
{
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    appConfig->saveValue("geometry", saveGeometry(), pageName);

    appConfig->saveValue("recentTestFolders", m_recentFiles.files(), pageName);

    auto comboJ = QtNoid::UiCommon::Core::saveComboBoxTextItems(ui->txtTestFolder);
    appConfig->saveValue("txtTestFolder", comboJ, pageName);

    appConfig->saveValue("txtFileSize", ui->txtFileSize->value(), pageName);
    appConfig->saveValue("txtFileCount", ui->txtFileCount->value(), pageName);
    appConfig->saveValue("txtFoldersDepth", ui->txtFoldersDepth->value(), pageName);
    appConfig->saveValue("txtFoldersCount", ui->txtFoldersCount->value(), pageName);

}

// Deletes all the folders inside testDir, with their content.
// The files directly inside testDir are not touched.
bool MainWindow::removeSubFolders(const QDir &testDir)
{
    const QStringList folders = testDir.entryList(QDir::Dirs | QDir::Hidden | QDir::NoSymLinks | QDir::NoDotAndDotDot);
    if(folders.isEmpty()) {
        return true;
    }
    const auto answer = QMessageBox::warning(this, tr("Generate"),
                                            tr("%1 folder(s) and all their content will be permanently deleted from:\n\n%2\n\nContinue?")
                                                .arg(folders.size())
                                                .arg(QDir::toNativeSeparators(testDir.absolutePath())),
                                            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if(answer != QMessageBox::Yes) {
        return false;
    }

    for(const QString& folder : folders) {
        QDir subDir(testDir.absoluteFilePath(folder));
        if(!subDir.removeRecursively()) {
            QMessageBox::warning(this, tr("Generate"), tr("Unable to delete:\n%1")
                                     .arg(QDir::toNativeSeparators(subDir.absolutePath())));
            return false;
        }
    }
    return true;
}

// Creates foldersCount folders, in branches of foldersDepth nested folders.
// Returns all the folders that can contain files, sourceFolder included.
QStringList MainWindow::createTestFolders(const QDir& testFolder, int foldersCount, int foldersDepth)
{
    QStringList folders;
    QString parentFolder = testFolder.absolutePath();
    for(int ii = 0; ii < foldersCount; ++ii) {
        if(ii % foldersDepth == 0) {
            parentFolder = testFolder.absolutePath();    // Start a new branch
        }
        parentFolder += QString("/Folder_%1").arg(ii + 1, 4, 10, QChar('0'));
        folders << parentFolder;
    }

    for(const QString& folder : std::as_const(folders)) {
        QDir().mkpath(folder);
    }

    qDebug() << __func__ << "Created folders:" <<folders.count();

    return folders;
}

void MainWindow::onActionHelpTriggered()
{
    // User Guide embedded in the resources (resources/Help, prefix /Help)
    const QString userGuide = QStringLiteral(":/Help/UiCommonFileCopyProgressDlgBasicUsageUserGuide.md");

    QtNoid::UiCommon::EmbeddedMdHelpDlg dialog(tr("%1: User Guide").arg(windowTitle()), this);
    if(!dialog.setMdFile(userGuide)) {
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
                             "<p>Example application of the <b>QtNoid</b> libraries: it shows the basic usage of "
                             "<code>QtNoid::UiCommon::FileCopyProgressDlg</code>.</p>"
                             "<p>Built with Qt %2, running on Qt %3.</p>"
                             "<p><a href=\"https://github.com/g-gualeni/QtNoid2\">github.com/g-gualeni/QtNoid2</a></p>")
                             .arg(windowTitle(), QStringLiteral(QT_VERSION_STR), QString::fromLatin1(qVersion()));

    QMessageBox::about(this, tr("About %1").arg(windowTitle()), text);
}


void MainWindow::onCmdSelectFolderClicked()
{
    const QString folder = QFileDialog::getExistingDirectory(this, tr("Select Test Folder"),
                                                             ui->txtTestFolder->currentText());
    if(folder.isEmpty()) {
        return;
    }
    updateUI_TestFolder(folder);
    m_recentFiles.addFile(folder);
}


// Deletes all the folders inside testDir, with their content.
// The files directly inside testDir are not touched.
void MainWindow::onCmdGenerateTestFolderClicked()
{

    const QDir appDir = QtNoid::App::Core::appExeOrAppBundlePathAsDir();
    const QString testFolderText = ui->txtTestFolder->currentText().trimmed();
    const QDir testDir(QDir::cleanPath(appDir.absoluteFilePath(testFolderText)));

    if(testFolderText.isEmpty() || !testDir.exists()) {
        QMessageBox::warning(this, tr("Generate"), tr("Select an existing Test Folder."));
        return;
    }

    // Never delete the folders of a whole disk, or those that contain this application
    const QString appPath = appDir.canonicalPath() + "/";
    if(testDir.isRoot() || appPath.startsWith(testDir.canonicalPath() + "/", Qt::CaseInsensitive)) {
        QMessageBox::warning(this, tr("Generate"), tr("This folder cannot be used as Test Folder:\n%1")
                                 .arg(QDir::toNativeSeparators(testDir.absolutePath())));
        return;
    }

    if(!removeSubFolders(testDir)) {
        return;
    }

    ui->lblGenerateTestFolders->setVisible(true);
    ui->lblGenerateTestFolders->setText(tr("Test Folder Generation in Progress..."));
    QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);

    const qint64 fileSize = qint64(ui->txtFileSize->value()) * 1024;
    const int fileCount = ui->txtFileCount->value();

    // Sanity check on the available space
    const qint64 totalSizeRequired = 2*(fileSize * fileCount) + 2U*1024*1024*1024;

    if(totalSizeRequired > QStorageInfo(testDir).bytesAvailable()) {
        QMessageBox::warning(this, tr("Generate"), tr("Not enough disk space: %1 needed.")
                                 .arg(QtNoid::Common::Scale::autoUpToExaByte(totalSizeRequired)));
        return;
    }

    const QStringList folders = createTestFolders(testDir,
                                                  ui->txtFoldersCount->value(),
                                                  ui->txtFoldersDepth->value());

    generateTestFiles(folders, fileCount, fileSize);

    ui->cmdGenerateTestFolder->setEnabled(false);
}

void MainWindow::generateTestFiles(const QStringList& folders, int fileCount, qint64 fileSize)
{
    constexpr qint64 BlockSize = 64 * 1024;

    QProgressDialog progress(tr("Generating test files..."), tr("Cancel"), 0, fileCount, this);
    progress.setWindowModality(Qt::WindowModal);

    QElapsedTimer timer;
    timer.start();
    for(int ii = 0; ii < fileCount; ++ii) {
        progress.setValue(ii);
        if(progress.wasCanceled()) {
            statusBar()->showMessage(tr("Generate canceled after %1 of %2 files").arg(ii).arg(fileCount));
            return;
        }

        // The seed is the file number: each file is different, but always the same at every Generate
        QRandomGenerator random(quint32(ii + 1));
        QList<quint32> block((qMin(fileSize, BlockSize) + 3) / 4);
        random.fillRange(block.data(), block.size());

        QFile file(QString("%1/File_%2.bin").arg(folders.at(ii % folders.size())).arg(ii + 1, 6, 10, QChar('0')));
        bool ok = file.open(QIODevice::WriteOnly);
        for(qint64 written = 0; ok && written < fileSize; written += BlockSize) {
            const qint64 size = qMin(BlockSize, fileSize - written);
            ok = file.write(reinterpret_cast<const char*>(block.constData()), size) == size;
        }
        if(ok) {
            ok = file.flush();
        }
        if(!ok) {
            progress.reset();
            QMessageBox::warning(this, tr("Generate"), tr("Error writing:\n%1\n%2")
                                                           .arg(QDir::toNativeSeparators(file.fileName()), file.errorString()));
            return;
        }
    }
    progress.setValue(fileCount);

    ui->lblGenerateTestFolders->setText(tr("Generated %1 files (%2) in %3 folders in %4")
                                 .arg(fileCount)
                                 .arg(QtNoid::Common::Scale::autoUpToExaByte(fileSize * fileCount))
                                 .arg(folders.size())
                                 .arg(QtNoid::Common::Scale::nanoSecsUpToDays(timer.nsecsElapsed())));
}



void MainWindow::onCmdStartWidgetToggled(bool checked)
{
    qDebug() <<__func__ << "checked" << checked;
    if(!checked) {
        ui->ctrCopyProgress->setVisible(false);
        if(ui->ctrCopyProgress->isVisible()) {
            // Answered No: the copy goes on
            const QSignalBlocker blocker(ui->cmdStartWidget);
            ui->cmdStartWidget->setChecked(true);
        }
        return;
    }
}


void MainWindow::onActionOpen_Test_FolderTriggered()
{
    // The Test Folder can be relative to the application folder
    const QDir appDir = QtNoid::App::Core::appExeOrAppBundlePathAsDir();
    const QString testPath = QDir::cleanPath(appDir.absoluteFilePath(ui->txtTestFolder->currentText().trimmed()));

    if(QDir(testPath).exists()) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(testPath));
        return;
    }
    // If fails, let's open the application folder
    QDesktopServices::openUrl(QUrl::fromLocalFile(appDir.absolutePath()));
}


void MainWindow::onTxtFileSizeValueChanged(int arg1)
{
    ui->cmdGenerateTestFolder->setEnabled(true);
}


void MainWindow::onTxtFileCountValueChanged(int arg1)
{
    ui->cmdGenerateTestFolder->setEnabled(true);
}


void MainWindow::onTxtFoldersDepthValueChanged(int arg1)
{
    ui->cmdGenerateTestFolder->setEnabled(true);
}


void MainWindow::onTxtFoldersCountValueChanged(int arg1)
{
    ui->cmdGenerateTestFolder->setEnabled(true);
}


void MainWindow::onActionStart_Copy_as_ModalTriggered()
{
}


void MainWindow::onActionStart_Copy_as_WidgetTriggered()
{
    const QString testPath = ui->txtTestFolder->currentText();
    if(testPath.isEmpty()){
        QMessageBox::warning(this, tr("Start Copy as Widget"),
                             tr("Please select a test folder!"));
        return;
    }

    ui->ctrCopyProgress->setVisible(true);
    const QString destPath = testPath + "_copy";
    if(!QDir(destPath).removeRecursively()){
        QMessageBox::warning(this, tr("Start Copy as Widget"),
                             tr("Error removing destination folder \n%1!")
                                 .arg(destPath));
        return;
    }

    const QStringList& files = QtNoid::Common::File::listSubPathRecursively(testPath);
    qDebug() << __func__ << "Files Count:" << files.count();


    ui->ctrCopyProgress->startCopy(testPath, files, testPath+"_copy");
}


void MainWindow::onActionStart_Copy_As_DialogTriggered()
{

}


void MainWindow::onCmdStartDialogToggled(bool checked)
{

}


void MainWindow::onCmdStartModalToggled(bool checked)
{

}


void MainWindow::onCmdStartWidgetClicked()
{
    onActionStart_Copy_as_WidgetTriggered();
}

