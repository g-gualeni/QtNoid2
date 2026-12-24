#include "QtNoidUiCommon/filecopyprogressdlg.h"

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
constexpr int StatsRefreshMs = 200;     // faster than this the numbers cannot be read
}


FileCopyProgressDlg::FileCopyProgressDlg(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Copying Files"));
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

    updateStatsLabel();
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
    m_files = relPathFiles;
    m_destinationFolder = destinationFolder;
    m_currentIndex = 0;
    m_errorCount = 0;
    m_copiedBytes = 0;
    m_elapsedNs = 0;
    m_clock.invalidate();
    m_statsClock.start();
    m_paused = false;
    m_finished = false;

    m_cmdPause->setText(tr("Pause"));
    m_cmdPause->setEnabled(true);
    m_cmdCancelClose->setText(tr("Cancel"));

    // With an empty list the range would be 0-0, which Qt shows as "busy"
    m_progressBar->setRange(0, qMax(1, int(m_files.size())));
    m_progressBar->setValue(0);
    updateStatsLabel();

    QDir().mkpath(m_destinationFolder);

    if (m_files.isEmpty()) {
        finishCopy();
        return;
    }
    updateStatusLabel();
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
    stopClock();
    if (m_finished)
        accept();
    else
        QDialog::reject();
}


void FileCopyProgressDlg::copyNextFile()
{
    // Started here, and not in startCopy(), so that the time before exec() or
    // show() is not counted. After a pause it starts again from here.
    if (!m_clock.isValid())
        m_clock.start();

    const QString &relFile = m_files.at(m_currentIndex);
    const QString srcPath = QDir(m_baseFolder).absoluteFilePath(relFile);
    const QString dstPath = QDir(m_destinationFolder).absoluteFilePath(relFile);

    QDir().mkpath(QFileInfo(dstPath).absolutePath());

    if (QFile::copy(srcPath, dstPath)) {
        m_copiedBytes += QFileInfo(dstPath).size();
        // Files copied from the resources are read only: make them writable
        QFile::setPermissions(dstPath, QFile::permissions(dstPath) | QFile::ReadOwner | QFile::WriteOwner);
    } else {
        m_errorCount++;
    }

    m_currentIndex++;
    m_progressBar->setValue(m_currentIndex);

    if (m_currentIndex >= m_files.size())
        finishCopy();
    else {
        updateStatusLabel();
        if (m_statsClock.hasExpired(StatsRefreshMs))
            updateStatsLabel();
    }
}


void FileCopyProgressDlg::onCmdPauseClicked()
{
    m_paused = !m_paused;
    if (m_paused) {
        m_timer->stop();
        stopClock();
        updateStatsLabel();
    } else {
        m_timer->start();
    }

    m_cmdPause->setText(m_paused ? tr("Resume") : tr("Pause"));
    updateStatusLabel();
}


void FileCopyProgressDlg::finishCopy()
{
    m_timer->stop();
    stopClock();
    m_finished = true;
    updateStatsLabel();
    m_progressBar->setValue(m_progressBar->maximum());
    m_cmdPause->setEnabled(false);
    m_cmdCancelClose->setText(tr("Close"));

    if (m_files.isEmpty())
        m_statusLabel->setText(tr("No files to copy."));
    else if (m_errorCount > 0)
        m_statusLabel->setText(tr("Done, with %1 error(s) out of %2 file(s).").arg(m_errorCount).arg(m_files.size()));
    else
        m_statusLabel->setText(tr("Done: %1 file(s) copied.").arg(m_files.size()));
}


void FileCopyProgressDlg::stopClock()
{
    if (m_clock.isValid())
        m_elapsedNs += m_clock.nsecsElapsed();
    m_clock.invalidate();
}


void FileCopyProgressDlg::updateStatusLabel()
{
    if (m_paused)
        m_statusLabel->setText(tr("Paused at file %1 of %2.").arg(m_currentIndex).arg(m_files.size()));
    else
        m_statusLabel->setText(tr("Copying file %1 of %2...").arg(m_currentIndex).arg(m_files.size()));
}


void FileCopyProgressDlg::updateStatsLabel()
{
    const qint64 ns = m_elapsedNs + (m_clock.isValid() ? m_clock.nsecsElapsed() : 0);
    const double seconds = double(ns) / 1e9;
    const double filesPerSecond = (ns > 0) ? copiedCount() / seconds : 0.0;
    const double bytesPerSecond = (ns > 0) ? double(m_copiedBytes) / seconds : 0.0;

    const QLocale locale;
    m_statsLabel->setText(tr("Time: %1 - %2 files/s - %3/s")
                              .arg(formatTime(ns),
                                   locale.toString(filesPerSecond, 'f', 1),
                                   locale.formattedDataSize(qint64(bytesPerSecond), 1, QLocale::DataSizeSIFormat)));
    m_statsClock.start();
}


QString FileCopyProgressDlg::formatTime(qint64 ns)
{
    const qint64 totalSeconds = ns / 1000000000;
    if (totalSeconds < 60)
        return tr("%1 s").arg(QLocale().toString(double(ns / 100000000) / 10.0, 'f', 1));

    // h:mm:ss
    return QString("%1:%2:%3")
        .arg(totalSeconds / 3600)
        .arg((totalSeconds / 60) % 60, 2, 10, QChar('0'))
        .arg(totalSeconds % 60, 2, 10, QChar('0'));
}

} // namespace UiCommon
} // namespace QtNoid
