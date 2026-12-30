#ifndef QTNOID_UICOMMON_FILECOPYPROGRESSWIDGET_H
#define QTNOID_UICOMMON_FILECOPYPROGRESSWIDGET_H

#include "global.h"
#include <QElapsedTimer>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QWidget>

class QCloseEvent;
class QLabel;
class QProgressBar;
class QPushButton;
class QTimer;

namespace QtNoid {
namespace UiCommon {

/**
 * @brief Widget that copies a list of files, with progress bar, pause and cancel.
 *
 * The files are given as paths relative to a base folder, which may be a Qt
 * resource prefix such as ":/TestData", and the same relative structure is
 * created in the destination folder. A line below the progress bar shows the
 * elapsed time, without the pauses, and the average files and bytes per second.
 * The files are copied from the event loop of the calling thread: no other
 * thread is used. The same widget can be used for more than one copy.
 */
class QTNOID_UICOMMON_EXPORT FileCopyProgressWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FileCopyProgressWidget(QWidget *parent = nullptr);
    ~FileCopyProgressWidget() override;

    // If a copy is still running it is canceled first
    void startCopy(const QString &baseFolder, const QStringList &relPathFiles, const QString &destinationFolder);

    int copiedCount() const;
    int errorCount() const;

    bool confirmCancel();   // false means the copy must go on

public slots:
    void setVisible(bool visible) override;
    void cancel();      // does nothing if no copy is running

signals:
    void finished();    // all the files have been processed, see errorCount()
    void canceled();    // stopped before the end, the files already copied are kept

protected:
    void closeEvent(QCloseEvent *event) override;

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
    qint64 m_elapsed_ns = 0;            // time before the last pause
    QElapsedTimer m_stopWatchTimer;     // valid only while the copy is running
    QElapsedTimer m_uiRefreshTimer;     // time since the last refresh of the UI
    bool m_paused = false;
    bool m_running = false;             // true also while in pause

    QLabel *m_progressLabel = nullptr;
    QProgressBar *m_progressBar = nullptr;
    QLabel *m_statsLabel = nullptr;
    QPushButton *m_cmdPause = nullptr;
    QPushButton *m_cmdCancel = nullptr;
    QTimer *m_timer = nullptr;

    void createAllDestinationFolders();
    void initSrcDstFileListWithFullPath();
    void finishCopy();
    void stopCopy();
    void stopWatchClockStop();
    void stopWatchClockStart();
    void updateUi();
    void updateUi_statusLabel();
    void updateUi_statsLabel();
};

} // namespace UiCommon
} // namespace QtNoid

#endif // QTNOID_UICOMMON_FILECOPYPROGRESSWIDGET_H
