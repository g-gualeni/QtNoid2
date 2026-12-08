#include "frmdisplaymdfile.h"
#include "ui_frmdisplaymdfile.h"
#include <QFile>
#include <QFileInfo>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QtNoidApp/QtNoidApp>


frmDisplayMdFile::frmDisplayMdFile(QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::frmDisplayMdFile)
{
    ui->setupUi(this);
    ui->txtBrowser->setOpenExternalLinks(true);
    restoreFromAppConfig();
}

frmDisplayMdFile::~frmDisplayMdFile()
{
    saveToAppConfig();
    delete ui;
}

void frmDisplayMdFile::saveToAppConfig()
{
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    appConfig->saveValue("geometry", saveGeometry(), pageName);
}

void frmDisplayMdFile::restoreFromAppConfig()
{
    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(this);
    restoreGeometry(appConfig->restoreAsByteArray("geometry", saveGeometry(), pageName));
}

// Load and display the Markdown file. Returns false if the file cannot be read.
bool frmDisplayMdFile::setMdFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    m_mdFile = filePath;

    // Relative images in the .md (e.g. ![Image](SingleFile.png)) are loaded from here
    ui->txtBrowser->setSearchPaths({QFileInfo(filePath).absolutePath()});
    ui->txtBrowser->setMarkdown(QString::fromUtf8(file.readAll()));
    addHeadingAnchors(ui->txtBrowser->document());

    if (windowTitle().isEmpty()) {
        setWindowTitle(QFileInfo(filePath).fileName());
    }
    return true;
}

QString frmDisplayMdFile::mdFile() const
{
    return m_mdFile;
}

// GitHub-style anchor for a heading: "Single File test" -> "single-file-test"
QString frmDisplayMdFile::headingAnchor(const QString& heading)
{
    QString anchor;
    for (const QChar c : heading.trimmed().toLower()) {
        if (c.isLetterOrNumber() || c == u'-' || c == u'_')
            anchor += c;
        else if (c.isSpace())
            anchor += u'-';
    }
    return anchor;
}

// Qt's markdown importer does not create anchors for headings:
// add them so that links like [text](#single-file-test) can scroll there
void frmDisplayMdFile::addHeadingAnchors(QTextDocument* document)
{
    for (QTextBlock block = document->begin(); block.isValid(); block = block.next()) {
        if (block.blockFormat().headingLevel() == 0 || block.text().isEmpty())
            continue;
        QTextCursor cursor(block);
        cursor.movePosition(QTextCursor::EndOfBlock, QTextCursor::KeepAnchor);
        QTextCharFormat format;
        format.setAnchor(true);
        format.setAnchorNames({headingAnchor(block.text())});
        cursor.mergeCharFormat(format);
    }
}
