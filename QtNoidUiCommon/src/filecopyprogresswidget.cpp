#include "QtNoidUiCommon/filecopyprogresswidget.h"
#include <QtNoidCommon/QtNoidCommon>
#include <QCloseEvent>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

namespace QtNoid {
namespace UiCommon {

namespace {
constexpr int StatsRefreshMs = 500;     // faster than this the numbers cannot be read
constexpr int CopySliceMs = 50;         // small files are copied in groups, up to this time
}


FileCopyProgressWidget::FileCopyProgressWidget(QWidget *parent)
    : QWidget(parent)
{
    m_progressLabel = new QLabel(this);
    m_progressLabel->setObjectName("lblProgress");
    m_progressBar = new QProgressBar(this);
    m_progressBar->setObjectName("progressBar");
    m_progressBar->setValue(0);
    m_statsLabel = new QLabel(this);
    m_statsLabel->setObjectName("lblStats");
    m_cmdPause = new QPushButton(tr("Pause"), this);
    m_cmdPause->setObjectName("cmdPause");
    m_cmdPause->setEnabled(false);      // enabled by startCopy()
    m_cmdCancel = new QPushButton(tr("Cancel"), this);
    m_cmdCancel->setObjectName("cmdCancel");
    m_cmdCancel->setEnabled(false);     // enabled by startCopy()


    auto *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(m_cmdPause);
    buttonsLayout->addWidget(m_cmdCancel);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_progressLabel);
    mainLayout->addWidget(m_progressBar);
    mainLayout->addWidget(m_statsLabel);
    mainLayout->addLayout(buttonsLayout);

    // In the layout of a window it takes only the height that it needs
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);

    updateUi_statsLabel();
    resize(420, 140);

    // Interval 0: one group of files for each iteration of the event loop, so
    // the window stays responsive between one group and the next.
    m_timer = new QTimer(this);
    m_timer->setInterval(0);
    connect(m_timer, &QTimer::timeout, this, &FileCopyProgressWidget::copyNextFile);
    connect(m_cmdPause, &QPushButton::clicked, this, &FileCopyProgressWidget::onCmdPauseClicked);
    connect(m_cmdCancel, &QPushButton::clicked, this, &FileCopyProgressWidget::confirmCancel);
}


FileCopyProgressWidget::~FileCopyProgressWidget()
{
}


void FileCopyProgressWidget::startCopy(const QString &baseFolder, const QStringList &relPathFiles, const QString &destinationFolder)
{
    cancel();

    m_baseFolder = baseFolder;
    m_relFilesList = relPathFiles;
    m_destinationFolder = destinationFolder;
    m_currentIndex = 0;
    m_errorCount = 0;
    m_copiedBytes = 0;
    m_elapsed_ns = 0;
    m_paused = false;
    m_running = true;

    m_cmdPause->setText(tr("Pause"));
    m_cmdPause->setEnabled(true);
    m_cmdCancel->setEnabled(true);

    // With an empty list the range would be 0-0, which Qt shows as "busy"
    m_progressBar->setRange(0, qMax(1, int(m_relFilesList.size())));
    updateUi();

    m_uiRefreshTimer.start();
    stopWatchClockStart();

    createAllDestinationFolders();
    initSrcDstFileListWithFullPath();

    // Also with an empty list, so that finished() is never emitted from here
    m_timer->start();
}


int FileCopyProgressWidget::copiedCount() const
{
    return m_currentIndex - m_errorCount;
}


int FileCopyProgressWidget::errorCount() const
{
    return m_errorCount;
}

bool FileCopyProgressWidget::confirmCancel()
{
    if (!m_running) {
        return true;
    }

    // The copy waits for the answer, otherwise it could finish in the meantime
    m_timer->stop();
    stopWatchClockStop();

    const auto answer = QMessageBox::question(this, tr("Copy in progress"),
                                              tr("The copy is still in progress.\nDo you want to interrupt it?"),
                                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (answer == QMessageBox::Yes)
        cancel();
    else if (m_running && !m_paused) {
        stopWatchClockStart();
        m_timer->start();
    }
    return !m_running;

}

void FileCopyProgressWidget::setVisible(bool visible)
{
    if (!visible && isVisible() && !confirmCancel()) {
        return;
    }
    QWidget::setVisible(visible);
}


void FileCopyProgressWidget::cancel()
{
    if (!m_running)
        return;

    stopCopy();
    updateUi();
    m_progressLabel->setText(tr("Canceled at file %1 of %2.").arg(m_currentIndex).arg(m_relFilesList.size()));

    emit canceled();
}


void FileCopyProgressWidget::closeEvent(QCloseEvent *event)
{
    // Used as a window: do not go on copying after the window has been closed
    if (!confirmCancel()) {
        event->ignore();
        return;
    }
    QWidget::closeEvent(event);
}


void FileCopyProgressWidget::copyNextFile()
{
    // Group the copy for small files
    const qint64 slice_ms = m_stopWatchTimer.elapsed() + CopySliceMs;

    while (m_srcFilesList_it != m_srcFilesList.constEnd()) {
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

        if (m_stopWatchTimer.elapsed() >= slice_ms)
            break;
    }

    if (m_srcFilesList_it == m_srcFilesList.constEnd()) {
        finishCopy();
    }
    else if (m_uiRefreshTimer.hasExpired(StatsRefreshMs)) {
        updateUi();
        m_uiRefreshTimer.start();
    }
}


void FileCopyProgressWidget::onCmdPauseClicked()
{
    m_paused = !m_paused;
    if (m_paused) {
        m_timer->stop();
        stopWatchClockStop();
    } else {
        stopWatchClockStart();
        m_timer->start();
    }

    m_cmdPause->setText(m_paused ? tr("Resume") : tr("Pause"));
    updateUi();
}


void FileCopyProgressWidget::createAllDestinationFolders()
{
    m_relDstFolders.clear();
    for (const QString &relFile : std::as_const(m_relFilesList)) {
        m_relDstFolders.insert(QFileInfo(relFile).path());
    }

    QDir dir(m_destinationFolder);
    for (const QString &relFolder : std::as_const(m_relDstFolders)) {
        dir.mkpath(relFolder);
    }
}


void FileCopyProgressWidget::initSrcDstFileListWithFullPath()
{
    const QDir baseDir(m_baseFolder);
    const QDir destDir(m_destinationFolder);

    // The lists may still hold the files of a previous copy
    m_srcFilesList.clear();
    m_dstFilesList.clear();
    for (const QString &relFile : std::as_const(m_relFilesList)) {
        m_srcFilesList.append(baseDir.absoluteFilePath(relFile));
        m_dstFilesList.append(destDir.absoluteFilePath(relFile));
    }
    // Point to the first file
    m_srcFilesList_it = m_srcFilesList.constBegin();
    m_dstFilesList_it = m_dstFilesList.constBegin();

}


void FileCopyProgressWidget::finishCopy()
{
    stopCopy();
    updateUi_statsLabel();
    m_progressBar->setValue(m_progressBar->maximum());

    if (m_relFilesList.isEmpty())
        m_progressLabel->setText(tr("No files to copy."));
    else if (m_errorCount > 0) {
        const QString errors = QString("<span style=\"color:red; font-weight:bold;\">%1</span>")
        .arg(tr("%1 error(s)").arg(m_errorCount));
        m_progressLabel->setText(tr("Done, with %1 out of %2 file(s).").arg(errors).arg(m_relFilesList.size()));
    }
    else {
        m_progressLabel->setText(tr("Done: %1 file(s) copied.").arg(m_relFilesList.size()));
    }

    emit finished();
}


void FileCopyProgressWidget::stopCopy()
{
    m_timer->stop();
    stopWatchClockStop();
    m_running = false;
    m_paused = false;
    m_cmdPause->setText(tr("Pause"));
    m_cmdPause->setEnabled(false);
    m_cmdCancel->setEnabled(false);
}


void FileCopyProgressWidget::stopWatchClockStop()
{
    if (m_stopWatchTimer.isValid())
        m_elapsed_ns += m_stopWatchTimer.nsecsElapsed();
    m_stopWatchTimer.invalidate();
}


void FileCopyProgressWidget::stopWatchClockStart()
{
    if (!m_stopWatchTimer.isValid())
        m_stopWatchTimer.start();
}


void FileCopyProgressWidget::updateUi()
{
    m_progressBar->setValue(m_currentIndex);
    updateUi_statusLabel();
    updateUi_statsLabel();
}


void FileCopyProgressWidget::updateUi_statusLabel()
{
    if (m_paused)
        m_progressLabel->setText(tr("Paused at file %1 of %2.").arg(m_currentIndex).arg(m_relFilesList.size()));
    else
        m_progressLabel->setText(tr("Copying file %1 of %2...").arg(m_currentIndex).arg(m_relFilesList.size()));
}


void FileCopyProgressWidget::updateUi_statsLabel()
{
    // ns skips the time spent in pause
    const qint64 ns = m_elapsed_ns + (m_stopWatchTimer.isValid() ? m_stopWatchTimer.nsecsElapsed() : 0);
    const double seconds = double(ns) / 1e9;
    const double filesPerSecond = (ns > 0) ? copiedCount() / seconds : 0.0;
    const double bytesPerSecond = (ns > 0) ? double(m_copiedBytes) / seconds : 0.0;

    const QLocale locale;
    m_statsLabel->setText(tr("Time: %1 - %2 files/s - %3/s")
                              .arg(QtNoid::Common::Scale::nanoSecsUpToDays(ns),
                                   locale.toString(filesPerSecond, 'f', 2),
                                   QtNoid::Common::Scale::autoUpToExaByte(bytesPerSecond)));
}

} // namespace UiCommon
} // namespace QtNoid
