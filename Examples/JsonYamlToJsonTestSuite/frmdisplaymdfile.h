#ifndef FRMDISPLAYMDFILE_H
#define FRMDISPLAYMDFILE_H

#include <QDialog>

class QTextDocument;

namespace Ui {
class frmDisplayMdFile;
}

// Read-only viewer for a Markdown file (from disk or from the resources).
// - relative images are loaded from the folder of the .md file
// - links to headings work: [text](#single-file-test)
// - external links are opened in the system browser
class frmDisplayMdFile : public QDialog
{
    Q_OBJECT

public:
    explicit frmDisplayMdFile(QWidget* parent = nullptr);
    ~frmDisplayMdFile();

    bool setMdFile(const QString& filePath);
    QString mdFile() const;

protected:
    void saveToAppConfig();
    void restoreFromAppConfig();

private:
    static QString headingAnchor(const QString& heading);
    static void addHeadingAnchors(QTextDocument* document);

    Ui::frmDisplayMdFile* ui;
    QString m_mdFile;
};

#endif // FRMDISPLAYMDFILE_H
