
#ifndef QTNOID_CORE_H
#define QTNOID_CORE_H

#include "global.h"
#include <QDir>
#include <QObject>
#include <QString>

class QMainWindow;
class QShortcut;


namespace QtNoid {
namespace App {


class QTNOID_APP_EXPORT Core
{
public:
    static QDir appExeOrAppBundlePathAsDir();
    static QString appExeOrAppBundleDirPath();
    static QString appExeOrAppBundleFilePath();
    static QString filePathAsAppSibling(const QString& fileName={});
    static QMainWindow* mainWindowFromWidget(QWidget& ref);
    static QMainWindow* mainWindowFromWidget(QWidget* ref);
    static QString groupNameFromObjectOrClass(const QObject& ref);
    static QString groupNameFromObjectOrClass(const QObject* ref);
    static bool updateMainWindowTitle(bool changed, QWidget* ref);
    static QImage fullDialogGrab(QWidget* ref);

private:
    static QString resolveAppBundleRoot(const QString& appFilePath);
};


} // namespace App
} // namespace QtNoid

#endif // QTNOID_CORE_H
