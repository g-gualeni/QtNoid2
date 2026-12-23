#include "QtNoidUiCommon/configwidget.h"
#include <QBoxLayout>
#include <QLabel>
#include <QTabWidget>


namespace QtNoid {
namespace UiCommon {

ConfigWidget::ConfigWidget(QWidget *parent):
    QDialog(parent)
{
    m_titleLabel = new QLabel(tr("Configuration"), this);
    m_tabWidget = new QTabWidget(this);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(m_titleLabel);
    layout->addWidget(m_tabWidget, 1);
}

ConfigWidget::~ConfigWidget()
{
}

void ConfigWidget::setConfig(App::Config *newConfig)
{
    m_config = newConfig;
}

void ConfigWidget::updateUi()
{
}

App::Config *ConfigWidget::config() const
{
    return m_config;
}



}   // namespace UiCommon
}   // namespace QtNoid
