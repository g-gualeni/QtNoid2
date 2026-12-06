#include "copyprogressdialog.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

CopyProgressDialog::CopyProgressDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Copying Test Data"));
    setModal(true);

    m_statusLabel = new QLabel(this);
    m_progressBar = new QProgressBar(this);
    m_cmdPause = new QPushButton(tr("Pause"), this);
    m_cmdCancelClose = new QPushButton(tr("Cancel"), this);

    auto* buttonsLayout = new QHBoxLayout();
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(m_cmdPause);
    buttonsLayout->addWidget(m_cmdCancelClose);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_statusLabel);
    mainLayout->addWidget(m_progressBar);
    mainLayout->addLayout(buttonsLayout);

    resize(420, 120);

    m_timer = new QTimer(this);
    m_timer->setInterval(0);
    connect(m_timer, &QTimer::timeout, this, &CopyProgressDialog::onTimerTick);
    connect(m_cmdPause, &QPushButton::clicked, this, &CopyProgressDialog::onCmdPauseClicked);
    connect(m_cmdCancelClose, &QPushButton::clicked, this, &CopyProgressDialog::onCmdCancelCloseClicked);
}

void CopyProgressDialog::startCopy(const QString& baseFolder, const QStringList& relPathFiles, const QString& destinationFolder)
{
    // qDebug() << __func__ << "baseFolder:" << baseFolder
    //          << "\ndestinationFolder:" << destinationFolder;

    m_baseFolder = baseFolder.endsWith('/') ? baseFolder : baseFolder + '/';
    m_files = relPathFiles;
    m_destinationFolder = destinationFolder;
    m_currentIndex = 0;
    m_errorCount = 0;
    m_paused = false;
    m_finished = false;

    m_cmdPause->setText(tr("Pause"));
    m_cmdPause->setEnabled(!m_files.isEmpty());
    m_cmdCancelClose->setText(tr("Cancel"));

    m_progressBar->setMinimum(0);
    m_progressBar->setMaximum(m_files.count());
    m_progressBar->setValue(0);

    QDir().mkpath(m_destinationFolder);

    if (m_files.isEmpty()) {
        m_statusLabel->setText(tr("No files to copy."));
        finishCopy();
        return;
    }
    updateStatusLabel();
    m_timer->start();
}

int CopyProgressDialog::errorCount() const
{
    return m_errorCount;
}

int CopyProgressDialog::copiedCount() const
{
    return m_currentIndex - m_errorCount;
}

void CopyProgressDialog::onTimerTick()
{
    if (m_paused) {
        return;
    }
    copyNextFile();
}

void CopyProgressDialog::copyNextFile()
{
    if (m_currentIndex >= m_files.count()) {
        finishCopy();
        return;
    }

    const QString &relFile = m_files.at(m_currentIndex);
    const QString& srcPath = QDir(m_baseFolder).absoluteFilePath(relFile);
    // qDebug() << __func__ << "m_baseFolder: " << m_baseFolder;
    // qDebug() << __func__ << "srcPath: " << srcPath;

    QFileInfo destInfo(QDir(m_destinationFolder).absoluteFilePath(relFile));
    QDir().mkpath(destInfo.absolutePath());

    const QString dstPath = destInfo.absoluteFilePath();
    // qDebug() << __func__ << "m_destinationFolder: " << m_destinationFolder;
    // qDebug() << __func__ << "dstPath: " << dstPath;

    QFile srcFile(srcPath);
    if (srcFile.copy(dstPath)) {
        QFile::setPermissions(dstPath, QFile::ReadOwner | QFile::WriteOwner);
    } else {
        m_errorCount++;
    }

    m_currentIndex++;
    m_progressBar->setValue(m_currentIndex);
    updateStatusLabel();

    if (m_currentIndex >= m_files.count()) {
        finishCopy();
    }
}

void CopyProgressDialog::updateStatusLabel()
{
    if (m_paused) {
        m_statusLabel->setText(tr("Paused at file %1 of %2.").arg(m_currentIndex).arg(m_files.count()));
    } else {
        m_statusLabel->setText(tr("Copying file %1 of %2...").arg(m_currentIndex).arg(m_files.count()));
    }
}

void CopyProgressDialog::finishCopy()
{
    m_timer->stop();
    m_finished = true;
    m_cmdPause->setEnabled(false);
    m_cmdCancelClose->setText(tr("Close"));

    if (m_errorCount > 0) {
        m_statusLabel->setText(tr("Done, with %1 error(s) out of %2 file(s).").arg(m_errorCount).arg(m_files.count()));
    } else {
        m_statusLabel->setText(tr("Done: %1 file(s) copied.").arg(m_files.count()));
    }
}

void CopyProgressDialog::onCmdPauseClicked()
{
    m_paused = !m_paused;
    m_cmdPause->setText(m_paused ? tr("Resume") : tr("Pause"));
    updateStatusLabel();
}

void CopyProgressDialog::onCmdCancelCloseClicked()
{
    m_timer->stop();
    if (m_finished) {
        accept();
    } else {
        reject();
    }
}
