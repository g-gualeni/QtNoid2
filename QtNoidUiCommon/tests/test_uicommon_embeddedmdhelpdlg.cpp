#include <QFile>
#include <QImage>
#include <QScrollBar>
#include <QTemporaryDir>
#include <QTest>
#include <QTextBlock>
#include <QTextBrowser>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextLayout>
#include <QUrl>
#include <QtNoidApp/QtNoidApp>
#include <QtNoidUiCommon/QtNoidUiCommon>

using QtNoid::UiCommon::EmbeddedMdHelpDlg;


class TestQtNoidUiCommonEmbeddedMdHelpDlg : public QObject
{
    Q_OBJECT

private slots:
    void testWindowTitle();
    void testLoadFromResources();
    void testMissingFileKeepsPreviousContent();
    void testLoadFromDisk();
    void testRelativeImage();
    void testLinkToHeading();
    void testLinkToOtherPage();
    void testLinkToHeadingOfOtherPage();
    void testReuse();
    void testConfigPageName();

private:
    const QString m_guide = ":/Guide.md";
    const QString m_other = ":/Other.md";

    static QTextBrowser *browser(EmbeddedMdHelpDlg &dlg) { return dlg.findChild<QTextBrowser*>("txtBrowser"); }
    static QString text(EmbeddedMdHelpDlg &dlg) { return browser(dlg)->toPlainText(); }
    static bool clickLink(QTextBrowser *txt, const QString &linkText);
    static bool isAtTop(QTextBrowser *txt, const QString &heading);
    static bool isLaidOut(QTextBrowser *txt);
};


// Click with the mouse in the middle of the link
bool TestQtNoidUiCommonEmbeddedMdHelpDlg::clickLink(QTextBrowser *txt, const QString &linkText)
{
    QTextCursor cursor = txt->document()->find(linkText);
    if (cursor.isNull())
        return false;
    cursor.setPosition(cursor.selectionStart() + linkText.size() / 2);
    const QPoint pos = txt->cursorRect(cursor).center();
    if (txt->anchorAt(pos).isEmpty())
        return false;
    QTest::mouseClick(txt->viewport(), Qt::LeftButton, Qt::NoModifier, pos);
    return true;
}


// The page has been scrolled and the heading is its first visible line
bool TestQtNoidUiCommonEmbeddedMdHelpDlg::isAtTop(QTextBrowser *txt, const QString &heading)
{
    const QTextCursor cursor = txt->document()->find(heading);
    if (cursor.isNull() || txt->verticalScrollBar()->value() == 0)
        return false;
    const int y = txt->cursorRect(cursor).top();
    return y >= -5 && y < 40 && isLaidOut(txt);
}


// All the text is visible: a block without lines would be shown as an empty space
bool TestQtNoidUiCommonEmbeddedMdHelpDlg::isLaidOut(QTextBrowser *txt)
{
    for (QTextBlock block = txt->document()->begin(); block.isValid(); block = block.next()) {
        if (!block.text().isEmpty() && block.layout()->lineCount() == 0)
            return false;
    }
    return true;
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testWindowTitle()
{
    EmbeddedMdHelpDlg defaultTitle;
    QCOMPARE(defaultTitle.windowTitle(), "Help");
    QVERIFY(defaultTitle.setMdFile(m_guide));
    QCOMPARE(defaultTitle.windowTitle(), "Help");

    EmbeddedMdHelpDlg dlg("User Guide");
    QCOMPARE(dlg.windowTitle(), "User Guide");
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testLoadFromResources()
{
    EmbeddedMdHelpDlg dlg;
    QVERIFY(dlg.mdFile().isEmpty());
    QVERIFY(dlg.setMdFile(m_guide));
    QCOMPARE(dlg.mdFile(), m_guide);

    // The Markdown is rendered, not shown as it is
    QVERIFY(text(dlg).startsWith("Test Guide"));
    QCOMPARE(browser(dlg)->document()->begin().blockFormat().headingLevel(), 1);
    QVERIFY(text(dlg).contains(QString::fromUtf8("town")));
    QVERIFY(browser(dlg)->isReadOnly());
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testMissingFileKeepsPreviousContent()
{
    EmbeddedMdHelpDlg dlg;
    QVERIFY(!dlg.setMdFile(":/TestHelp/Missing.md"));
    QVERIFY(dlg.mdFile().isEmpty());

    QVERIFY(dlg.setMdFile(m_other));
    const QString before = text(dlg);
    QVERIFY(!dlg.setMdFile(":/TestHelp/Missing.md"));
    QCOMPARE(dlg.mdFile(), m_other);
    QCOMPARE(text(dlg), before);
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testLoadFromDisk()
{
    QDir dir(QDir::currentPath() + "/" + metaObject()->className() + "/" + __func__);
    dir.removeRecursively();
    QVERIFY(dir.mkpath(dir.absolutePath()));

    const QString path = dir.filePath("Draft.md");
    QVERIFY(QFile::copy(m_other, path));

    EmbeddedMdHelpDlg dlg;
    QVERIFY(dlg.setMdFile(path));
    QVERIFY(text(dlg).startsWith("Other page"));
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testRelativeImage()
{
    EmbeddedMdHelpDlg dlg;
    QVERIFY(dlg.setMdFile(m_guide));
    QTextBrowser *txt = browser(dlg);
    const QVariant image = txt->loadResource(QTextDocument::ImageResource, txt->source().resolved(QUrl("Image.png")));
    QCOMPARE(QImage::fromData(image.toByteArray()).size(), QSize(40, 20));
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testLinkToHeading()
{
    EmbeddedMdHelpDlg dlg;
    QVERIFY(dlg.setMdFile(m_guide));
    dlg.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dlg));

    QCOMPARE(browser(dlg)->verticalScrollBar()->value(), 0);
    QVERIFY(clickLink(browser(dlg), "Go to the section"));
    QVERIFY(isAtTop(browser(dlg), "My Section 2"));
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testLinkToOtherPage()
{
    EmbeddedMdHelpDlg dlg;
    QVERIFY(dlg.setMdFile(m_guide));
    dlg.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dlg));

    QVERIFY(clickLink(browser(dlg), "Go to the other page"));
    QVERIFY(text(dlg).startsWith("Other page"));
    QVERIFY(isLaidOut(browser(dlg)));
    QCOMPARE(dlg.mdFile(), m_guide);    // the file set by the application

    // The links to the headings work also in the pages opened by a link
    QVERIFY(clickLink(browser(dlg), "Back"));
    QVERIFY(text(dlg).startsWith("Test Guide"));
    QVERIFY(clickLink(browser(dlg), "Go to the section"));
    QVERIFY(isAtTop(browser(dlg), "My Section 2"));
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testLinkToHeadingOfOtherPage()
{
    EmbeddedMdHelpDlg dlg;
    QVERIFY(dlg.setMdFile(m_other));
    dlg.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dlg));

    QVERIFY(clickLink(browser(dlg), "Section of the guide"));
    QVERIFY(text(dlg).startsWith("Test Guide"));
    QVERIFY(isAtTop(browser(dlg), "My Section 2"));
}


void TestQtNoidUiCommonEmbeddedMdHelpDlg::testReuse()
{
    EmbeddedMdHelpDlg dlg;
    QVERIFY(dlg.setMdFile(m_guide));
    dlg.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dlg));
    QVERIFY(clickLink(browser(dlg), "Go to the other page"));

    // Back to the first file, after the user moved to another page
    QVERIFY(dlg.setMdFile(m_guide));
    QVERIFY(text(dlg).startsWith("Test Guide"));
    QVERIFY(clickLink(browser(dlg), "Go to the section"));
    QVERIFY(isAtTop(browser(dlg), "My Section 2"));

    QVERIFY(dlg.setMdFile(m_other));
    QCOMPARE(dlg.mdFile(), m_other);
    QVERIFY(text(dlg).startsWith("Other page"));
}


// The applications use this name to save the geometry of the dialog in appConfig
void TestQtNoidUiCommonEmbeddedMdHelpDlg::testConfigPageName()
{
    EmbeddedMdHelpDlg dlg;
    QCOMPARE(QtNoid::App::Core::groupNameFromObjectOrClass(&dlg), "QtNoidUiCommonEmbeddedMdHelpDlg");
}


QTEST_MAIN(TestQtNoidUiCommonEmbeddedMdHelpDlg)
#include "test_uicommon_embeddedmdhelpdlg.moc"
