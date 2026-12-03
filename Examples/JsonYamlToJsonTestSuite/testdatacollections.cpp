#include "testdatacollections.h"
#include <QAction>
#include <QMenu>
#include <QSet>
#include "QtNoidCommon/QtNoidCommon"

TestDataCollections::TestDataCollections(QObject* parent)
    : QObject(parent)
{
}

TestDataCollections::~TestDataCollections()
{
    delete m_menu;
}

void TestDataCollections::setAction(QAction* action)
{
    m_action = action;
    if (!m_action) {
        return;
    }
    if (!m_menu) {
        m_menu = new QMenu(m_action->text());
    }
    m_action->setMenu(m_menu);
    refresh();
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

    QtNoid::Common::File file;
    const QStringList allFiles = file.listPathRecursively(m_resourcePrefix);

    const QString base = m_resourcePrefix.endsWith('/') ? m_resourcePrefix : m_resourcePrefix + '/';
    QSet<QString> collections;

    for (const QString& filePath : allFiles) {
        if (!filePath.startsWith(base)) {
            continue;
        }
        QStringList parts = filePath.sliced(base.length()).split('/', Qt::SkipEmptyParts);
        if (parts.size() < 3) {
            // Not deep enough to have a "collection / test-case / file" shape
            continue;
        }
        parts.removeLast(); // file name
        parts.removeLast(); // leaf test-case folder
        collections.insert(parts.join('/'));
    }

    QStringList result(collections.begin(), collections.end());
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
