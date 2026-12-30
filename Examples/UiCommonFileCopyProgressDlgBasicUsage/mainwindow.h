#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDir>
#include <QMainWindow>
#include <QtNoidUiCommon/QtNoidUiCommon>

class QShortcut;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void updateUI_TestFolder(const QString& absolutePath);

private slots:
    void onActionAboutTriggered();
    void onActionHelpTriggered();

    void onCmdSelectFolderClicked();
    void onCmdGenerateTestFolderClicked();
    void onCmdStartWidgetToggled(bool checked);

    void onActionOpen_Test_FolderTriggered();

    void onTxtFileSizeValueChanged(int arg1);

    void onTxtFileCountValueChanged(int arg1);

    void onTxtFoldersDepthValueChanged(int arg1);

    void onTxtFoldersCountValueChanged(int arg1);

    void onActionStart_Copy_as_ModalTriggered();

    void onActionStart_Copy_as_WidgetTriggered();

    void onActionStart_Copy_As_DialogTriggered();

    void onCmdStartDialogToggled(bool checked);

    void onCmdStartModalToggled(bool checked);

    void onCmdStartWidgetClicked();

private:
    void customizeUI();
    void customizeUI_initDevelopment();
    void initAppConfigFile();
    void restoreFromAppConfig();
    void saveToAppConfig();
    bool removeSubFolders(const QDir &testDir);
    QStringList createTestFolders(const QDir &testFolder, int foldersCount, int foldersDepth);
    void generateTestFiles(const QStringList &folders, int fileCount, qint64 fileSize);


private:
    Ui::MainWindow* ui;
    QShortcut* m_screenshotShortcut;
    QtNoid::UiCommon::RecentFiles m_recentFiles;
};
#endif // MAINWINDOW_H
