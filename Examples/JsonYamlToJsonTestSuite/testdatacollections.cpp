#include "testdatacollections.h"
#include <QAction>
#include <QDir>
#include <QMenu>
#include <QSet>
#include "QtNoidCommon/QtNoidCommon"

TestDataCollections::TestDataCollections(QAction* action, const QString& resourcePrefix, QObject* parent)
    : QObject(parent)
    , m_resourcePrefix(resourcePrefix)
    , m_action(action)
{
    if (!m_action) {
        return;
    }
    m_menu = new QMenu(m_action->text());
    m_action->setMenu(m_menu);
    refresh();
}

TestDataCollections::~TestDataCollections()
{
    delete m_menu;
}

void TestDataCollections::setResourcePrefix(const QString& prefix)
{
    m_resourcePrefix = prefix;
    refresh();
}

QString TestDataCollections::resourcePrefix() const
{
    return m_resourcePrefix;
}

void TestDataCollections::refresh()
{
    rebuildMenu();
}

QStringList TestDataCollections::discoverCollections() const
{
    if (m_resourcePrefix.isEmpty()) {
        return {};
    }
    const QString base = m_resourcePrefix.endsWith('/') ? m_resourcePrefix : m_resourcePrefix + '/';

    QStringList result = QDir(base).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    result.sort();
    return result;
}

void TestDataCollections::rebuildMenu()
{
    if (!m_menu) {
        return;
    }
    m_menu->clear();

    const QStringList collections = discoverCollections();
    if (collections.isEmpty()) {
        QAction* noneAction = m_menu->addAction(tr("No test data collections found"));
        noneAction->setEnabled(false);
        return;
    }

    const QString base = m_resourcePrefix.endsWith('/') ? m_resourcePrefix : m_resourcePrefix + '/';
    for (const QString& collection : collections) {
        QAction* action = m_menu->addAction(collection);
        const QString fullPrefix = base + collection + '/';
        connect(action, &QAction::triggered, this, [this, fullPrefix](){
            emit collectionSelected(fullPrefix);
        });
    }
}
