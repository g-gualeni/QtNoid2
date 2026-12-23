#ifndef QTNOID_UICOMMON_CONFIG_WIDGET_H
#define QTNOID_UICOMMON_CONFIG_WIDGET_H

#include "global.h"
#include <QDialog>
#include <QPointer>
#include <QtNoidApp/QtNoidApp>

class QLabel;
class QTabWidget;

namespace QtNoid {
namespace UiCommon {

class QTNOID_UICOMMON_EXPORT ConfigWidget : public QDialog
{
    Q_OBJECT
public:
    explicit ConfigWidget(QWidget *parent = nullptr);
    ~ConfigWidget() override;

    QtNoid::App::Config* config() const;
    void setConfig(QtNoid::App::Config* newConfig);

private slots:
    void updateUi();

private:
    QPointer<QtNoid::App::Config> m_config;

    QLabel *m_titleLabel = nullptr;
    QTabWidget *m_tabWidget = nullptr;

};




} // namespace App
} // namespace UiCommon

#endif // QTNOID_UICOMMON_CONFIG_WIDGET_H
