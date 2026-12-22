#include "QtNoidUiCommon/core.h"
#include "QtNoidApp/QtNoidApp"

#include <QComboBox>
#include <QJsonArray>

namespace QtNoid {
namespace UiCommon {



bool Core::restoreComboBoxTextItems(QComboBox* cbo, const QJsonObject& cboConfig)
{
    bool finalResult = false;
    do {
        // Validate cboConfig
        if(cbo == nullptr) {break;}
        if(!cboConfig.contains("items")) {break;}
        if(!cboConfig.value("items").isArray()) {break;}
        if(!cboConfig.contains("currentText")) {break;}

        QStringList items;
        const QJsonArray itemsArray = cboConfig.value("items").toArray();
        for (const QJsonValue& val : itemsArray) {
            items << val.toString();
        }
        items.removeDuplicates();

        QString currentItem = cboConfig.value("currentText").toString();

        // Validate BEFORE touching cbo - a failed restore must leave the
        // combobox exactly as it was.
        if(!items.contains(currentItem)) {
            break;
        }

        // All test ok we can touch cbo
        cbo->clear();
        cbo->addItems(items);
        cbo->setCurrentText(currentItem);

        finalResult = true;
    } while(0);

    return finalResult;
}

QJsonObject Core::saveComboBoxTextItems(QComboBox* cbo)
{
    if(cbo == nullptr)
        return {};

    QJsonObject cboJson;

    QStringList items;
    for(int ii=0; ii<cbo->count(); ii++) {
        items << cbo->itemText(ii);
    }
    cboJson["items"] = QJsonArray::fromStringList(items);
    cboJson["currentText"] = cbo->currentText();

    return cboJson;
}


}   // namespace UiCommon
}   // namespace QtNoid
