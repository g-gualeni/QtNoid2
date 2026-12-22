#include <QComboBox>
#include <QJsonArray>
#include <QTest>
#include <QtNoidUiCommon/QtNoidUiCommon>


class TestQtNoidUiCommonCore : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // ComboBox tests
    void testSaveComboBoxTextItems();
    void testRestoreComboBoxTextItems();
    void testRestoreComboBoxTextItemsRemovesDuplicates();
    void testRestoreComboBoxTextItemsLeavesComboUntouchedOnInvalidCurrentText();


private:


};

using namespace QtNoid::UiCommon;


void TestQtNoidUiCommonCore::initTestCase()
{}

void TestQtNoidUiCommonCore::cleanupTestCase()
{}

void TestQtNoidUiCommonCore::init()
{}

void TestQtNoidUiCommonCore::cleanup()
{}

void TestQtNoidUiCommonCore::testSaveComboBoxTextItems()
{
    // Sanity check: Handle null pointer gracefully (should not crash)
    QComboBox* cboNull = nullptr;
    QJsonObject cboNullJson = Core::saveComboBoxTextItems(cboNull);
    qDebug() << cboNullJson;

    // Test 0: Save empty combo box
    QComboBox* cbo0 = new QComboBox();
    QJsonObject cbo0Json = Core::saveComboBoxTextItems(cbo0);
    // qDebug() << cbo0Json;
    QVERIFY(cbo0Json.contains("items"));
    QVERIFY(cbo0Json.contains("currentText"));
    delete cbo0;

    // Test 1: Save combo box items
    QComboBox* cbo1 = new QComboBox();
    cbo1->addItems({"Option1", "Option2", "Option3"});
    QJsonObject cbo1Json = Core::saveComboBoxTextItems(cbo1);
    // qDebug() << cbo1Json;

    const QJsonArray itemsArray = cbo1Json["items"].toArray();
    QCOMPARE(itemsArray.size(), 3);
    QCOMPARE(itemsArray.at(0), "Option1");
    QCOMPARE(itemsArray.at(1), "Option2");
    QCOMPARE(itemsArray.at(2), "Option3");

    // Verify current item was saved as "CurrentText"
    QString cbo1CurrentText = cbo1Json["currentText"].toString();
    QCOMPARE(cbo1->currentText(), cbo1CurrentText);

    delete cbo1;
}

void TestQtNoidUiCommonCore::testRestoreComboBoxTextItems()
{
    // Create a json object and initialize a combo box
    QJsonObject combo1;
    combo1["currentText"] = "Item1";
    combo1["items"] = QJsonArray::fromStringList({"Item0", "Item1"});
    QComboBox* cbo1 = new QComboBox();
    auto res1 = Core::restoreComboBoxTextItems(cbo1, combo1);
    QVERIFY(res1);
    QCOMPARE(cbo1->itemText(0), "Item0");
    QCOMPARE(cbo1->itemText(1), "Item1");
    QCOMPARE(cbo1->currentText(), "Item1");
    delete cbo1;

    // Create a JSON object and try with a non existing current text.
    // currentText is validated against items BEFORE the combo box is
    // touched, so a failed restore must leave it exactly as it started -
    // still empty here, not populated with the rejected config's items.
    QJsonObject combo2;
    combo2["currentText"] = "Item5";
    combo2["items"] = QJsonArray::fromStringList({"Item0", "Item1"});
    QComboBox* cbo2 = new QComboBox();
    auto res2 = Core::restoreComboBoxTextItems(cbo2, combo2);
    QVERIFY(!res2);
    QCOMPARE(cbo2->count(), 0);
    delete cbo2;

    // Init with an empty json
    QJsonObject combo3;
    QComboBox* cbo3 = new QComboBox();
    auto res3 = Core::restoreComboBoxTextItems(cbo3, combo3);
    QVERIFY(!res3);
    QCOMPARE(cbo3->count(), 0);
    delete cbo3;

    // An empty json should not change the content
    QComboBox* cbo4 = new QComboBox();
    cbo4->addItems({"Item0", "Item1", "Item2"});
    QJsonObject combo4;
    auto res4 = Core::restoreComboBoxTextItems(cbo4, combo4);
    QVERIFY(!res4);
    QCOMPARE(cbo4->count(), 3);
    QCOMPARE(cbo4->itemText(0), "Item0");
    QCOMPARE(cbo4->itemText(1), "Item1");
    QCOMPARE(cbo4->itemText(2), "Item2");
    QCOMPARE(cbo4->currentText(), "Item0");
    delete cbo4;
}

void TestQtNoidUiCommonCore::testRestoreComboBoxTextItemsRemovesDuplicates()
{
    // "Item0" and "Item1" each appear more than once, interleaved rather
    // than adjacent, to make sure dedup isn't just collapsing runs of
    // consecutive repeats. The first occurrence of each should survive,
    // in its original relative order, and the rest should be dropped.
    QJsonObject combo;
    combo["currentText"] = "Item1";
    combo["items"] = QJsonArray::fromStringList({"Item0", "Item1", "Item0", "Item2", "Item1"});
    QComboBox* cbo = new QComboBox();
    auto res = Core::restoreComboBoxTextItems(cbo, combo);
    QVERIFY(res);
    QCOMPARE(cbo->count(), 3);
    QCOMPARE(cbo->itemText(0), "Item0");
    QCOMPARE(cbo->itemText(1), "Item1");
    QCOMPARE(cbo->itemText(2), "Item2");
    QCOMPARE(cbo->currentText(), "Item1");
    delete cbo;
}

void TestQtNoidUiCommonCore::testRestoreComboBoxTextItemsLeavesComboUntouchedOnInvalidCurrentText()
{
    // restoreComboBoxTextItems() currently clears/repopulates the combo box
    // BEFORE checking that currentText is actually one of the items (the
    // check happens after the mutation, not before) - so a caller that
    // sees a false return and assumes "nothing changed" is wrong. This
    // test documents the expected, fixed behaviour: on failure the combo
    // box must be left exactly as it was.
    QComboBox* cbo = new QComboBox();
    cbo->addItems({"Original0", "Original1"});
    cbo->setCurrentText("Original1");

    QJsonObject combo;
    combo["currentText"] = "NotInList";
    combo["items"] = QJsonArray::fromStringList({"New0", "New1"});

    auto res = Core::restoreComboBoxTextItems(cbo, combo);

    QVERIFY(!res);
    QCOMPARE(cbo->count(), 2);
    QCOMPARE(cbo->itemText(0), "Original0");
    QCOMPARE(cbo->itemText(1), "Original1");
    QCOMPARE(cbo->currentText(), "Original1");
    delete cbo;
}



QTEST_MAIN(TestQtNoidUiCommonCore)
#include "test_uicommon_core.moc"

