#ifndef COPYPROGRESSDIALOG_H
#define COPYPROGRESSDIALOG_H

#include <QDialog>
#include <QStringList>

class QProgressBar;
class QPushButton;
class QLabel;
class QTimer;

// Copies a list of files (given as absolute source paths under baseFolder,
// which may be a Qt resource prefix such as ":/TestData/...") into
// destinationFolder, recreating the same relative folder structure.
// Shows progress, and lets the user pause/resume or cancel the copy.
class CopyProgressDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CopyProgressDialog(QWidget* parent = nullptr);

    // baseFolder: the common root the relPathFiles are relative to (e.g. ":/TestData/Txt2Json-test-suite/QtNoid-2.2.0/").
    // relPathFiles: absolute source paths (each starting with baseFolder) to copy.
    // destinationFolder: where the relative structure is recreated on disk.
    // Does not start copying by itself: call exec() (or show()) afterwards.
    void startCopy(const QString& baseFolder, const QStringList& relPathFiles, const QString& destinationFolder);

    int errorCount() const;
    int copiedCount() const;

private slots:
    void onTimerTick();
    void onCmdPauseClicked();
    void onCmdCancelCloseClicked();

private:
    void copyNextFile();
    void finishCopy();
    void updateStatusLabel();

    QString m_baseFolder;
    QStringList m_files;
    QString m_destinationFolder;
    int m_currentIndex = 0;
    int m_errorCount = 0;
    bool m_paused = false;
    bool m_finished = false;

    QProgressBar* m_progressBar = nullptr;
    QLabel* m_statusLabel = nullptr;
    QPushButton* m_cmdPause = nullptr;
    QPushButton* m_cmdCancelClose = nullptr;
    QTimer* m_timer = nullptr;
};

#endif // COPYPROGRESSDIALOG_H
