#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QLabel>
#include <QLocale>
#include <QRegularExpression>
#include <QProgressBar>
#include <QPushButton>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QtNoidUiCommon/QtNoidUiCommon>

using QtNoid::UiCommon::FileCopyProgressDlg;


class TestQtNoidUiCommonFileCopyProgressDlg : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void testCopyKeepsStructure();
    void testBaseFolderWithFinalSlash();
    void testCopyFromResources();
    void testEmptyList();
    void testExistingFileIsNotOverwritten();
    void testMissingFileDoesNotStopTheCopy();
    void testPermissions();
    void testPauseAndResume();
    void testCancelStopsTheCopy_data();
    void testCancelStopsTheCopy();
    void testCloseWhenFinishedAccepts_data();
    void testCloseWhenFinishedAccepts();
    void testReuse();
    void testStats();
    void testStatsWithoutCopiedFiles();
    void testStatsDoNotCountPauses();

private:
    QTemporaryDir *m_tmp = nullptr;
    QString src() const { return m_tmp->filePath("src"); }
    QString dst() const { return m_tmp->filePath("dst"); }

    static void write(const QString &path, const QByteArray &data);
    static QByteArray read(const QString &path);
    static void close(FileCopyProgressDlg &dlg, const QString &how);
    static QPushButton *pause(FileCopyProgressDlg &dlg) { return dlg.findChild<QPushButton*>("cmdPause"); }
    static QPushButton *cancel(FileCopyProgressDlg &dlg) { return dlg.findChild<QPushButton*>("cmdCancelClose"); }
    static QString stats(FileCopyProgressDlg &dlg) { return dlg.findChild<QLabel*>("lblStats")->text(); }
    static double seconds(FileCopyProgressDlg &dlg)
    {
        return QRegularExpression("^Time: ([\\d.]+) s").match(stats(dlg)).captured(1).toDouble();
    }
    static QString status(FileCopyProgressDlg &dlg) { return dlg.findChild<QLabel*>("lblStatus")->text(); }
};


void TestQtNoidUiCommonFileCopyProgressDlg::init()
{
    QLocale::setDefault(QLocale::c());
    m_tmp = new QTemporaryDir;
    QVERIFY(m_tmp->isValid());
    write(src() + "/a.txt", "A");
    write(src() + "/sub/b.txt", "B");
    write(src() + "/sub/deep/c.txt", "C");
}


void TestQtNoidUiCommonFileCopyProgressDlg::cleanup()
{
    delete m_tmp;
    m_tmp = nullptr;
}


void TestQtNoidUiCommonFileCopyProgressDlg::write(const QString &path, const QByteArray &data)
{
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(data);
}


QByteArray TestQtNoidUiCommonFileCopyProgressDlg::read(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray("<missing>");
}


void TestQtNoidUiCommonFileCopyProgressDlg::close(FileCopyProgressDlg &dlg, const QString &how)
{
    if (how == "button")
        cancel(dlg)->click();
    else if (how == "esc")
        QTest::keyClick(&dlg, Qt::Key_Escape);
    else
        dlg.close();
}


void TestQtNoidUiCommonFileCopyProgressDlg::testCopyKeepsStructure()
{
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {"a.txt", "sub/b.txt", "sub/deep/c.txt"}, dst());
    QCOMPARE(dlg.copiedCount(), 0);
    dlg.show();
    QTRY_COMPARE(cancel(dlg)->text(), "Close");

    QCOMPARE(dlg.copiedCount(), 3);
    QCOMPARE(dlg.errorCount(), 0);
    QCOMPARE(read(dst() + "/a.txt"), "A");
    QCOMPARE(read(dst() + "/sub/b.txt"), "B");
    QCOMPARE(read(dst() + "/sub/deep/c.txt"), "C");
    QCOMPARE(dlg.findChild<QProgressBar*>("progressBar")->value(), 3);
    QVERIFY(!pause(dlg)->isEnabled());
}


void TestQtNoidUiCommonFileCopyProgressDlg::testBaseFolderWithFinalSlash()
{
    FileCopyProgressDlg dlg;
    dlg.startCopy(src() + "/", {"sub/b.txt"}, dst() + "/");
    QTRY_COMPARE(dlg.copiedCount(), 1);
    QCOMPARE(read(dst() + "/sub/b.txt"), "B");
}


void TestQtNoidUiCommonFileCopyProgressDlg::testCopyFromResources()
{
    // A resource that is always available in Qt Widgets
    const QString base = ":/qt-project.org/styles/commonstyle/images";
    const QStringList files = QDir(base).entryList(QDir::Files);
    QVERIFY(!files.isEmpty());

    FileCopyProgressDlg dlg;
    dlg.startCopy(base, {files.first()}, dst());
    QTRY_COMPARE(dlg.copiedCount(), 1);
    QCOMPARE(read(dst() + "/" + files.first()), read(base + "/" + files.first()));
    QVERIFY(QFileInfo(dst() + "/" + files.first()).isWritable());
    QVERIFY(QFile::permissions(dst() + "/" + files.first()) & QFile::WriteOwner);
}


void TestQtNoidUiCommonFileCopyProgressDlg::testEmptyList()
{
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {}, dst());
    QCOMPARE(status(dlg), "No files to copy.");
    QCOMPARE(dlg.copiedCount(), 0);
    QCOMPARE(dlg.errorCount(), 0);
    dlg.show();
    cancel(dlg)->click();
    QCOMPARE(dlg.result(), int(QDialog::Accepted));
}


void TestQtNoidUiCommonFileCopyProgressDlg::testExistingFileIsNotOverwritten()
{
    write(dst() + "/a.txt", "old");
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {"a.txt", "sub/b.txt"}, dst());
    QTRY_COMPARE(dlg.copiedCount() + dlg.errorCount(), 2);
    QCOMPARE(dlg.errorCount(), 1);
    QCOMPARE(read(dst() + "/a.txt"), "old");
}


void TestQtNoidUiCommonFileCopyProgressDlg::testMissingFileDoesNotStopTheCopy()
{
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {"missing.txt", "a.txt"}, dst());
    QTRY_COMPARE(dlg.copiedCount(), 1);
    QCOMPARE(dlg.errorCount(), 1);
    QCOMPARE(status(dlg), "Done, with 1 error(s) out of 2 file(s).");
}


void TestQtNoidUiCommonFileCopyProgressDlg::testPermissions()
{
#ifdef Q_OS_WIN
    QSKIP("Unix permissions");
#endif
    QVERIFY(QFile::setPermissions(src() + "/a.txt", QFile::ReadOwner | QFile::ExeOwner | QFile::ReadGroup));
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {"a.txt"}, dst());
    QTRY_COMPARE(dlg.copiedCount(), 1);
    const auto permissions = QFile::permissions(dst() + "/a.txt");
    QVERIFY(permissions & QFile::WriteOwner);
    QVERIFY(permissions & QFile::ExeOwner);
    QVERIFY(permissions & QFile::ReadGroup);
}


void TestQtNoidUiCommonFileCopyProgressDlg::testPauseAndResume()
{
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {"a.txt", "sub/b.txt"}, dst());
    dlg.show();
    pause(dlg)->click();
    const int copied = dlg.copiedCount();
    QCOMPARE(pause(dlg)->text(), "Resume");
    QTest::qWait(50);
    QCOMPARE(dlg.copiedCount(), copied);

    pause(dlg)->click();
    QCOMPARE(pause(dlg)->text(), "Pause");
    QTRY_COMPARE(dlg.copiedCount(), 2);
}


void TestQtNoidUiCommonFileCopyProgressDlg::testCancelStopsTheCopy_data()
{
    QTest::addColumn<QString>("how");
    QTest::newRow("button") << "button";
    QTest::newRow("esc") << "esc";
    QTest::newRow("window") << "window";
}


void TestQtNoidUiCommonFileCopyProgressDlg::testCancelStopsTheCopy()
{
    QFETCH(QString, how);
    FileCopyProgressDlg dlg;
    QSignalSpy finished(&dlg, &QDialog::finished);
    dlg.show();
    dlg.startCopy(src(), {"a.txt", "sub/b.txt"}, dst());
    close(dlg, how);
    const int copied = dlg.copiedCount();
    QTest::qWait(50);

    QVERIFY(copied < 2);
    QCOMPARE(dlg.copiedCount(), copied);
    QVERIFY(!dlg.isVisible());
    QCOMPARE(finished.count(), 1);
    QCOMPARE(dlg.result(), int(QDialog::Rejected));
}


void TestQtNoidUiCommonFileCopyProgressDlg::testCloseWhenFinishedAccepts_data()
{
    testCancelStopsTheCopy_data();
}


void TestQtNoidUiCommonFileCopyProgressDlg::testCloseWhenFinishedAccepts()
{
    QFETCH(QString, how);
    FileCopyProgressDlg dlg;
    QSignalSpy finished(&dlg, &QDialog::finished);
    dlg.show();
    dlg.startCopy(src(), {"a.txt"}, dst());
    QTRY_COMPARE(dlg.copiedCount(), 1);
    close(dlg, how);

    QVERIFY(!dlg.isVisible());
    QCOMPARE(finished.count(), 1);
    QCOMPARE(dlg.result(), int(QDialog::Accepted));
}


void TestQtNoidUiCommonFileCopyProgressDlg::testReuse()
{
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {"a.txt", "missing.txt"}, dst());
    QTRY_COMPARE(dlg.copiedCount() + dlg.errorCount(), 2);

    dlg.startCopy(src(), {"sub/b.txt"}, dst());
    QCOMPARE(dlg.copiedCount(), 0);
    QCOMPARE(dlg.errorCount(), 0);
    QCOMPARE(cancel(dlg)->text(), "Cancel");
    QTRY_COMPARE(dlg.copiedCount(), 1);
}



void TestQtNoidUiCommonFileCopyProgressDlg::testStats()
{
    write(src() + "/big.bin", QByteArray(5000000, 'x'));
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {"a.txt", "big.bin"}, dst());
    QCOMPARE(stats(dlg), "Time: 0.0 s - 0.0 files/s - 0 bytes/s");
    dlg.show();
    QTRY_COMPARE(dlg.copiedCount(), 2);

    // bytes/s divided by files/s is the average size of the files: 2.5 MB
    const QRegularExpression re("^Time: [\\d.]+ s - ([\\d.]+) files/s - ([\\d.]+) (MB|GB)/s$");
    const auto match = re.match(stats(dlg));
    QVERIFY2(match.hasMatch(), qPrintable(stats(dlg)));
    const double bytes = match.captured(2).toDouble() * (match.captured(3) == "GB" ? 1e9 : 1e6);
    const double average = bytes / match.captured(1).toDouble();
    QVERIFY2(qAbs(average - 2.5e6) < 0.15e6, qPrintable(stats(dlg)));

    // The line is below the progress bar
    QVERIFY(dlg.findChild<QLabel*>("lblStats")->y() > dlg.findChild<QProgressBar*>("progressBar")->y());
}


void TestQtNoidUiCommonFileCopyProgressDlg::testStatsWithoutCopiedFiles()
{
    FileCopyProgressDlg dlg;
    dlg.startCopy(src(), {}, dst());
    QCOMPARE(stats(dlg), "Time: 0.0 s - 0.0 files/s - 0 bytes/s");

    dlg.startCopy(src(), {"missing.txt"}, dst());
    QTRY_COMPARE(dlg.errorCount(), 1);
    QVERIFY2(stats(dlg).endsWith(" - 0.0 files/s - 0 bytes/s"), qPrintable(stats(dlg)));
}


void TestQtNoidUiCommonFileCopyProgressDlg::testStatsDoNotCountPauses()
{
    // 1500 files, so that the copy is still running when it is paused
    QStringList files;
    for (int ii = 0; ii < 1500; ++ii) {
        files << QString("many/%1.txt").arg(ii);
        write(src() + "/" + files.last(), "x");
    }

    FileCopyProgressDlg dlg;
    QElapsedTimer total;
    total.start();
    dlg.startCopy(src(), files, dst());
    dlg.show();
    QTRY_VERIFY(dlg.copiedCount() > 0);
    pause(dlg)->click();
    QVERIFY(dlg.copiedCount() < files.size());

    const QString paused = stats(dlg);
    QTest::qWait(1000);
    QCOMPARE(stats(dlg), paused);

    pause(dlg)->click();
    QTRY_COMPARE_WITH_TIMEOUT(dlg.copiedCount(), int(files.size()), 30000);
    QVERIFY2(seconds(dlg) <= double(total.elapsed()) / 1000.0 - 1.0, qPrintable(stats(dlg)));
}


QTEST_MAIN(TestQtNoidUiCommonFileCopyProgressDlg)
#include "test_uicommon_filecopyprogressdlg.moc"
