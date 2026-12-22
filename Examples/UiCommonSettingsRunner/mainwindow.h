#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>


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
    void onCmdShowSettingsClicked();

    void onActionSave_YAML_File_AsTriggered();

    void onActionLoad_YAML_FileTriggered();

    void onActionSave_YAML_FileTriggered();

protected:
    void saveFile(const QString &fileName);
    void loadFile(const QString &fileName);

private:
    Ui::MainWindow* ui;
    QString m_currentFilePath;
};
#endif // MAINWINDOW_H
