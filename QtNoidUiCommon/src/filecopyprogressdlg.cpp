#include "QtNoidUiCommon/filecopyprogressdlg.h"
#include <QtNoidCommon/QtNoidCommon>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QProgressBar>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

namespace QtNoid {
namespace UiCommon {

namespace {
constexpr int StatsRefreshMs = 500;     // faster than this the numbers cannot be read
}


FileCopyProgressDlg::FileCopyProgressDlg(const QString &windowTitle, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(windowTitle);
    setModal(true);

    m_statusLabel = new QLabel(this);
    m_progressBar = new QProgressBar(this);
    m_statsLabel = new QLabel(this);
    m_cmdPause = new QPushButton(tr("Pause"), this);
    m_cmdPause->setEnabled(false);      // enabled by startCopy()
    m_cmdCancelClose = new QPushButton(tr("Cancel"), this);

    m_statusLabel->setObjectName("lblStatus");
    m_progressBar->setObjectName("progressBar");
    m_statsLabel->setObjectName("lblStats");
    m_cmdPause->setObjectName("cmdPause");
    m_cmdCancelClose->setObjectName("cmdCancelClose");

    auto *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(m_cmdPause);
    buttonsLayout->addWidget(m_cmdCancelClose);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_statusLabel);
    mainLayout->addWidget(m_progressBar);
    mainLayout->addWidget(m_statsLabel);
    mainLayout->addLayout(buttonsLayout);

    updateUi_statsLabel();
    resize(420, 140);

    // Interval 0: one file for each iteration of the event loop, so the dialog
    // stays responsive between one file and the next.
    m_timer = new QTimer(this);
    m_timer->setInterval(0);
    connect(m_timer, &QTimer::timeout, this, &FileCopyProgressDlg::copyNextFile);
    connect(m_cmdPause, &QPushButton::clicked, this, &FileCopyProgressDlg::onCmdPauseClicked);
    connect(m_cmdCancelClose, &QPushButton::clicked, this, &FileCopyProgressDlg::reject);
}


FileCopyProgressDlg::~FileCopyProgressDlg()
{
}


void FileCopyProgressDlg::startCopy(const QString &baseFolder, const QStringList &relPathFiles, const QString &destinationFolder)
{
    m_baseFolder = baseFolder;
    m_relFilesList = relPathFiles;
    m_destinationFolder = destinationFolder;
    m_currentIndex = 0;
    m_errorCount = 0;
    m_copiedBytes = 0;
    m_elapsed_ns = 0;
    m_stopWatchTimer.invalidate();
    m_uiRefreshTimer.start();
    m_paused = false;
    m_finished = false;

    m_cmdPause->setText(tr("Pause"));
    m_cmdPause->setEnabled(true);
    m_cmdCancelClose->setText(tr("Cancel"));

    // With an empty list the range would be 0-0, which Qt shows as "busy"
    m_progressBar->setRange(0, qMax(1, int(m_relFilesList.size())));
    m_progressBar->setValue(0);


    if (m_relFilesList.isEmpty()) {
        finishCopy();
        return;
    }
    updateUi_statsLabel();
    updateUi_statusLabel();

    stopWatchClockStart();

    createAllDestinationFolders();
    initSrcDstFilesFullPath();
    m_srcFilesList_it = m_srcFilesList.constBegin();
    m_dstFilesList_it = m_dstFilesList.constBegin();
    m_timer->start();
}


int FileCopyProgressDlg::copiedCount() const
{
    return m_currentIndex - m_errorCount;
}


int FileCopyProgressDlg::errorCount() const
{
    return m_errorCount;
}


void FileCopyProgressDlg::reject()
{
    // Cancel/Close button, Esc and the close button of the window all end here
    m_timer->stop();
    stopWatchClockStop();
    if (m_finished)
        accept();
    else
        QDialog::reject();
}


void FileCopyProgressDlg::copyNextFile()
{
    // Group the copy for small files
    const qint64 slice_ms = m_stopWatchTimer.elapsed()+50;
    // const size_t filesCount = m_relFilesList.size();

    do {
        if (QFile::copy(*m_srcFilesList_it, *m_dstFilesList_it)) {
            m_copiedBytes += QFileInfo(*m_srcFilesList_it).size();
            // Files copied from the resources are read only: make them writable
            QFile::setPermissions(*m_dstFilesList_it, QFile::permissions(*m_dstFilesList_it) | QFile::ReadOwner | QFile::WriteOwner);
        } else {
            m_errorCount++;
        }
        m_currentIndex++;
        ++m_srcFilesList_it;
        ++m_dstFilesList_it;
    } while((m_stopWatchTimer.elapsed() < slice_ms) && (m_srcFilesList_it != m_srcFilesList.constEnd()));

    if (m_currentIndex >= m_relFilesList.size()) {
        finishCopy();
    }
    else {
        if (m_uiRefreshTimer.hasExpired(StatsRefreshMs)) {
            m_progressBar->setValue(m_currentIndex);
            updateUi_statusLabel();
            updateUi_statsLabel();
            m_uiRefreshTimer.start();
        }
    }
}


void FileCopyProgressDlg::onCmdPauseClicked()
{
    m_paused = !m_paused;
    if (m_paused) {
        m_timer->stop();
        stopWatchClockStop();
        updateUi_statsLabel();
    } else {
        m_timer->start();
    }

    m_cmdPause->setText(m_paused ? tr("Resume") : tr("Pause"));
    updateUi_statusLabel();
}

void FileCopyProgressDlg::createAllDestinationFolders()
{
    // QElapsedTimer ET;
    // ET.start();

    for (const QString &relFile :std::as_const(m_relFilesList)) {
        m_relDstFolders.insert(QFileInfo(relFile).path());
    }
    QDir dir(m_destinationFolder);
    for (const QString &relFolder : std::as_const(m_relDstFolders)) {
        dir.mkpath(relFolder);
    }
    // qDebug() << __func__ << QtNoid::Common::Scale::nanoSecsUpToDays(ET.nsecsElapsed())
    //          << "FoldersCount:" << m_relDstFolders.count();
}

void FileCopyProgressDlg::initSrcDstFilesFullPath()
{
    // QElapsedTimer ET;
    // ET.start();

    QDir baseDir(m_baseFolder);
    QDir destDir(m_destinationFolder);

    QStringList::const_iterator it;
    for(it = m_relFilesList.constBegin(); it != m_relFilesList.constEnd(); ++it) {
        m_srcFilesList.append(std::move(baseDir.absoluteFilePath(*it)));
        m_dstFilesList.append(std::move(destDir.absoluteFilePath(*it)));
    }

    // qDebug() << __func__ << QtNoid::Common::Scale::nanoSecsUpToDays(ET.nsecsElapsed())
    //          << "FileListCount:" << m_relFilesList.count();

}


void FileCopyProgressDlg::finishCopy()
{
    m_timer->stop();
    stopWatchClockStop();
    m_finished = true;
    updateUi_statsLabel();
    m_progressBar->setValue(m_progressBar->maximum());
    m_cmdPause->setEnabled(false);
    m_cmdCancelClose->setText(tr("Close"));

    if (m_relFilesList.isEmpty())
        m_statusLabel->setText(tr("No files to copy."));
    else if (m_errorCount > 0) {
        const QString errors = QString("<span style=\"color:red; font-weight:bold;\">%1</span>")
        .arg(tr("%1 error(s)").arg(m_errorCount));
        m_statusLabel->setText(tr("Done, with %1 out of %2 file(s).").arg(errors).arg(m_relFilesList.size()));
    }
    else {
        m_statusLabel->setText(tr("Done: %1 file(s) copied.").arg(m_relFilesList.size()));
    }
}


void FileCopyProgressDlg::stopWatchClockStop()
{
    if (m_stopWatchTimer.isValid())
        m_elapsed_ns += m_stopWatchTimer.nsecsElapsed();
    m_stopWatchTimer.invalidate();
}

void FileCopyProgressDlg::stopWatchClockStart()
{
    if (!m_stopWatchTimer.isValid())
        m_stopWatchTimer.start();
}


void FileCopyProgressDlg::updateUi_statusLabel()
{
    if (m_paused)
        m_statusLabel->setText(tr("Paused at file %1 of %2.").arg(m_currentIndex).arg(m_relFilesList.size()));
    else
        m_statusLabel->setText(tr("Copying file %1 of %2...").arg(m_currentIndex).arg(m_relFilesList.size()));
}


void FileCopyProgressDlg::updateUi_statsLabel()
{
    // ns skips ns spend while in pause.
    const qint64 ns = m_elapsed_ns + (m_stopWatchTimer.isValid() ? m_stopWatchTimer.nsecsElapsed() : 0);
    const double seconds = double(ns) / 1e9;
    const double filesPerSecond = (ns > 0) ? copiedCount() / seconds : 0.0;
    const double bytesPerSecond = (ns > 0) ? double(m_copiedBytes) / seconds : 0.0;

    const QLocale locale;
    m_statsLabel->setText(tr("Time: %1 - %2 files/s - %3/s")
                              .arg(QtNoid::Common::Scale::nanoSecsUpToDays(ns),
                                   locale.toString(filesPerSecond, 'f', 2),
                                   QtNoid::Common::Scale::autoUpToExaByte(bytesPerSecond)));
                                   // locale.formattedDataSize(qint64(bytesPerSecond), 1, QLocale::DataSizeSIFormat)));
}


} // namespace UiCommon
} // namespace QtNoid
