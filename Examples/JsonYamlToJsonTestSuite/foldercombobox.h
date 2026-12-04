#ifndef FOLDERCOMBOBOX_H
#define FOLDERCOMBOBOX_H

#include <QComboBox>
#include <QDir>
#include <QMouseEvent>

class FolderComboBox : public QComboBox
{
    Q_OBJECT

public:
    /**
     * Custom validator: return true to accept the folder.
     * On rejection, fill *error with a message for the user (optional).
     * The path passed is already normalized and guaranteed to exist.
     */
    using Validator = std::function<bool(const QString &folder, QString *error)>;

    /**
     * Custom refiner: transforms the chosen path into the one actually used
     * (e.g. climb from a subfolder up to the collection root).
     * Runs BEFORE the validator. Return an empty string to reject the path.
     */
    using Refiner = std::function<QString(const QString &folder)>;

    /**
     * Confirm before discharging changes: called before opening the folder browser
     * Return true to procede and lose unsaved changes.
     */
    using ConfirmDiscardChanges = std::function<bool()>;


    explicit FolderComboBox(QWidget* parent = nullptr);

    QString tryToGetSubFolderOfAppFolder(const QString &subPath);
    QString tryToGetSubFolderOf(const QString &mainPath, const QString &subPath);
    QString tryToGetSubFolderOf(const QDir &mainDir, const QString &subPath);


    QString basePath() const;
    void setBasePath(const QString &newBasePath);

    void setValidator(Validator v) { m_validator = std::move(v); }
    void setRefiner(Refiner r) { m_refiner = std::move(r); }
    void setConfirmDiscardChanges(ConfirmDiscardChanges c) { m_confirmDiscardChanges = std::move(c); }

    QString absolutePath() const;
    void setPath(const QString &relPath);
    QString path() const;

    bool createNewFolder();

protected:
    bool event(QEvent* event) override;

    // QWidget interface
protected:
    virtual void contextMenuEvent(QContextMenuEvent* event) override;
    bool eventFilter(QObject *watched, QEvent *ev) override;

public slots:
    void selectFolder();

signals:
    void newFolderSelected(const QString& absoluteFolderPath);
    void doubleClicked();

private:
    bool m_ignoreNextMouseRelease = false;
    QDir m_baseAbsoluteDir;
    Validator m_validator;
    Refiner   m_refiner;
    ConfirmDiscardChanges m_confirmDiscardChanges;


};

#endif // FOLDERCOMBOBOX_H
