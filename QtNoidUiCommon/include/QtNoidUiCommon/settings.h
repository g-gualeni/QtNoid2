#ifndef QTNOID_UICOMMON_SETTINGS_H
#define QTNOID_UICOMMON_SETTINGS_H

#include "global.h"
#include <QDialog>
#include <QPointer>
#include <QtNoidApp/QtNoidApp>

namespace QtNoid {
namespace UiCommon {


class QTNOID_UICOMMON_EXPORT Settings : public QDialog
{
    Q_OBJECT
public:
    explicit Settings(QWidget *parent = nullptr);
    ~Settings() override;

    QtNoid::App::Config* config() const;
    void setConfig(QtNoid::App::Config* newConfig);

private:
    QPointer<QtNoid::App::Config> m_config;
};




} // namespace App
} // namespace UiCommon

#endif // QTNOID_UICOMMON_SETTINGS_H
