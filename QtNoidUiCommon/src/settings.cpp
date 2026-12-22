#include "QtNoidUiCommon/settings.h"

namespace QtNoid {
namespace UiCommon {

QtNoid::UiCommon::Settings::Settings(QWidget *parent) :
    QDialog(parent)
{
}

QtNoid::UiCommon::Settings::~Settings()
{
}

QtNoid::App::Config* Settings::config() const
{
    return m_config;
}

void Settings::setConfig(QtNoid::App::Config* newConfig)
{
    m_config = newConfig;
}



}   // namespace UiCommon
}   // namespace QtNoid
