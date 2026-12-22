#ifndef TESTDATACOLLECTIONS_H
#define TESTDATACOLLECTIONS_H

#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>

class QAction;
class QMenu;

class TestDataCollections : public QObject
{
    Q_OBJECT
public:
    explicit TestDataCollections(QAction* action, const QString& resourcePrefix, QObject* parent = nullptr);
    ~TestDataCollections() override;

    void setResourcePrefix(const QString& prefix);
    QString resourcePrefix() const;

    void refresh();

signals:
    void collectionSelected(const QString& resourcePrefix);

private:
    QStringList discoverCollections() const;
    void rebuildMenu();

    QString m_resourcePrefix;
    QPointer<QAction> m_action;
    QMenu* m_menu = nullptr;
};

#endif // TESTDATACOLLECTIONS_H
