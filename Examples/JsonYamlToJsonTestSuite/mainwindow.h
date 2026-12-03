#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtNoidUiCommon/recentfiles.h>
#include "testdatacollections.h"

QT_BEGIN_NAMESPACE

class QShortcut;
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
    void onPreviousTest();
    void onNextTest();

    void on_cmdConvertToYAML_clicked();
    void on_actionLoadYAML_triggered();
    void on_actionTestSuite_2022_01_17_triggered();
    void on_actionTxt2JsonTestSuite_QtNoid_2_2_0_triggered();
    void on_actionTestDataFolder_triggered();
    void on_actionManageProjectResources_triggered();
    void on_actionOpen_JsonYamlToJsonTestSuite_md_triggered();

    void onActionTestFileListTriggered();

private:
    Ui::MainWindow* ui;
    QShortcut* m_screenshotShortcut;
    QtNoid::UiCommon::RecentFiles m_recentFiles;
    TestDataCollections m_testDataCollections;

    QStringList m_yamlTestCollectionList;
    qsizetype m_yamlTestCollectionListCurrent = 0;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void setCollectionFolderPath(const QString& path);
    QString collectionFolderPath() const;
    void setSingleFilePath(const QString& path);
    QString singleFilePath() const;
    QString currentTestAbsolutePath() const;
    QString yamlFullPathFromCollectionList() const;
    QString yamlStatusBarMsgFromCollectionList() const;
    void setCurrentSourceWidget(QWidget* widget);

private:
    bool isSourceChangeRequest(QObject *watched, QEvent *event) const;
    bool confirmDiscardTestDatasetChanges();
    void customizeUI();
    void customizeUI_initDevelopment();
    void tabWidgetSourceUiUpdate();
    void fileOpenSingleFile();
    void setYamlTestCollectionListCurrent(qsizetype newYamlTestCollectionListCurrent);
    QString collectionFolderRefine(const QString& path) const;
    void saveTestDataset();
    void saveTestDataset_updateCurrentSelectedFile(const QString& collectionFolder, const QString& datasetFolder);
    void saveSingleFile();
    void saveAsSingleFile();

    void updateUI_loadYamlFile(const QString& testPath);
    void updateUI_loadExpectedFiles(const QString& testPath);
    void updateUI_loadDescription(const QString& testPath);
    void updateUI_convertYamlToJson();
    void updateUI_recentFiles(QString fileName);
    void updateUI_scanTestCollectionFolder(const QString& folder);
    void updateUI_progressBar();
    void updateUI_cmdPrevNext();
    void updateUI_txtCurrentFile();
    void updateUI_statusBar(const QString& msg = {});
    void updateUI_tabInputYamlTitle();
    void updateUI_descriptionLabel();
    void updateUI_tabExpectedJsonTitle();
    void updateUI_tabExpectedErrorTitle();
    void updateUI_tabExpectedTokensTitle();

    bool generateTestDataFromResource(const QString& dataPrefix);

    void createNewTestDataset();
    void initAppConfigFile();
    void restoreFromAppConfig();
    void saveToAppConfig();
    void createNewFile();


};
#endif // MAINWINDOW_H
