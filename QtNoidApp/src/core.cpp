#include "QtNoidApp/core.h"
#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QMainWindow>
#include <QWidget>
#include <QScreen>
#include <QShortcut>
#include <QClipboard>
#include <QColorSpace>
#include <QtNoidCommon/QtNoidCommon>

namespace QtNoid {
namespace App {


/**
 * @brief Core::appExeOrAppBundlePathAsDir is used to manage files into the
 * application execution folder or the Application Bundle folder.
 * This is helpful to save configuration files or resources for the application.
 * @return a QDir rooted at the Application Executable or Application Bundle folder
 */
QDir Core::appExeOrAppBundlePathAsDir()
{
    const QString &appFilePath = qApp->applicationDirPath();
    if(appFilePath.contains(".app/Contents/MacOS")){
        // This is a bundle for macOS
        QFileInfo FI(appFilePath);
        QDir dir;
        FI.setFile(dir.cleanPath(FI.filePath() + "/../../../"));
        return QDir(FI.filePath());
    }
    else {
        return QDir(appFilePath);
    }
}


/**
 * @brief Core::appExeOrAppBundleDirPath is the QString counterpart of
 * appExeOrAppBundlePathAsDir(), used to manage files into the application
 * execution folder or the Application Bundle folder.
 * This is helpful to save configuration files or resources for the application.
 * @return the Application Executable or the Application Bundle folder
 */
QString Core::appExeOrAppBundleDirPath()
{
    const QString &appFilePath = qApp->applicationDirPath();
    if(appFilePath.contains(".app/Contents/MacOS")){
        // This is a bundle for macOS
        QFileInfo FI(appFilePath);
        QDir dir;
        FI.setFile(dir.cleanPath(FI.filePath() + "/../../../"));
        return FI.filePath();
    }
    else {
        return appFilePath;
    }
}


/**
 * @brief Core::appExeOrAppBundleFilePath is used to manage the application's
 * own executable file, resolving to the Application Bundle folder on macOS
 * instead of the raw executable path.
 * @return the Application Executable file, or the Application Bundle folder
 */
QString Core::appExeOrAppBundleFilePath()
{
    const QString &appFilePath = qApp->applicationFilePath();
    if(appFilePath.contains(".app/Contents/MacOS")){
        // This is a bundle for macOS
        QFileInfo FI(appFilePath);
        QDir dir;
        FI.setFile(dir.cleanPath(FI.filePath() + "/../../../"));
        return FI.filePath();
    }
    else {
        return appFilePath;
    }
}


QString Core::filePathAsAppSibling(const QString& fileName)
{

    QString cleanFName;
    if(fileName.isEmpty()) {
        cleanFName = qApp->applicationName() + ".json";
    }
    else {
        QFileInfo FI(fileName);
        cleanFName = FI.fileName();
    }
    // qDebug() << __func__ << cleanFName;

    auto res = appExeOrAppBundlePathAsDir().absoluteFilePath(cleanFName);
    return res;
}



QMainWindow* Core::mainWindowFromWidget(QWidget& ref)
{
    return mainWindowFromWidget(&ref);
}

QMainWindow* Core::mainWindowFromWidget(QWidget* ref)
{
    if (ref == nullptr)
        return nullptr;

    QObject* parent = ref->parent();
    if (parent == nullptr) {
        // Could be this is already the main window
        return qobject_cast<QMainWindow *>(ref);;
    }
    // Loop till the QMainWindow
    while (parent->isWidgetType()) {
        if (parent->parent() == nullptr) {
            break;
        }
        parent = parent->parent();
    }
    return qobject_cast<QMainWindow *>(parent);
}



QString Core::groupNameFromObjectOrClass(const QObject& ref)
{
    return groupNameFromObjectOrClass(&ref);
}

QString Core::groupNameFromObjectOrClass(const QObject* ref)
{
    if (ref == nullptr)
        return QString();

    auto groupName = ref->objectName();
    if(groupName.isEmpty()) {
        // qDebug() << __func__ << ref->metaObject()->className();
        return QtNoid::Common::Text::convertToCamelCase(ref->metaObject()->className());
    }
    else {
        return QtNoid::Common::Text::convertToCamelCase(groupName);
    }
}

bool Core::updateMainWindowTitle(bool changed, QWidget* ref)
{
    auto mainWindow = mainWindowFromWidget(ref);
    if(mainWindow == nullptr)
    {
        return false;
    }

    auto current = mainWindow->windowTitle();
    if(!current.isEmpty() && current.last(1) == "*") {
        current = current.removeLast();
    }
    current = current.trimmed();
    // qDebug() << __func__ << current;
    if(changed) {
        current += "*";
    }
    mainWindow->setWindowTitle(current);

    return true;
}

QImage Core::fullDialogGrab(QWidget* ref)
{
    auto mainWindow = mainWindowFromWidget(ref);
    if(mainWindow == nullptr)
    {
        return {};
    }

    QScreen* screen = mainWindow->screen();
    QRect windowRect = mainWindow->frameGeometry();
    QPoint screenOffset = screen->geometry().topLeft();
    QRect relativeRect = windowRect.translated(-screenOffset);
    QPixmap pixMap = screen->grabWindow(0,
                                        relativeRect.x(),
                                        relativeRect.y(),
                                        relativeRect.width(),
                                        relativeRect.height());

    // This conversion to Image is necessary for macOS
    QImage img = pixMap.toImage();
    img.setColorSpace(QColorSpace());
    return img;
}


}   // namespace App
}   // namespace QtNoid
