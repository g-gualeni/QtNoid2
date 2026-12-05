#include "frmmanageprojectresources.h"
#include "ui_frmmanageprojectresources.h"
#include "dlgfilediff.h"
#include <QFileDialog>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QSet>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QHeaderView>
#include <QToolButton>
#include <QScrollBar>
#include <QElapsedTimer>
#include <QCryptographicHash>
#include <QMouseEvent>
#include <QShowEvent>
#include <QGuiApplication>
#include <QtNoidApp/configglobal.h>
#include <QtNoidApp/core.h>
#include <QtNoidCommon/QtNoidCommon>
#include <QtNoidUiCommon/QtNoidUiCommon>

frmManageProjectResources::frmManageProjectResources(QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::frmManageProjectResources)
{
    ui->setupUi(this);
    connect(ui->cmdUpdate, &QToolButton::clicked, this, &frmManageProjectResources::updateFileCompare);
    connect(ui->cmdFilterModified, &QToolButton::toggled, this, &frmManageProjectResources::applyModifiedFilter);

    // Initialize file comparison model
    m_fileComparisonModel = new QStandardItemModel(0, ColCount, this);
    m_fileComparisonModel->setHorizontalHeaderLabels({"Source", "<-", "Status", "->", "Destination"});
    QFont headerFont = ui->tableView->horizontalHeader()->font();
    headerFont.setBold(true);
    ui->tableView->horizontalHeader()->setFont(headerFont);
    ui->tableView->setModel(m_fileComparisonModel);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->horizontalHeader()->setSectionResizeMode(ColUpdateSource, QHeaderView::ResizeToContents);
    ui->tableView->horizontalHeader()->setSectionResizeMode(ColStatus, QHeaderView::ResizeToContents);
    ui->tableView->horizontalHeader()->setSectionResizeMode(ColAction, QHeaderView::ResizeToContents);

    // Lazy loading: create buttons only for visible rows
    connect(ui->tableView->verticalScrollBar(), &QScrollBar::valueChanged,
            this, &frmManageProjectResources::createVisibleButtons);

    // Double click to open diff dialog - use event filter on viewport
    ui->tableView->viewport()->installEventFilter(this);

    // Folder combos: recent folders saved in appConfig, comparison refreshed on change
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    QtNoid::UiCommon::Core::restoreComboBoxTextItems(ui->txtSourceBaseFolder,
        appConfig->restoreAsJson("SourceFolders", {}, pageName));
    QtNoid::UiCommon::Core::restoreComboBoxTextItems(ui->txtProjectFolder,
        appConfig->restoreAsJson("DestinationFolders", {}, pageName));

    auto refreshIfVisible = [this]() {
        if (isVisible())
            updateFileCompare();
    };
    connect(ui->txtSourceBaseFolder, &FolderComboBox::newFolderSelected, this, refreshIfVisible);
    connect(ui->txtProjectFolder, &FolderComboBox::newFolderSelected, this, refreshIfVisible);

}

frmManageProjectResources::~frmManageProjectResources()
{
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    appConfig->saveValue("SourceFolders",
        QtNoid::UiCommon::Core::saveComboBoxTextItems(ui->txtSourceBaseFolder), pageName);
    appConfig->saveValue("DestinationFolders",
        QtNoid::UiCommon::Core::saveComboBoxTextItems(ui->txtProjectFolder), pageName);
    delete ui;
}

void frmManageProjectResources::showEvent(QShowEvent* event)
{
    QDialog::showEvent(event);
    updateFileCompare();
}

bool frmManageProjectResources::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == ui->tableView->viewport() && event->type() == QEvent::MouseButtonDblClick) {
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
        QModelIndex index = ui->tableView->indexAt(mouseEvent->pos());
        if (index.isValid()) {
            onTableDoubleClicked(index);
            return true;
        }
    }
    return QDialog::eventFilter(watched, event);
}

QString frmManageProjectResources::sourceFolder() const
{
    // No folder selected: empty, not the base path
    if (ui->txtSourceBaseFolder->path().isEmpty())
        return {};
    return ui->txtSourceBaseFolder->absolutePath();
}

void frmManageProjectResources::setSourceFolder(const QString& newSourceFolder)
{
    // Shown relative to the base path when the folder is inside it
    ui->txtSourceBaseFolder->setPath(QtNoid::Common::File::tryToGetSubFolderOf(
        ui->txtSourceBaseFolder->basePath(), newSourceFolder));
}

void frmManageProjectResources::setSourceBasePath(const QString& basePath)
{
    ui->txtSourceBaseFolder->setBasePath(basePath);
}

QString frmManageProjectResources::sourceAbsoluteFile(const QString& relFile) const
{
    return QDir::cleanPath(sourceFolder() + "/" + relFile);
}

QString frmManageProjectResources::destinationFolder() const
{
    // No folder selected: empty, not the base path
    if (ui->txtProjectFolder->path().isEmpty())
        return {};
    return ui->txtProjectFolder->absolutePath();
}

void frmManageProjectResources::setDestinationFolder(const QString& newDestinationFolder)
{
    // Shown relative to the base path when the folder is inside it
    ui->txtProjectFolder->setPath(QtNoid::Common::File::tryToGetSubFolderOf(
        ui->txtProjectFolder->basePath(), newDestinationFolder));
}

void frmManageProjectResources::setDestinationBasePath(const QString& basePath)
{
    ui->txtProjectFolder->setBasePath(basePath);
}

QString frmManageProjectResources::destinationAbsoluteFile(const QString& relFile) const
{
    return QDir::cleanPath(destinationFolder() + "/" + relFile);
}

void frmManageProjectResources::loadSourceFileList()
{
    m_sourceFileList.clear();
    const QStringList files = QtNoid::Common::File::listSubPathRecursively(sourceFolder());
    m_sourceFileList = QSet<QString>(files.begin(), files.end());
}

void frmManageProjectResources::loadDestinationFileList()
{
    m_destinationFileList.clear();
    const QStringList files = QtNoid::Common::File::listSubPathRecursively(destinationFolder());
    m_destinationFileList = QSet<QString>(files.begin(), files.end());
}

void frmManageProjectResources::addFileComparison(const QString& sourceFile, const QString& status, const QString& destinationFile)
{
    QList<QStandardItem*> items(ColCount, nullptr);
    items[ColSource] = new QStandardItem(sourceFile);
    items[ColUpdateSource] = new QStandardItem();
    items[ColStatus] = new QStandardItem(status);
    items[ColStatus]->setTextAlignment(Qt::AlignCenter);
    items[ColAction] = new QStandardItem();
    items[ColDestination] = new QStandardItem(destinationFile);
    m_fileComparisonModel->appendRow(items);
}

void frmManageProjectResources::createButtonForRow(int row)
{
    QString sourceFile = m_fileComparisonModel->item(row, ColSource)->text();
    QString destFile = m_fileComparisonModel->item(row, ColDestination)->text();
    QString status = m_fileComparisonModel->item(row, ColStatus)->text();

    // Only show buttons if files are different
    // "==" means identical - no buttons needed
    // "!=" means both exist but differ - show both buttons
    // "=>" means source only - show "->" button
    // "<=" means dest only - show "<-" button

    // Create "copy to destination" button (->)
    // Show when: source exists AND (files differ OR source only)
    QModelIndex actionIndex = m_fileComparisonModel->index(row, ColAction);
    bool showCopyToDest = !sourceFile.isEmpty() && (status == "!=" || status == "=>");
    if (!ui->tableView->indexWidget(actionIndex) && showCopyToDest) {
        QToolButton* btn = new QToolButton();
        btn->setText("->");
        btn->setProperty("row", row);
        connect(btn, &QToolButton::clicked, this, [this, btn]() {
            int r = btn->property("row").toInt();
            onCopyButtonClicked(r);
        });
        ui->tableView->setIndexWidget(actionIndex, btn);
    }

    // Create "update source" button (<-)
    // Show when: dest exists AND (files differ OR dest only)
    QModelIndex updateSourceIndex = m_fileComparisonModel->index(row, ColUpdateSource);
    bool showUpdateSource = !destFile.isEmpty() && (status == "!=" || status == "<=");
    if (!ui->tableView->indexWidget(updateSourceIndex) && showUpdateSource) {
        QToolButton* btn = new QToolButton();
        btn->setText("<-");
        btn->setProperty("row", row);
        connect(btn, &QToolButton::clicked, this, [this, btn]() {
            int r = btn->property("row").toInt();
            onUpdateSourceButtonClicked(r);
        });
        ui->tableView->setIndexWidget(updateSourceIndex, btn);
    }

    // Create "delete" button (X) on the side of the extra file
    // "=>" source only: next to Source, "<=" dest only: next to Destination
    if (status == "=>" || status == "<=") {
        const bool sourceOnly = (status == "=>");
        QModelIndex deleteIndex = m_fileComparisonModel->index(row, sourceOnly ? ColUpdateSource : ColAction);
        if (!ui->tableView->indexWidget(deleteIndex)) {
            QToolButton* btn = new QToolButton();
            btn->setText("X");
            btn->setToolTip(tr("Delete %1").arg(sourceOnly ? sourceFile : destFile));
            btn->setProperty("row", row);
            connect(btn, &QToolButton::clicked, this, [this, btn]() {
                int r = btn->property("row").toInt();
                onDeleteButtonClicked(r);
            });
            ui->tableView->setIndexWidget(deleteIndex, btn);
        }
    }
}

void frmManageProjectResources::createVisibleButtons()
{
    updateVisibleRows();
}

void frmManageProjectResources::updateVisibleRows()
{
    QRect viewportRect = ui->tableView->viewport()->rect();
    int firstVisibleRow = ui->tableView->rowAt(viewportRect.top());
    int lastVisibleRow = ui->tableView->rowAt(viewportRect.bottom());

    if (firstVisibleRow < 0)
        firstVisibleRow = 0;
    if (lastVisibleRow < 0)
        lastVisibleRow = m_fileComparisonModel->rowCount() - 1;

    for (int row = firstVisibleRow; row <= lastVisibleRow; ++row) {
        createButtonForRow(row);
        compareFileForRow(row);
    }
}

void frmManageProjectResources::compareFileForRow(int row)
{
    // Skip if already compared
    if (m_comparedRows.contains(row))
        return;

    QString sourceFile = m_fileComparisonModel->item(row, ColSource)->text();
    QString destFile = m_fileComparisonModel->item(row, ColDestination)->text();

    // Only compare if both files exist (status == "==")
    if (sourceFile.isEmpty() || destFile.isEmpty())
        return;

    QString fullSourcePath = sourceAbsoluteFile(sourceFile);
    QString fullDestPath = destinationAbsoluteFile(destFile);

    QFile srcFile(fullSourcePath);
    QFile dstFile(fullDestPath);

    bool filesMatch = false;

    if (srcFile.open(QIODevice::ReadOnly) && dstFile.open(QIODevice::ReadOnly)) {
        QCryptographicHash srcHash(QCryptographicHash::Md5);
        QCryptographicHash dstHash(QCryptographicHash::Md5);

        srcHash.addData(&srcFile);
        dstHash.addData(&dstFile);

        filesMatch = (srcHash.result() == dstHash.result());
    }

    // Mark as compared
    m_comparedRows.insert(row);

    // If files differ, highlight source in red
    if (!filesMatch) {
        QStandardItem* sourceItem = m_fileComparisonModel->item(row, ColSource);
        sourceItem->setForeground(QBrush(Qt::red));

        // Update status to show difference
        QStandardItem* statusItem = m_fileComparisonModel->item(row, ColStatus);
        statusItem->setText("!=");
        statusItem->setForeground(QBrush(Qt::red));

        // Create buttons now that status changed to "!="
        createButtonForRow(row);

        // Update footer to reflect the new difference count
        updateTableFooter();
    }

}

void frmManageProjectResources::updateFileCompare()
{
    QElapsedTimer ET;
    ET.start();

    clearFileComparisons();
    loadSourceFileList();
    loadDestinationFileList();

    QSet<QString> srcSet(m_sourceFileList.begin(), m_sourceFileList.end());
    QSet<QString> dstSet(m_destinationFileList.begin(), m_destinationFileList.end());

    const QSet<QString> allFilesSet = srcSet | dstSet;
    QList<QString> allFilesList(allFilesSet.begin(), allFilesSet.end());
    std::ranges::sort(allFilesList);

    for (const QString& file : std::as_const(allFilesList)) {
        bool src = srcSet.contains(file);
        bool dst = dstSet.contains(file);

        if(src && dst) {
            addFileComparison(file, "==", file);
        }
        else if(src) {
            addFileComparison(file, "=>", {});
        }
        else {
            addFileComparison({}, "<=", file);
        }
    }

    // UPDATE rebuilds all the rows: apply the filter again
    if (ui->cmdFilterModified->isChecked())
        applyModifiedFilter();

    // Create buttons only for initially visible rows
    createVisibleButtons();

    const QString elapsedText = QtNoid::Common::Scale::nanoSecsUpToDays(ET.nsecsElapsed());

    // Update the footer with statistics and elapsed time
    updateTableFooter(elapsedText);

    // qDebug() << __func__ << "Elapsed time: " << elapsedText;
}

void frmManageProjectResources::clearFileComparisons()
{
    m_fileComparisonModel->removeRows(0, m_fileComparisonModel->rowCount());
    m_comparedRows.clear();
    ui->lblTableFooter->clear();
}

void frmManageProjectResources::updateTableFooter(const QString& elapsedText)
{
    const int rowCount = m_fileComparisonModel->rowCount();
    int total = 0;
    int matching = 0;      // ==
    int sourceOnly = 0;    // =>
    int destOnly = 0;      // <=
    int different = 0;     // !=

    for (int row = 0; row < rowCount; ++row) {
        QString status = m_fileComparisonModel->item(row, ColStatus)->text();
        if (status != "--")       // "--" = file deleted
            ++total;
        if (status == "==")
            ++matching;
        else if (status == "=>")
            ++sourceOnly;
        else if (status == "<=")
            ++destOnly;
        else if (status == "!=")
            ++different;
    }

    QString footerText = tr("Total: %1  |  Matching: %2  |  Source only: %3  |  Dest only: %4  |  Different: %5")
                             .arg(total)
                             .arg(matching)
                             .arg(sourceOnly)
                             .arg(destOnly)
                             .arg(different);

    if (!elapsedText.isEmpty()) {
        footerText += tr("  |  Time: %1").arg(elapsedText);
    }

    ui->lblTableFooter->setText(footerText);
}

int frmManageProjectResources::fileComparisonCount() const
{
    return m_fileComparisonModel->rowCount();
}



void frmManageProjectResources::onCopyButtonClicked(int row)
{
    QString sourceFile = m_fileComparisonModel->item(row, ColSource)->text();
    QString status = m_fileComparisonModel->item(row, ColStatus)->text();

    if (sourceFile.isEmpty()) {
        QMessageBox::warning(this, tr("Copy Error"), tr("No source file to copy."));
        return;
    }

    // Build full source path
    QString fullSourcePath = sourceAbsoluteFile(sourceFile);

    // Build destination path in project folder
    QString fullDestPath = destinationAbsoluteFile(sourceFile);

    // Check if source exists
    if (!QFile::exists(fullSourcePath)) {
        QMessageBox::warning(this, tr("Copy Error"),
                             tr("Source file does not exist:\n%1").arg(fullSourcePath));
        return;
    }

    // Create destination directory if needed
    QFileInfo destInfo(fullDestPath);
    QDir destDir = destInfo.absoluteDir();
    if (!destDir.exists()) {
        destDir.mkpath(".");
    }

    // Remove existing destination file if it exists
    if (QFile::exists(fullDestPath)) {
        QFile::remove(fullDestPath);
    }

    // Copy the file
    if (QFile::copy(fullSourcePath, fullDestPath)) {
        // Update status in the model
        m_fileComparisonModel->item(row, ColStatus)->setText("==");
        m_fileComparisonModel->item(row, ColDestination)->setText(sourceFile);

        // Reset highlighting (remove red color if present)
        QStandardItem* sourceItem = m_fileComparisonModel->item(row, ColSource);
        sourceItem->setForeground(QBrush(Qt::black));
        QStandardItem* statusItem = m_fileComparisonModel->item(row, ColStatus);
        statusItem->setForeground(QBrush(Qt::black));

        updateTableFooter();

        QMessageBox::information(this, tr("Copy Success"),
                                 tr("File copied successfully:\n%1").arg(fullDestPath));
    } else {
        QMessageBox::critical(this, tr("Copy Error"),
                              tr("Failed to copy file:\n%1\nto:\n%2").arg(fullSourcePath, fullDestPath));
    }
}

void frmManageProjectResources::onUpdateSourceButtonClicked(int row)
{
    QString destFile = m_fileComparisonModel->item(row, ColDestination)->text();

    if (destFile.isEmpty()) {
        QMessageBox::warning(this, tr("Update Source Error"), tr("No destination file to copy from."));
        return;
    }

    // Build full destination path (this is the source for copy)
    QString fullDestPath = destinationAbsoluteFile(destFile);

    // Build source path (this is the target for copy)
    QString fullSourcePath = sourceAbsoluteFile(destFile);

    // Check if destination file exists
    if (!QFile::exists(fullDestPath)) {
        QMessageBox::warning(this, tr("Update Source Error"),
                             tr("Destination file does not exist:\n%1").arg(fullDestPath));
        return;
    }

    // Create source directory if needed
    QFileInfo srcInfo(fullSourcePath);
    QDir srcDir = srcInfo.absoluteDir();
    if (!srcDir.exists()) {
        srcDir.mkpath(".");
    }

    // Remove existing source file if it exists
    if (QFile::exists(fullSourcePath)) {
        QFile::remove(fullSourcePath);
    }

    // Copy the file from destination to source
    if (QFile::copy(fullDestPath, fullSourcePath)) {
        // Update status in the model
        m_fileComparisonModel->item(row, ColStatus)->setText("==");
        m_fileComparisonModel->item(row, ColSource)->setText(destFile);

        // Reset highlighting (remove red color if present)
        QStandardItem* sourceItem = m_fileComparisonModel->item(row, ColSource);
        sourceItem->setForeground(QBrush(Qt::black));
        QStandardItem* statusItem = m_fileComparisonModel->item(row, ColStatus);
        statusItem->setForeground(QBrush(Qt::black));

        updateTableFooter();

        QMessageBox::information(this, tr("Update Source Success"),
                                 tr("Source file updated successfully:\n%1").arg(fullSourcePath));
    } else {
        QMessageBox::critical(this, tr("Update Source Error"),
                              tr("Failed to copy file:\n%1\nto:\n%2").arg(fullDestPath, fullSourcePath));
    }
}

void frmManageProjectResources::onDeleteButtonClicked(int row)
{
    const QString status = m_fileComparisonModel->item(row, ColStatus)->text();
    const bool sourceOnly = (status == "=>");
    if (!sourceOnly && status != "<=")
        return;     // the file exists on both sides (or was already deleted)

    const int fileCol = sourceOnly ? ColSource : ColDestination;
    const QString file = m_fileComparisonModel->item(row, fileCol)->text();
    const QString fullPath = sourceOnly ? sourceAbsoluteFile(file) : destinationAbsoluteFile(file);

    const auto answer = QMessageBox::question(this, tr("Delete File"),
        tr("Move this file to the trash?\n%1").arg(QDir::toNativeSeparators(fullPath)),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    if (QFile::exists(fullPath) && !QFile::moveToTrash(fullPath)) {
        QMessageBox::critical(this, tr("Delete Error"),
                              tr("Failed to move the file to the trash:\n%1").arg(QDir::toNativeSeparators(fullPath)));
        return;
    }

    // Keep the row (the buttons know their row number) but mark it as deleted and hide it.
    // The buttons are not removed: this runs inside the clicked() signal of one of them.
    m_fileComparisonModel->item(row, ColStatus)->setText("--");
    m_fileComparisonModel->item(row, fileCol)->setText({});
    ui->tableView->setRowHidden(row, true);

    updateTableFooter();
}

void frmManageProjectResources::onTableDoubleClicked(const QModelIndex& index)
{
    showDiffForRow(index.row());
}

void frmManageProjectResources::showDiffForRow(int row)
{
    if (row < 0 || row >= m_fileComparisonModel->rowCount())
        return;

    QString sourceFile = m_fileComparisonModel->item(row, ColSource)->text();
    QString destFile = m_fileComparisonModel->item(row, ColDestination)->text();

    // At least one file is needed: a file on one side only is shown alone
    if (sourceFile.isEmpty() && destFile.isEmpty())
        return;

    // An empty path leaves that side of the dialog empty
    QString fullSourcePath = sourceFile.isEmpty() ? QString() : sourceAbsoluteFile(sourceFile);
    QString fullDestPath = destFile.isEmpty() ? QString() : destinationAbsoluteFile(destFile);

    // Check that the files in the table still exist
    if ((!fullSourcePath.isEmpty() && !QFile::exists(fullSourcePath)) ||
        (!fullDestPath.isEmpty() && !QFile::exists(fullDestPath)))
        return;

    m_currentDiffRow = row;

    // Create dialog if needed
    if (!m_diffDialog) {
        m_diffDialog = new DlgFileDiff(this);
        m_diffDialog->setAttribute(Qt::WA_DeleteOnClose);
        connect(m_diffDialog, &DlgFileDiff::previousFileRequested, this, &frmManageProjectResources::onPreviousFile);
        connect(m_diffDialog, &DlgFileDiff::nextFileRequested, this, &frmManageProjectResources::onNextFile);
        connect(m_diffDialog, &QDialog::destroyed, this, [this]() {
            m_diffDialog = nullptr;

        });
    }

    // Count the rows reachable with Previous / Next, for the navigation info
    int comparableCount = 0;
    int currentIndex = 0;
    for (int i = 0; i < m_fileComparisonModel->rowCount(); ++i) {
        if (isViewableRow(i)) {
            if (i < row) currentIndex++;
            comparableCount++;
        }
    }

    const QString notPresent = tr("<i>not present</i>");
    m_diffDialog->setTitles(tr("Source: %1").arg(sourceFile.isEmpty() ? notPresent : sourceFile),
                            tr("Destination: %1").arg(destFile.isEmpty() ? notPresent : destFile));
    m_diffDialog->setFiles(fullSourcePath, fullDestPath);
    m_diffDialog->setNavigationInfo(currentIndex, comparableCount);

    if (!m_diffDialog->isVisible())
        m_diffDialog->show();
}

void frmManageProjectResources::applyModifiedFilter()
{
    const bool onlyModified = ui->cmdFilterModified->isChecked();
    const int rowCount = m_fileComparisonModel->rowCount();

    if (onlyModified) {
        // The comparison is lazy: compare every row before hiding the identical ones
        QGuiApplication::setOverrideCursor(Qt::WaitCursor);
        for (int row = 0; row < rowCount; ++row)
            compareFileForRow(row);
        QGuiApplication::restoreOverrideCursor();
    }

    for (int row = 0; row < rowCount; ++row) {
        const QString status = m_fileComparisonModel->item(row, ColStatus)->text();
        const bool deleted = (status == "--");
        const bool identical = (status == "==");
        ui->tableView->setRowHidden(row, deleted || (onlyModified && identical));
    }

    updateVisibleRows();   // buttons for the rows that are now in view
}

bool frmManageProjectResources::isViewableRow(int row) const
{
    // Rows hidden by the "Different" filter or deleted are skipped
    if (ui->tableView->isRowHidden(row))
        return false;

    const QString src = m_fileComparisonModel->item(row, ColSource)->text();
    const QString dst = m_fileComparisonModel->item(row, ColDestination)->text();
    return !src.isEmpty() || !dst.isEmpty();
}

int frmManageProjectResources::findNextDiffRow(int fromRow, int direction)
{
    int rowCount = m_fileComparisonModel->rowCount();
    int row = fromRow + direction;

    // Wrap around
    for (int i = 0; i < rowCount; ++i) {
        if (row < 0) row = rowCount - 1;
        if (row >= rowCount) row = 0;

        // Found a row to show (visible, with at least one file)
        if (isViewableRow(row))
            return row;

        row += direction;
    }

    return -1;  // No comparable rows found
}

void frmManageProjectResources::onPreviousFile()
{
    int prevRow = findNextDiffRow(m_currentDiffRow, -1);
    if (prevRow >= 0)
        showDiffForRow(prevRow);
}

void frmManageProjectResources::onNextFile()
{
    int nextRow = findNextDiffRow(m_currentDiffRow, +1);
    if (nextRow >= 0)
        showDiffForRow(nextRow);
}

