#ifndef QTNOID_UICOMMON_EMBEDDEDMDHELPDLG_H
#define QTNOID_UICOMMON_EMBEDDEDMDHELPDLG_H

#include "global.h"
#include <QDialog>
#include <QString>

class QTextBrowser;
class QTextDocument;
class QUrl;

namespace QtNoid {
namespace UiCommon {

/**
 * @brief Dialog that shows a help file, written in Markdown and embedded in the
 * resources of the executable.
 *
 * Call setMdFile() with a resource path such as ":/Help/UserGuide.md", then
 * exec() or show(). The images are loaded from the folder of the help file. The
 * links can point to a heading, to another embedded .md file or to a web page,
 * which is opened in the system browser.
 */
class QTNOID_UICOMMON_EXPORT EmbeddedMdHelpDlg : public QDialog
{
    Q_OBJECT

public:
    explicit EmbeddedMdHelpDlg(const QString &windowTitle = tr("Help"), QWidget *parent = nullptr);
    ~EmbeddedMdHelpDlg() override;

    bool setMdFile(const QString &resourcePath);
    QString mdFile() const;

private slots:
    void onSourceChanged(const QUrl &url);

private:
    QString m_mdFile;
    QTextBrowser *m_txtBrowser = nullptr;

    static QString headingAnchor(const QString &heading);
    static void addHeadingAnchors(QTextDocument *document);
};

} // namespace UiCommon
} // namespace QtNoid

#endif // QTNOID_UICOMMON_EMBEDDEDMDHELPDLG_H
