#include "foldercombobox.h"
#include <QDesktopServices>
#include <QDir>
#include <QEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QLineEdit>
#include <QInputDialog>
#include "QtNoidApp/QtNoidApp"

FolderComboBox::FolderComboBox(QWidget* parent)
    : QComboBox(parent)
{
    m_baseAbsoluteDir = QtNoid::App::Core::appExeOrAppBundlePathAsDir();

    // Emit the newFolderSelected when user activate drop box to select a different path
    connect(this, &QComboBox::currentTextChanged, this, [&](const QString &val){
        // qDebug() << "FolderComboBox::currentTextChanged" << val;
        // if(val.isEmpty()) {
        //     return;
        // }
        emit newFolderSelected(absolutePath());
    });

    // setEditable(true);
    // qDebug() << lineEdit();
    // lineEdit()->installEventFilter(this);
}

QString FolderComboBox::tryToGetSubFolderOfAppFolder(const QString &subPath)
{
    const QDir mainDir = QtNoid::App::Core::appExeOrAppBundlePathAsDir();
    const QString rel = mainDir.relativeFilePath(subPath);
    if(QDir::isRelativePath(rel) && rel != ".." && !rel.startsWith("../")) {
        return rel;
    }
    return subPath;
}

QString FolderComboBox::tryToGetSubFolderOf(const QString &mainPath, const QString &subPath)
{
    const QDir mainDir(mainPath);
    const QString rel = mainDir.relativeFilePath(subPath);
    if(QDir::isRelativePath(rel) && rel != ".." && !rel.startsWith("../")) {
        return rel;
    }
    return subPath;
}

QString FolderComboBox::tryToGetSubFolderOf(const QDir &mainDir, const QString &subPath)
{
    const QString rel = mainDir.relativeFilePath(subPath);
    if(QDir::isRelativePath(rel) && rel != ".." && !rel.startsWith("../")) {
        return rel;
    }
    return subPath;
}


bool FolderComboBox::eventFilter(QObject *watched, QEvent *ev)
{
    if (ev->type() == QEvent::MouseButtonDblClick
        && (watched == this || watched == lineEdit())) {
        return event(ev);
    }
    return QWidget::eventFilter(watched, ev);
}

bool FolderComboBox::event(QEvent* event)
{
    if (event->type() == QEvent::MouseButtonDblClick) {
        qDebug() << __func__ << event;
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            selectFolder();
            m_ignoreNextMouseRelease = true;
            return true;
        }
    }
    else if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
        QRect dropdownRect = rect();
        dropdownRect.setLeft(width() - 20);
        if (dropdownRect.contains(mouseEvent->pos())) {
            // qDebug() << __func__ << event << "Dropdown button click";
            showPopup();
            return true;
        }
    }
    else if (event->type() == QEvent::MouseButtonRelease && m_ignoreNextMouseRelease) {
        m_ignoreNextMouseRelease = false;
        return true;
    }

    return QComboBox::event(event);
}

QString FolderComboBox::absolutePath() const
{
    return m_baseAbsoluteDir.absoluteFilePath(currentText());
}

void FolderComboBox::setPath(const QString& relPath)
{
    // qDebug() << __func__ << QtNoid::App::Core::groupNameFromObjectOrClass(this) << relPath;

    // Add the folder to the comboBox if it's not already there
    int index = findText(relPath);

    if (index == -1) {
        addItem(relPath);
        setCurrentIndex(count() - 1);
    } else {
        setCurrentIndex(index);
    }
}

QString FolderComboBox::path() const
{
    return currentText();
}

bool FolderComboBox::createNewFolder()
{
    bool ok = false;
    const QString relativeFolderPath = QInputDialog::getText(
        this,
        tr("New Folder"),
        tr("Folder name:"),
        QLineEdit::Normal,
        {},
        &ok
        );

    if (!ok || relativeFolderPath.isEmpty()) {
        return false;
    }

    if (relativeFolderPath.contains('/') || relativeFolderPath.contains('\\')) {
        QMessageBox::warning(this, tr("New Folder"),
                             tr("The folder name cannot contain '/' or '\\'.\n" "Adding a path is not allowed"));
        return false;
    }

    const QString newFolderFullPath = m_baseAbsoluteDir.absoluteFilePath(relativeFolderPath);

    if(QDir(newFolderFullPath).exists()) {
        QMessageBox::warning(this, tr("New Folder"),
                             tr("The folder already exists"));
        return false;
    }

    if (!QDir().mkpath(newFolderFullPath)) {
        QMessageBox::warning(this, tr("New Folder"),
                             tr("Unable to create folder:\n%1").arg(QDir::toNativeSeparators(newFolderFullPath)));
        return false;
    }

    setPath(relativeFolderPath);
    return true;
}

void FolderComboBox::selectFolder()
{
    // qDebug() << __func__ << QtNoid::App::Core::groupNameFromObjectOrClass(this);

    if(m_confirmDiscardChanges && !m_confirmDiscardChanges()){
        return;
    }


    QString newPath = QFileDialog::getExistingDirectory(
        this,
        tr("Select Destination Folder"),
        absolutePath()
        );

    if (newPath.isEmpty()) {
        return;
    }

    // Check if relative or absolute
    QString relPath = tryToGetSubFolderOf(m_baseAbsoluteDir, newPath);


    if (m_validator) {
        QString custom;
        if (!m_validator(relPath, &custom)) {
            QString error = custom.isEmpty() ? tr("Folder not accepted") : custom;
            // qDebug() << __func__ << error << relPath;

            QMessageBox::warning(this, tr("Folder not valid"),
                                 tr("The folder:\n%1\n\nIs not acceptable.\n\n%2")
                                     .arg(QDir::toNativeSeparators(relPath), error));

            return;
        }
    }

    if (m_refiner) {
        relPath = m_refiner(relPath);
    }

    // Check if it is the same path
    // if (QFileInfo(relPath) == QFileInfo(path())) { - not usable for relative path
    if (relPath == path()) {
        return;
    }

    setPath(relPath);
}

QString FolderComboBox::basePath() const
{
    return m_baseAbsoluteDir.absolutePath();
}

void FolderComboBox::setBasePath(const QString &newBasePath)
{
    // qDebug() << __func__ << QtNoid::App::Core::groupNameFromObjectOrClass(this) << newBasePath;

    QString cleanNewAbsoluteBasePath;
    if(QDir::isRelativePath(newBasePath)){
        cleanNewAbsoluteBasePath = m_baseAbsoluteDir.absoluteFilePath(newBasePath);
    }
    else {
        cleanNewAbsoluteBasePath = newBasePath;
    }
    cleanNewAbsoluteBasePath = QDir::cleanPath(cleanNewAbsoluteBasePath);
    if(m_baseAbsoluteDir == cleanNewAbsoluteBasePath){
        return;
    }
    m_baseAbsoluteDir = cleanNewAbsoluteBasePath;
}


void FolderComboBox::contextMenuEvent(QContextMenuEvent* event)
{
    QMenu menu;
    QAction* selectFolderAction = menu.addAction(tr("Select Folder"));
    QAction* openOsAction = menu.addAction(tr("Open folder in File Explorer"));
    QAction* resetAction = menu.addAction(tr("Clear Recent List"));
    QAction* createNewFolderAction = menu.addAction(tr("Create New Folder"));
    QAction* selected = menu.exec(event->globalPos());

    if (selected == selectFolderAction) {
        selectFolder();
    }
    else if (selected == resetAction) {
        clear();
        setCurrentIndex(-1);
    }
    else if(selected == createNewFolderAction) {
        createNewFolder();
    }
    else if(selected == openOsAction) {
        // qDebug() << Q_FUNC_INFO << currentText();
        QDesktopServices::openUrl(QUrl::fromLocalFile(absolutePath()));
    }
}


