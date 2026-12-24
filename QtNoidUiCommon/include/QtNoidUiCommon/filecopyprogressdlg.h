#ifndef QTNOID_UICOMMON_FILECOPYPROGRESSDLG_H
#define QTNOID_UICOMMON_FILECOPYPROGRESSDLG_H

#include "global.h"
#include <QDialog>
#include <QElapsedTimer>
#include <QString>
#include <QStringList>

class QLabel;
class QProgressBar;
class QPushButton;
class QTimer;

namespace QtNoid {
namespace UiCommon {

/**
 * @brief Dialog that copies a list of files, with progress bar, pause and cancel.
 *
 * The files are given as paths relative to a base folder, which may be a Qt
 * resource prefix such as ":/TestData", and the same relative structure is
 * created in the destination folder. A line below the progress bar shows the
 * elapsed time, without the pauses, and the average files and bytes per second.
 * Call startCopy() first, then exec() or show(). The files are copied one at a
 * time from the event loop of the calling thread: no other thread is used.
 */
class QTNOID_UICOMMON_EXPORT FileCopyProgressDlg : public QDialog
{
    Q_OBJECT

public:
    explicit FileCopyProgressDlg(const QString &windowTitle = tr("Copying Files"), QWidget *parent = nullptr);
    ~FileCopyProgressDlg() override;

    void startCopy(const QString &baseFolder, const QStringList &relPathFiles, const QString &destinationFolder);

    int copiedCount() const;
    int errorCount() const;

public slots:
    void reject() override;

private slots:
    void copyNextFile();
    void onCmdPauseClicked();

private:
    QString m_baseFolder;
    QStringList m_relFilesList;
    QStringList m_srcFilesList;
    QStringList::const_iterator m_srcFilesList_it;
    QStringList m_dstFilesList;
    QStringList::const_iterator m_dstFilesList_it;

    QSet<QString> m_relDstFolders;


    QString m_destinationFolder;
    int m_currentIndex = 0;
    int m_errorCount = 0;
    qint64 m_copiedBytes = 0;
    qint64 m_elapsed_ns = 0;         // time before the last pause
    QElapsedTimer m_stopWatchTimer;          // valid only while the copy is running
    QElapsedTimer m_uiRefreshTimer;     // time since the last refresh of the statistics
    bool m_paused = false;
    bool m_finished = false;

    QLabel *m_statusLabel = nullptr;
    QProgressBar *m_progressBar = nullptr;
    QLabel *m_statsLabel = nullptr;
    QPushButton *m_cmdPause = nullptr;
    QPushButton *m_cmdCancelClose = nullptr;
    QTimer *m_timer = nullptr;

    void createAllDestinationFolders();
    void initSrcDstFilesFullPath();
    void finishCopy();
    void stopWatchClockStop();
    void stopWatchClockStart();
    void updateUi_statusLabel();
    void updateUi_statsLabel();
};

} // namespace UiCommon
} // namespace QtNoid

#endif // QTNOID_UICOMMON_FILECOPYPROGRESSDLG_H
