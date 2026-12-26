#include "QtNoidUiCommon/embeddedmdhelpdlg.h"
#include <QFile>
#include <QFileInfo>
#include <QTextBlock>
#include <QTextBrowser>
#include <QTextCursor>
#include <QTextDocument>
#include <QUrl>
#include <QVBoxLayout>

namespace QtNoid {
namespace UiCommon {


EmbeddedMdHelpDlg::EmbeddedMdHelpDlg(const QString &windowTitle, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(windowTitle);

    m_txtBrowser = new QTextBrowser(this);
    m_txtBrowser->setObjectName("txtBrowser");
    m_txtBrowser->setOpenExternalLinks(true);
    connect(m_txtBrowser, &QTextBrowser::sourceChanged, this, &EmbeddedMdHelpDlg::onSourceChanged);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_txtBrowser);

    resize(800, 600);
}


EmbeddedMdHelpDlg::~EmbeddedMdHelpDlg()
{
}


/**
 * @brief EmbeddedMdHelpDlg::setMdFile loads and shows the help file.
 * @param resourcePath: path in the resources, such as ":/Help/UserGuide.md"
 * @return false if the file cannot be read: the previous content is kept
 */
bool EmbeddedMdHelpDlg::setMdFile(const QString &resourcePath)
{
    // Sanity check on the file
    QFile file(resourcePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    file.close();

    m_mdFile = resourcePath;

    // With a source the browser resolves by itself the relative images and links
    QUrl url;
    if (resourcePath.startsWith(u':')) {
        url.setScheme("qrc");
        url.setPath(resourcePath.mid(1));
    } else {
        url = QUrl::fromLocalFile(QFileInfo(resourcePath).absoluteFilePath());
    }
    m_txtBrowser->setSource(url, QTextDocument::MarkdownResource);
    return true;
}


QString EmbeddedMdHelpDlg::mdFile() const
{
    return m_mdFile;
}


// Called after setMdFile() and after each link, also inside the same page: in both
// cases the browser loads the file again, and the new document has no anchors
void EmbeddedMdHelpDlg::onSourceChanged(const QUrl &url)
{
    addHeadingAnchors(m_txtBrowser->document());

    // The browser already tried to scroll, but the anchor did not exist yet
    // hasFragment means there is a #<AnchorName> after the URL
    if (url.hasFragment())
        m_txtBrowser->scrollToAnchor(url.fragment(QUrl::FullyDecoded));
}

// Create the anchor from the block text content
// GitHub-style anchor for a heading: "Single File test" -> "single-file-test"
QString EmbeddedMdHelpDlg::headingAnchor(const QString &heading)
{
    QString anchor;
    const QString normalized = heading.trimmed().toLower();
    for (const QChar c : normalized) {
        if (c.isLetterOrNumber() || c == u'-' || c == u'_')
            anchor += c;
        else if (c.isSpace()) {
            // Replace space with - (git-hub style)
            anchor += u'-';
        }
    }
    return anchor;
}


// Qt's markdown importer does not create anchors for headings:
// add them so that links like [text](#single-file-test) can scroll there
void EmbeddedMdHelpDlg::addHeadingAnchors(QTextDocument *document)
{
    // A single edit block updates the layout only once. With separate changes, in a
    // document already on the screen, some paragraphs are left without layout: blank.
    QTextCursor editBlock(document);
    editBlock.beginEditBlock();
    for (QTextBlock block = document->begin(); block.isValid(); block = block.next()) {
        if (block.blockFormat().headingLevel() == 0 || block.text().isEmpty()) {
            continue;  // This block is not a title
        }
        // It's a title, let's set an anchor
        QTextCursor cursor(block);
        cursor.movePosition(QTextCursor::EndOfBlock, QTextCursor::KeepAnchor);
        QTextCharFormat format;
        format.setAnchor(true);
        format.setAnchorNames({headingAnchor(block.text())});
        // This apply the anchor to the text block.
        cursor.mergeCharFormat(format);
    }
    editBlock.endEditBlock();
}


} // namespace UiCommon
} // namespace QtNoid
