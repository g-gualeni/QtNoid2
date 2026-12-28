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



MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->cmdGenerateTestFolder, &QPushButton::clicked, this, &MainWindow::onCmdGenerateTestFolderClicked);
    m_screenshotShortcut = QtNoid::App::Development::initFullDialogGrabShortcut(this);
    setWindowTitle("QtNoid::UiCommon::FileCopyProgressDlg Basic Usage");

    customizeUI();
    customizeUI_initDevelopment();

    initAppConfigFile();
    restoreFromAppConfig();
}

MainWindow::~MainWindow()
{
    saveToAppConfig();
    delete ui;
}


void MainWindow::customizeUI()
{
    ui->ctrCopyProgress->setVisible(false);


    ui->txtFileSize->setRange(0, 1024 * 1024);      // File Size
    ui->txtFileSize->setSuffix(" KB");
    ui->txtFileCount->setRange(1, 100*1000);         // File Count (total)
    ui->txtFoldersCount->setRange(0, 9999);           // Folders Count (total)
    ui->txtFoldersDepth->setRange(1, 10);             // Folders Depth

    // Cmd
    connect(ui->cmdSelectFolder, &QPushButton::clicked, this, &MainWindow::onCmdSelectFolderClicked);
    connect(ui->cmdStartWidget, &QPushButton::clicked, this, &MainWindow::onCmdStartWidgetClicked);

    // Actions
    connect(ui->actionHelp, &QAction::triggered, this, &MainWindow::onActionHelpTriggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onActionAboutTriggered);
    connect(ui->actionAbout_Qt, &QAction::triggered, qApp, &QApplication::aboutQt);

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
    ui->txtTestFolder->setCurrentText(appConfig->restoreAsString("txtTestFolder", "", pageName));
    ui->txtFileSize->setValue(appConfig->restoreAsInt("txtFileSize", 0, pageName));
    ui->txtFileCount->setValue(appConfig->restoreAsInt("txtFileCount", 0, pageName));
    ui->txtFoldersDepth->setValue(appConfig->restoreAsInt("txtFoldersDepth", 0, pageName));
    ui->txtFoldersCount->setValue(appConfig->restoreAsInt("txtFoldersCount", 0, pageName));
}



void MainWindow::saveToAppConfig()
{
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    appConfig->saveValue("geometry", saveGeometry(), pageName);
    appConfig->saveValue("txtTestFolder", ui->txtTestFolder->currentText(), pageName);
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
QStringList MainWindow::createTestFolders(const QString& sourceFolder, int foldersCount, int foldersDepth)
{
    QStringList folders{sourceFolder};
    QString parentFolder;
    for(int ii = 0; ii < foldersCount; ++ii) {
        if(ii % foldersDepth == 0) {
            parentFolder = sourceFolder;    // Start a new branch
        }
        parentFolder += QString("/Folder_%1").arg(ii + 1, 4, 10, QChar('0'));
        folders << parentFolder;
    }

    for(const QString& folder : std::as_const(folders)) {
        QDir().mkpath(folder);
    }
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




void MainWindow::onCmdStartWidgetClicked()
{
    ui->ctrCopyProgress->setVisible(true);
}


void MainWindow::onCmdSelectFolderClicked()
{
    const QString folder = QFileDialog::getExistingDirectory(this, tr("Select Test Folder"),
                                                             ui->txtTestFolder->currentText());
    if(folder.isEmpty()) {
        return;
    }

    QString relPathFolder = QtNoid::Common::File::tryToGetSubFolderOfAppFolder(folder);

    if(ui->txtTestFolder->findText(relPathFolder) == -1) {
        ui->txtTestFolder->addItem(relPathFolder);
    }
    ui->txtTestFolder->setCurrentIndex(ui->txtTestFolder->findText(relPathFolder));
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

    const qint64 fileSize = qint64(ui->txtFileSize->value()) * 1024;
    const int fileCount = ui->txtFileCount->value();
    const int foldersCount = ui->txtFoldersCount->value();
    const int foldersDepth = ui->txtFoldersDepth->value();

    // Sanity check on the available space
    const qint64 totalSizeRequired = fileSize * fileCount + 2U*1024*1024*1024;

    if(totalSizeRequired > QStorageInfo(testDir).bytesAvailable()) {
        QMessageBox::warning(this, tr("Generate"), tr("Not enough disk space: %1 needed.")
                                 .arg(QtNoid::Common::Scale::autoUpToExaByte(totalSizeRequired)));
        return;
    }

    const QStringList folders = createTestFolders(testDir.absoluteFilePath("Source"),
                                                  ui->txtFoldersCount->value(),
                                                  ui->txtFoldersDepth->value());

    generateTestFiles(folders, fileCount, fileSize);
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

    statusBar()->showMessage(tr("Generated %1 files (%2) in %3 folders in %4")
                                 .arg(fileCount)
                                 .arg(QtNoid::Common::Scale::autoUpToExaByte(fileSize * fileCount))
                                 .arg(folders.size() - 1)
                                 .arg(QtNoid::Common::Scale::nanoSecsUpToDays(timer.nsecsElapsed())));
}


