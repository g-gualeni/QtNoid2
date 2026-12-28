#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDir>
#include <QMainWindow>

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

private slots:
    void onActionAboutTriggered();

    void onActionHelpTriggered();

    void onCmdStartWidgetClicked();

    void onCmdSelectFolderClicked();

    void onCmdGenerateTestFolderClicked();

private:
    void customizeUI();
    void customizeUI_initDevelopment();
    void initAppConfigFile();
    void restoreFromAppConfig();
    void saveToAppConfig();
    bool removeSubFolders(const QDir &testDir);
    QStringList createTestFolders(const QString &sourceFolder, int foldersCount, int foldersDepth);
    void generateTestFiles(const QStringList &folders, int fileCount, qint64 fileSize);


private:
    Ui::MainWindow* ui;
    QShortcut* m_screenshotShortcut;
};
#endif // MAINWINDOW_H
