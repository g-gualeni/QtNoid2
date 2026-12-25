#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtNoidUiCommon/QtNoidUiCommon>
#include <QtNoidJson/QtNoidJson>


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

    QString currentFilePath() const;
    void setCurrentFilePath(const QString &newCurrentFilePath);

private slots:
    void onCmdShowPrefDlgClicked();
    void onActionSave_YAML_File_AsTriggered();
    void onActionLoad_YAML_FileTriggered();
    void onActionSave_YAML_FileTriggered();
    void onActionNew_YAML_FileTriggered();

    void onActionApply_YAML_to_Pref_DialogTriggered();
    void onCmdApplyYAMLClicked();

    void onActionManage_Project_ResourcesTriggered();

    void onActionInsert_PageTriggered();

    void onActionInsert_ConfigTriggered();

    void onActionGenerate_SamplesTriggered();

    void onActionOpen_Samples_FolderTriggered();

    void onActionUser_GuideTriggered();

protected:
    void closeEvent(QCloseEvent *event) override;

protected:
    bool saveFile(const QString &fileName);
    void loadFile(const QString &fileName);
    void newFile();
    bool applyYaml();

private:
    void customizeUI();
    void customizeUI_initDevelopment();
    void initAppConfigFile();
    void restoreFromAppConfig();
    void saveToAppConfig();
    bool generateSamplesFromResource(const QString& dataPrefix);

    bool isYAMLModified();
    bool confirmDiscardChanges();

    void updateUI_statusBar(const QString& msg = {});
    void updateUI_tabYAMLTitle();
    void updateUI_windowTitle();

private:
    Ui::MainWindow* ui;
    QShortcut* m_screenshotShortcut;
    QString m_currentFilePath;
    QtNoid::Json::Yaml2Json* m_Yaml2JsonConverter;


    QtNoid::UiCommon::RecentFiles m_recentFiles;

};
#endif // MAINWINDOW_H
