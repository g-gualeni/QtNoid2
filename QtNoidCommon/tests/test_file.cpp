#include <QTest>
#include <QCoreApplication>
#include <QtNoidCommon/QtNoidCommon>
#include <QImage>
#include <QPainter>
#include <QPdfWriter>

class TestQtNoidCommonFile : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    void testAutoNamingNextName_data();
    void testAutoNamingNextName();

    void testAutoNaming_data();
    void testAutoNaming();

    void testAutoNamingFileInfo_data();
    void testAutoNamingFileInfo();

    void testAutoNamingFileInfoOverloadKeepsOriginalDirectory();

    void testCompareIfEqual_data();
    void testCompareIfEqual();
    void testCompareIfEqualBothExistingAndEmptyShouldBeEqual();

    void testIsTextFileShouldBeTrue_data();
    void testIsTextFileShouldBeTrue();

    void testIsTextFile_ImagesShouldBeFalse_data();
    void testIsTextFile_ImagesShouldBeFalse();

    void testIsTextFile_PdfShouldBeFalse();

    void testIsTestFile_EmptyFileShouldBeFalse();

    void testSaveAsTextFile4String_data();
    void testSaveAsTextFile4String();


    void testSaveAsTextFile4StringList();

    void testSaveAsTextFileWithSubFolder();

    void testSaveAsTextFile_MkPathFailureReturnsEmptyString();

    void testResolveFilePath_data();
    void testResolveFilePath();

    void testResolveFilePath_EmptyFilePathReturnsEmptyString();
    void testResolveFilePath_EmptyBasePathStillReturnsAbsolutePath();
    void testResolveFilePath_filePathStartingWithSeparatorStillUsesBasePath();


    void testReadAsStringList();
    void testReadAsStringList_FileDoesNotExistReturnsEmptyList();
    void testReadAsStringList_WithBasePathAndSuffix();

    void testReadAsString();
    void testReadAsString_FileDoesNotExistReturnsEmptyString();
    void testReadAsString_EmptyFileReturnsEmptyString();
    void testReadAsString_WithBasePathAndSuffix();


    void testListPathRecursively_data();
    void testListPathRecursively();

    void testListPathRecursively_PathIsAFileInTheFolder();

    void testListPathRecursively_InvalidPath_data();
    void testListPathRecursively_InvalidPath();


    void testListPathRecursively_UsingFilters_data();
    void testListPathRecursively_UsingFilters();


    void testListSubPathRecursively_data();
    void testListSubPathRecursively();

    void testListSubPathRecursively_PathIsAFileInTheFolder();

    void testListSubPathRecursively_InvalidPath_data();
    void testListSubPathRecursively_InvalidPath();

    void testListSubPathRecursively_UsingFilters_data();
    void testListSubPathRecursively_UsingFilters();

    void testTryToGetSubFolderOf_data();
    void testTryToGetSubFolderOf();

    void testTryToGetSubFolderOf_QDirOverload();

    void testTryToGetSubFolderOfAppFolder();


private:
    QDir testDataDir(const QString& testMethod, const QString& dataTag = {}) const
    {
        QString dataPath = QDir::currentPath() +
                           QDir::separator() + metaObject()->className() +
                           QDir::separator() + testMethod;

        if (!dataTag.isEmpty()) {
            dataPath += QDir::separator() + dataTag;
        }

        return QDir(dataPath);
    }

    bool testDataDirInit(const QDir& dataDir, const QStringList& fileList) const
    {
        auto dir = dataDir;
        dir.removeRecursively();
        auto path = dataDir.absolutePath();
        dir.mkpath(path);

        if(!dir.exists()) {
            return false;
        }

        // Create files
        QFileInfo FI;
        for(const QString& fName : fileList){
            FI.setFile(dir, fName);
            dir.mkpath(FI.path());
            QFile f(FI.absoluteFilePath());
            if(f.open(QIODevice::WriteOnly | QIODevice::Text)) {
                f.write(QString(fName + " - test file").toLatin1());
                f.close();
            }
        }
        return true;
    }

    bool testDataFileInit(const QDir& dataDir, const QString& fileName, const QByteArray& data) const
    {
        QFileInfo FI(dataDir.absoluteFilePath(fileName));
        auto path = FI.absolutePath();
        dataDir.mkpath(path);
        if(!dataDir.exists(path)) {
            return false;
        }

        if(data.isEmpty())
            return true;

        QFile f(FI.absoluteFilePath());
        if(!f.open(QIODevice::WriteOnly | QIODevice::Text)){
            return false;
        }
        f.write(data);
        f.close();
        return true;
    }

};

using namespace QtNoid::Common;


void TestQtNoidCommonFile::initTestCase()
{}

void TestQtNoidCommonFile::cleanupTestCase()
{}

void TestQtNoidCommonFile::init()
{}

void TestQtNoidCommonFile::cleanup()
{}

void TestQtNoidCommonFile::testAutoNamingNextName_data()
{
    QTest::addColumn<QString>("currentName");
    QTest::addColumn<QString>("expected");
    QTest::newRow("file.tar.zip") << "file.tar.zip" << "file 001.tar.zip";
    QTest::newRow("file001Top.tar.zip") << "file001Top.tar.zip" << "file002Top.tar.zip";
    QTest::newRow("file") << "file.xyp" << "file 001.xyp";
    QTest::newRow("file00") << "file01.xyp" << "file02.xyp";
    QTest::newRow("file (1)") << "file (1).xyp" << "file (2).xyp";
    QTest::newRow("file-999") << "file-999.xyp" << "file-1000.xyp";
    QTest::newRow("file-999my") << "file-999my.xyp" << "file-1000my.xyp";
    QTest::newRow("Multiple000") << "file-01-007.xyp" << "file-01-008.xyp";
    QTest::newRow("MultipleEqual") << "file-01-01.xyp" << "file-01-02.xyp";
    QTest::newRow("File+Path") << "a/b\\c/file-01-01.xyp" << "a/b\\c/file-01-02.xyp";
    QTest::newRow("Full file path") << "C:/a/file-01-01.xyp" << "C:/a/file-01-02.xyp";
    QTest::newRow("Full Path no Counters") << "C:/a/file.xyp" << "C:/a/file 001.xyp";
    QTest::newRow("Full file path2") << "./a/file-01-01.xyp" << "./a/file-01-02.xyp";
    QTest::newRow("No Extension") << "ReadMe01" << "ReadMe02";
    // Regression test: with NO existing counter and NO extension, the
    // 'no counter, append 001' branch builds the name as "%1 001.%2"
    // with a literal dot before the (here empty) suffix placeholder,
    // producing a trailing dot ("README 001.") instead of the
    // extension-less "README 001".
    QTest::newRow("No Extension No Counter") << "README" << "README 001";
}

void TestQtNoidCommonFile::testAutoNamingNextName()
{
    QFETCH(QString, currentName);
    QFETCH(QString, expected);
    auto result = File::autoNamingNextName(currentName);
    QCOMPARE(result, expected);
}

void TestQtNoidCommonFile::testAutoNaming_data()
{
    QTest::addColumn<QStringList>("fileList");
    QTest::addColumn<QString>("newFile");
    QTest::addColumn<QString>("expected");

    // Set the test case
    QTest::newRow("Single File") << QStringList({}) << "saturn.txt" << "saturn.txt";
    QTest::newRow("Single With Index") << QStringList({}) << "mars123.txt" << "mars123.txt";
    QTest::newRow("Duplicated") << QStringList({"saturn.txt", "mars.txt"}) << "saturn.txt" << "saturn 001.txt";
    QTest::newRow("Duplicated With Index") << QStringList({"saturn_001.txt", "mars.txt"}) << "saturn_001.txt" << "saturn_002.txt";
    QTest::newRow("Duplicated Multiple") << QStringList({"saturn_001.txt","saturn_002.txt", "saturn_1001.txt"}) << "saturn_001.txt" << "saturn_003.txt";
}

void TestQtNoidCommonFile::testAutoNaming()
{
    QFETCH(QStringList, fileList);
    QFETCH(QString, newFile);
    QFETCH(QString, expected);

    // Init the file folder
    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    auto res = testDataDirInit(dir, fileList);
    QCOMPARE(res, true);

    auto result = File::autoNaming(dir.absoluteFilePath(newFile));

    QCOMPARE(result, dir.absoluteFilePath(expected));
}

void TestQtNoidCommonFile::testAutoNamingFileInfo_data()
{
    QTest::addColumn<QStringList>("fileList");
    QTest::addColumn<QString>("newFile");
    QTest::addColumn<QString>("expected");

    QTest::newRow("Single File") << QStringList({}) << "saturn.txt" << "saturn.txt";
    QTest::newRow("Single With Index") << QStringList({}) << "mars123.txt" << "mars123.txt";
    QTest::newRow("Duplicated") << QStringList({"saturn.txt", "mars.txt"}) << "saturn.txt" << "saturn 001.txt";
    QTest::newRow("Duplicated With Index") << QStringList({"saturn_001.txt", "mars.txt"}) << "saturn_001.txt" << "saturn_002.txt";
    QTest::newRow("Duplicated Multiple") << QStringList({"saturn_001.txt","saturn_002.txt", "saturn_1001.txt"}) << "saturn_001.txt" << "saturn_003.txt";
    QTest::newRow("Duplicated Multiple NoNumber") << QStringList({"saturn.txt",
                                                                  "saturn 001.txt",
                                                                  "saturn 002.txt",
                                                                  "saturn 1001.txt"}) << "saturn.txt" << "saturn 003.txt";
}

void TestQtNoidCommonFile::testAutoNamingFileInfo()
{
    QFETCH(QStringList, fileList);
    QFETCH(QString, newFile);
    QFETCH(QString, expected);

    // Init the file folder
    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    auto res = testDataDirInit(dir, fileList);
    QCOMPARE(res, true);

    auto result = File::autoNaming(dir.absoluteFilePath(newFile));

    QCOMPARE(result, dir.absoluteFilePath(expected));
}


void TestQtNoidCommonFile::testAutoNamingFileInfoOverloadKeepsOriginalDirectory()
{
    QDir dir = testDataDir(__func__);
    QStringList fileList({"saturn 1.txt", "saturn 2.txt"});
    auto res = testDataDirInit(dir, fileList);
    QCOMPARE(res, true);

    QFileInfo input(dir.absoluteFilePath("saturn 1.txt"));
    QVERIFY(input.exists());

    QFileInfo result = File::autoNaming(input);

    // The new name must still live in the SAME folder as the original file.
    QCOMPARE(result.fileName(), QString("saturn 3.txt"));
    QCOMPARE(result.absolutePath(), dir.absolutePath());
    QCOMPARE(result.absoluteFilePath(), dir.absoluteFilePath("saturn 3.txt"));
}

void TestQtNoidCommonFile::testCompareIfEqual_data()
{
    QTest::addColumn<QStringList>("fileList");
    QTest::addColumn<bool>("expected");

    QTest::newRow("BothNonExisting"  ) << QStringList({"",""}) << true;
    QTest::newRow("FirstNonExisting"  ) << QStringList({"","SECOND"}) << false;
    QTest::newRow("LastNonExisting"  ) << QStringList({"FIRST",""}) << false;
    QTest::newRow("EqualBut+space"   ) << QStringList({"AA_AAA","AA_AAA "}) << false;
    QTest::newRow("ExpectIsEqual"    ) << QStringList({"AAAAA","AAAAA"}) << true;
    QTest::newRow("ExpectIsDifferent") << QStringList({"AAAAA","BBBBB"}) << false;
}

void TestQtNoidCommonFile::testCompareIfEqual()
{
    QFETCH(QStringList, fileList);
    QFETCH(bool, expected);

    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    dir.removeRecursively();

    auto path1 = "path1.txt";
    auto path2 = "path2.txt";
    auto res = testDataFileInit(dir, path1, fileList.first().toLatin1());
    QCOMPARE(res, true);
    res = testDataFileInit(dir, path2, fileList.last().toLatin1());
    QCOMPARE(res, true);

    res = File::compareIfEqual(dir.absoluteFilePath(path1), dir.absoluteFilePath(path2));
    QCOMPARE(res, expected);
}

void TestQtNoidCommonFile::testCompareIfEqualBothExistingAndEmptyShouldBeEqual()
{
    // testDataFileInit() treats an empty QByteArray as "do not create this
    // file at all" (that's how testCompareIfEqual_data's *NonExisting rows
    // get a genuinely missing file), so it cannot express "the file exists
    // on disk but is zero bytes long". This case needs the files created
    // directly, bypassing that helper.
    QDir dir = testDataDir(__func__);
    dir.removeRecursively();
    QVERIFY(dir.mkpath(dir.absolutePath()));

    auto path1 = "empty1.txt";
    auto path2 = "empty2.txt";

    QFile f1(dir.absoluteFilePath(path1));
    QVERIFY(f1.open(QIODevice::WriteOnly));
    f1.close();

    QFile f2(dir.absoluteFilePath(path2));
    QVERIFY(f2.open(QIODevice::WriteOnly));
    f2.close();

    // Both files genuinely exist on disk, both are 0 bytes: they must be
    // considered equal, since neither has any content to differ on.
    QCOMPARE(QFileInfo(f1).exists(), true);
    QCOMPARE(f1.size(), qint64(0));
    QCOMPARE(QFileInfo(f2).exists(), true);
    QCOMPARE(f2.size(), qint64(0));

    bool res = File::compareIfEqual(dir.absoluteFilePath(path1), dir.absoluteFilePath(path2));
    QCOMPARE(res, true);
}

void TestQtNoidCommonFile::testIsTextFileShouldBeTrue_data()
{
    QTest::addColumn<bool>("enableBom");
    QTest::addColumn<QStringConverter::Encoding>("codec");
    //     enum Encoding {
    //         Utf8,
    // #ifndef QT_BOOTSTRAPPED
    //         Utf16,
    //         Utf16LE,
    //         Utf16BE,
    //         Utf32,
    //         Utf32LE,
    //         Utf32BE,
    // #endif
    //         Latin1,
    //         System,

    // These test cases are not significant since a correct decoding is not possible
    // QTest::newRow("NoBom-Utf16"     ) << false << QStringConverter::Utf16;
    // QTest::newRow("NoBom-Utf16LE"   ) << false << QStringConverter::Utf16LE;
    // QTest::newRow("NoBom-Utf16BE"   ) << false << QStringConverter::Utf16BE;
    // QTest::newRow("NoBom-Utf32"     ) << false << QStringConverter::Utf32;
    // QTest::newRow("NoBom-Utf32LE"   ) << false << QStringConverter::Utf32LE;
    // QTest::newRow("NoBom-Utf32BE"   ) << false << QStringConverter::Utf32BE;

    QTest::newRow("NoBom-Utf8"      ) << false << QStringConverter::Utf8;
    QTest::newRow("NoBom-Latin1"    ) << false << QStringConverter::Latin1;
    QTest::newRow("NoBom-System"    ) << false << QStringConverter::System;

    QTest::newRow("Bom-Utf8"      ) << true << QStringConverter::Utf8;
    QTest::newRow("Bom-Utf16"     ) << true << QStringConverter::Utf16;
    QTest::newRow("Bom-Utf16LE"   ) << true << QStringConverter::Utf16LE;
    QTest::newRow("Bom-Utf16BE"   ) << true << QStringConverter::Utf16BE;
    QTest::newRow("Bom-Utf32"     ) << true << QStringConverter::Utf32;
    QTest::newRow("Bom-Utf32LE"   ) << true << QStringConverter::Utf32LE;
    QTest::newRow("Bom-Utf32BE"   ) << true << QStringConverter::Utf32BE;
    QTest::newRow("Bom-Latin1"    ) << true << QStringConverter::Latin1;
    QTest::newRow("Bom-System"    ) << true << QStringConverter::System;

}


void TestQtNoidCommonFile::testIsTextFileShouldBeTrue()
{
    QFETCH(bool, enableBom);
    QFETCH(QStringConverter::Encoding, codec);

    QDir dir = testDataDir(__func__);
    // dir.removeRecursively();
    QCOMPARE(dir.mkpath(dir.absolutePath()), true);
    auto path = dir.absoluteFilePath( QTest::currentDataTag() + QString(".txt"));
    auto file = QFile(path);

    QCOMPARE(file.open(QIODevice::WriteOnly | QIODevice::Text), true);

    QTextStream out(&file);
    out.setGenerateByteOrderMark(enableBom);
    out.setEncoding(codec);
    out << "pippoàé pippoàéñ 🚀"<< Qt::endl;
    out << "Testo con BOM UTF-8" << Qt::endl;
    out << "Caratteri speciali: àèìòù 🚀" << Qt::endl;
    QString goodLuck = "祝你好运";
    out << goodLuck << Qt::endl;

    QCOMPARE(File::isTextFile(path), true);
}

void TestQtNoidCommonFile::testIsTextFile_ImagesShouldBeFalse_data()
{
    QTest::addColumn<QString>("format");

    QTest::newRow("Image BMP"    ) << ".BMP" ;
    QTest::newRow("Image PNG"    ) << ".PNG" ;
    QTest::newRow("Image JPG"    ) << ".JPG" ;
    QTest::newRow("Image TIF"    ) << ".TIF" ;
}

void TestQtNoidCommonFile::testIsTextFile_ImagesShouldBeFalse()
{
    QFETCH(QString, format);

    QDir dir = testDataDir(__func__);
    QCOMPARE(dir.mkpath(dir.absolutePath()), true);

    auto path = dir.absoluteFilePath( QTest::currentDataTag() + format);

    QSize size(640,480);
    QRect rect({0,0}, size);
    QPixmap pixmap(size);
    QPainter painter(&pixmap);
    QLinearGradient gradient(rect.topLeft(), rect.bottomRight());
    gradient.setColorAt(0, Qt::green);
    gradient.setColorAt(1, Qt::darkGreen);
    painter.fillRect(rect, gradient);
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 30, 900, true));
    painter.drawText(10, 50, "Sample Image Qt");

    painter.setPen(QPen(Qt::red, 3));
    painter.drawEllipse(rect.center(), 50, 50);
    QRect redRect(0,0, 200, 150);
    redRect.moveCenter(rect.center());
    painter.drawRect(redRect);

    // QImage::save() - guess the encoding using the file suffix
    QCOMPARE(pixmap.save(path), true);

    QCOMPARE(File::isTextFile(path), false);
}

void TestQtNoidCommonFile::testIsTextFile_PdfShouldBeFalse()
{
    QDir dir = testDataDir(__func__);
    QCOMPARE(dir.mkpath(dir.absolutePath()), true);
    auto path = dir.absoluteFilePath("PdfShouldBeFalse.pdf");

    QPdfWriter writer(path);
    writer.setPageSize(QPageSize::A4);
    writer.setResolution(300);
    writer.setTitle("PDF Test document");
    writer.setCreator("QtNoid::Common::File -> TestFile");
    QPainter painter(&writer);
    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(100, 200, "automated test report");
    painter.end();

    QCOMPARE(File::isTextFile(path), false);
}

void TestQtNoidCommonFile::testIsTestFile_EmptyFileShouldBeFalse()
{
    QDir dir = testDataDir(__func__);
    QCOMPARE(dir.mkpath(dir.absolutePath()), true);
    auto path = dir.absoluteFilePath("EmptyShouldBeFalse.txt");

    auto file = QFile(path);

    QCOMPARE(file.open(QIODevice::WriteOnly | QIODevice::Text), true);
    file.close();

    QCOMPARE(File::isTextFile(path), false);
}

void TestQtNoidCommonFile::testSaveAsTextFile4String_data()
{
    QTest::addColumn<QString>("filePath");
    QTest::addColumn<QString>("fileSuffix");
    QTest::addColumn<QString>("expectedFileName");

    // All the fileSuffix transformation edge cases (empty/dot/no-dot/padding)
    // are covered directly by TestQtNoidCommonFile::testResolveFilePath.
    // These two rows are just a smoke test that saveAsTextFile() still forwards
    // fileSuffix correctly and actually writes the content to the resolved path.
    QTest::newRow("DefaultSuffix" ) << "TxtFile.txt" << "*" << "TxtFile.txt";
    QTest::newRow("SuffixOverride") << "TxtFileSuffix.ini" << "txt" << "TxtFileSuffix.txt";
}

void TestQtNoidCommonFile::testSaveAsTextFile4String()
{
    QFETCH(QString, filePath);
    QFETCH(QString, fileSuffix);
    QFETCH(QString, expectedFileName);

    QDir dir = testDataDir(__func__);
    QString data = "AA BB CC";
    auto resPath = File::saveAsTextFile(data, filePath, dir.absolutePath(), fileSuffix);

    QFileInfo fileInfo(resPath);
    auto out = fileInfo.fileName();

    QCOMPARE(out, expectedFileName);

    // Check there is the file
    QCOMPARE(fileInfo.exists(), true);

    // Check the file content is the same
    QFile f(resPath);
    QCOMPARE(f.open(QIODevice::ReadOnly | QIODevice::Text), true);
    QTextStream stream(&f);
    auto outText = f.readAll();
    QCOMPARE(outText, data);
}

void TestQtNoidCommonFile::testSaveAsTextFile4StringList()
{
    // The fileSuffix transformation itself is covered by
    // TestQtNoidCommonFile::testResolveFilePath; this only checks
    // that the joined QStringList content is actually written out.
    QString filePath = "TxtFile.txt";
    QString fileSuffix = "*";
    QString expectedFileName = "TxtFile.txt";

    QDir dir = testDataDir(__func__);
    QStringList data = {"AA BB CC", "KK"};
    auto resPath = File::saveAsTextFile(data, filePath, dir.absolutePath(), fileSuffix);

    QFileInfo fileInfo(resPath);
    auto out = fileInfo.fileName();

    QCOMPARE(out, expectedFileName);

    // Check there is the file
    QCOMPARE(fileInfo.exists(), true);

    // Check the file content is the same
    QFile f(resPath);
    QCOMPARE(f.open(QIODevice::ReadOnly | QIODevice::Text), true);
    QTextStream stream(&f);
    QStringList outText;
    outText << f.readLine().replace("\n", "");
    outText << f.readLine();

    QCOMPARE(outText, data);
}

void TestQtNoidCommonFile::testSaveAsTextFileWithSubFolder()
{
    // The fileSuffix transform is covered directly by
    // TestQtNoidCommonFile::testResolveFilePath. Creating the missing
    // subfolder is saveAsTextFile()'s own job (resolveFilePath() itself has
    // no side effects); this checks that it still happens, and that the
    // file is written correctly when the resolved destination is inside one.
    QString filePath = "a/TxtFileWithSubFolder";
    QString fileSuffix = "";
    QString expectedRelativePath = "a/TxtFileWithSubFolder";

    QDir dir = testDataDir(__func__);
    QStringList data = {"AA BB CC", "KK"};
    auto resPath = File::saveAsTextFile(data, filePath, dir.absolutePath(), fileSuffix);

    auto relPath = dir.relativeFilePath(resPath);
    QCOMPARE(relPath, expectedRelativePath);
}

void TestQtNoidCommonFile::testSaveAsTextFile_MkPathFailureReturnsEmptyString()
{
    QDir dir = testDataDir(__func__);
    dir.removeRecursively();
    QVERIFY(dir.mkpath(dir.absolutePath()));

    // Create a plain file where saveAsTextFile() will then try to create a
    // sub-folder: mkpath() can't descend into a path component that is a
    // file, not a folder.
    QString blockerPath = dir.absoluteFilePath("blocker");
    QFile blocker(blockerPath);
    QVERIFY(blocker.open(QIODevice::WriteOnly));
    blocker.close();

    QString data = "AA BB CC";
    QString result = File::saveAsTextFile(data, "blocker/sub/file.txt", dir.absolutePath(), "*");

    QCOMPARE(result, QString());
}

void TestQtNoidCommonFile::testResolveFilePath_data()
{
    QTest::addColumn<QString>("filePath");
    QTest::addColumn<QString>("fileSuffix");
    QTest::addColumn<QString>("expectedFileName");

    QTest::newRow("NoSuffixChange"        ) << "TxtFile" << "*" << "TxtFile";
    QTest::newRow("RemoveSuffix"          ) << "TxtFileRemoveSuffix.abc" << "" << "TxtFileRemoveSuffix";
    QTest::newRow("AddSuffixNoDot"        ) << "TxtFileSuffix.ini" << "txt" << "TxtFileSuffix.txt";
    QTest::newRow("AddSuffixWithDot"      ) << "TxtFileDotSuffix.ini" << ".txt" << "TxtFileDotSuffix.txt";
    QTest::newRow("DoubleExtensionSuffix" ) << "TxtFileDotSuffix.tar.ini" << ".txt" << "TxtFileDotSuffix.tar.txt";
    QTest::newRow("SuffixWithLeadingSpace") << "TxtFile+BadSuffix" << " .txt" << "TxtFile+BadSuffix.txt";
    QTest::newRow("SuffixNoDotWithSpace"  ) << "TxtFile+BadSuffix2" << " txt" << "TxtFile+BadSuffix2.txt";
}

void TestQtNoidCommonFile::testResolveFilePath()
{
    QFETCH(QString, filePath);
    QFETCH(QString, fileSuffix);
    QFETCH(QString, expectedFileName);

    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    dir.removeRecursively();

    QString result = File::resolveFilePath(filePath, dir.absolutePath(), fileSuffix);

    QVERIFY2(!result.isEmpty(), "resolveFilePath should not fail on a valid request");
    QCOMPARE(QFileInfo(result).fileName(), expectedFileName);

    // Unlike the old resolveAndPrepareFilePath(), resolveFilePath() has no
    // side effects: it must NOT create the destination folder. This is what
    // makes it safe to share with the read side (readAsString/readAsStringList).
    QVERIFY2(!QFileInfo(result).absoluteDir().exists(), "resolveFilePath must not create the destination folder");

    // The result must always be usable as-is, regardless of basePath/fileSuffix.
    QVERIFY2(QFileInfo(result).isAbsolute(), "resolveFilePath must always return an absolute path");
}

void TestQtNoidCommonFile::testResolveFilePath_EmptyFilePathReturnsEmptyString()
{
    QCOMPARE(File::resolveFilePath(QString(), QString(), QString()), QString());
    QCOMPARE(File::resolveFilePath(QString(), testDataDir(__func__).absolutePath(), "*"), QString());
}

void TestQtNoidCommonFile::testResolveFilePath_EmptyBasePathStillReturnsAbsolutePath()
{
    // Regression test: with an empty basePath and the "*" suffix sentinel -
    // the combination saveAsTextFile()/readAsString() themselves default to -
    // the result must still be an absolute path, not whatever (possibly
    // relative) filePath was passed in.
    QString fileName = QString(__func__) + ".txt";

    QString result = File::resolveFilePath(fileName, QString(), "*");

    QVERIFY2(!result.isEmpty(), "Should succeed for a valid relative fileName");
    QVERIFY2(QFileInfo(result).isAbsolute(),
              "Result must be absolute even when basePath is empty and fileSuffix is \"*\"");
    QCOMPARE(QFileInfo(result).fileName(), fileName);
}

void TestQtNoidCommonFile::testResolveFilePath_filePathStartingWithSeparatorStillUsesBasePath()
{
    // Regression test for the QDir::filePath()/absoluteFilePath() pitfall:
    // on Linux/macOS, any string starting with '/' is considered an
    // absolute path, so QDir(basePath).filePath(filePath) would silently
    // discard basePath entirely and return filePath unchanged. On Windows
    // the same filePath is NOT absolute (no drive letter), so the bug was
    // invisible there. resolveFilePath() must always honor basePath,
    // regardless of what filePath looks like.
    QDir dir = testDataDir(__func__);
    dir.removeRecursively();

    QString result = File::resolveFilePath("/sub/file.txt", dir.absolutePath(), "*");

    QVERIFY2(!result.isEmpty(), "resolveFilePath should not fail on a valid request");
    QVERIFY2(result.startsWith(dir.absolutePath()),
             "basePath must not be discarded even when filePath starts with '/'");
    QCOMPARE(QFileInfo(result).fileName(), QString("file.txt"));
}

void TestQtNoidCommonFile::testReadAsStringList()
{
    QDir dir = testDataDir(__func__);
    dir.mkpath(dir.absolutePath());

    auto path = dir.absoluteFilePath("readAsStringList.txt");

    QFile f(path);
    QCOMPARE(f.open(QIODevice::WriteOnly | QIODevice::Text), true);
    QTextStream stream(&f);
    QStringList data = {"AA BB CC", "KK"};
    stream << data.join("\n");
    f.close();

    bool ok = false;
    QString resultingFullPath;
    auto out = File::readAsStringList(path, {}, "*", &ok, &resultingFullPath);

    QCOMPARE(out, data);
    QCOMPARE(ok, true);
    QCOMPARE(resultingFullPath, path);
}

void TestQtNoidCommonFile::testReadAsStringList_FileDoesNotExistReturnsEmptyList()
{
    QDir dir = testDataDir(__func__);
    dir.mkpath(dir.absolutePath());

    auto path = dir.absoluteFilePath("thisFileDoesNotExist.txt");

    bool ok = true; // deliberately seeded wrong, to prove readAsStringList() resets it
    QString resultingFullPath;
    QCOMPARE(File::readAsStringList(path, {}, "*", &ok, &resultingFullPath), QStringList());
    QCOMPARE(ok, false);
    QCOMPARE(resultingFullPath, path);
}

void TestQtNoidCommonFile::testReadAsStringList_WithBasePathAndSuffix()
{
    // basePath/fileSuffix resolution is covered directly by
    // TestQtNoidCommonFile::testResolveFilePath; this only checks
    // that readAsStringList() can read back what saveAsTextFile() wrote,
    // using the very same basePath/fileSuffix arguments.
    QDir dir = testDataDir(__func__);

    QString filePath = "a/roundTrip";
    QString fileSuffix = ".cfg";
    QStringList data = {"line one", "line two"};

    auto savedPath = File::saveAsTextFile(data, filePath, dir.absolutePath(), fileSuffix);
    QVERIFY(!savedPath.isEmpty());

    bool ok = false;
    QString resultingFullPath;
    auto out = File::readAsStringList(filePath, dir.absolutePath(), fileSuffix, &ok, &resultingFullPath);

    QCOMPARE(ok, true);
    QCOMPARE(out, data);
    QCOMPARE(resultingFullPath, savedPath);
}

void TestQtNoidCommonFile::testReadAsString()
{
    QDir dir = testDataDir(__func__);
    dir.mkpath(dir.absolutePath());

    auto path = dir.absoluteFilePath("readAsString.txt");

    QFile f(path);
    QCOMPARE(f.open(QIODevice::WriteOnly | QIODevice::Text), true);
    QTextStream stream(&f);
    QString data = "AA BB CC\nKK\n\n";
    stream << data;
    f.close();

    bool ok = false;
    QString resultingFullPath;
    auto out = File::readAsString(path, {}, "*", &ok, &resultingFullPath);
    QCOMPARE(out.length(), data.length());
    QCOMPARE(out, data);
    QCOMPARE(ok, true);
    QCOMPARE(resultingFullPath, path);

    qDebug() << out;
}

void TestQtNoidCommonFile::testReadAsString_FileDoesNotExistReturnsEmptyString()
{
    QDir dir = testDataDir(__func__);
    dir.mkpath(dir.absolutePath());

    auto path = dir.absoluteFilePath("thisFileDoesNotExist.txt");

    bool ok = true; // deliberately seeded wrong, to prove readAsString() resets it
    QString resultingFullPath;
    QCOMPARE(File::readAsString(path, {}, "*", &ok, &resultingFullPath), QString());
    QCOMPARE(ok, false);
    QCOMPARE(resultingFullPath, path);
}

void TestQtNoidCommonFile::testReadAsString_EmptyFileReturnsEmptyString()
{
    QDir dir = testDataDir(__func__);
    dir.mkpath(dir.absolutePath());

    auto path = dir.absoluteFilePath("emptyFile.txt");

    QFile f(path);
    QCOMPARE(f.open(QIODevice::WriteOnly | QIODevice::Text), true);
    f.close();

    // The plain return value is still ambiguous (empty string either way),
    // but the optional "ok" out-parameter tells the two cases apart: false
    // when the file can't be found/opened, true for a genuinely empty file -
    // see testReadAsString_FileDoesNotExistReturnsEmptyString().
    bool ok = false;
    QString resultingFullPath;
    QCOMPARE(File::readAsString(path, {}, "*", &ok, &resultingFullPath), QString());
    QCOMPARE(ok, true);
    QCOMPARE(resultingFullPath, path);
}

void TestQtNoidCommonFile::testReadAsString_WithBasePathAndSuffix()
{
    // basePath/fileSuffix resolution is covered directly by
    // TestQtNoidCommonFile::testResolveFilePath; this only checks
    // that readAsString() can read back what saveAsTextFile() wrote, using
    // the very same basePath/fileSuffix arguments.
    QDir dir = testDataDir(__func__);

    QString filePath = "a/roundTrip";
    QString fileSuffix = ".cfg";
    QString data = "round trip content";

    auto savedPath = File::saveAsTextFile(data, filePath, dir.absolutePath(), fileSuffix);
    QVERIFY(!savedPath.isEmpty());

    bool ok = false;
    QString resultingFullPath;
    auto out = File::readAsString(filePath, dir.absolutePath(), fileSuffix, &ok, &resultingFullPath);

    QCOMPARE(ok, true);
    QCOMPARE(out, data);
    QCOMPARE(resultingFullPath, savedPath);
}

void TestQtNoidCommonFile::testListPathRecursively_data()
{
    QTest::addColumn<QStringList>("fileList");

    QTest::newRow("EmptyFolder"         ) << QStringList();
    QTest::newRow("SingleFile"          ) << QStringList({"lst.txt"});
    QTest::newRow("MultipleFilea"       ) << QStringList({"lst1.txt", "lst2.txt"});
    QTest::newRow("NestedDirectories"   ) << QStringList({"lst1.txt", "lst2.txt",
                                                          "a/lst1.txt", "a/lst2.txt"});
}

void TestQtNoidCommonFile::testListPathRecursively()
{
    QFETCH(QStringList, fileList);

    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    auto res = testDataDirInit(dir, fileList);
    QCOMPARE(res, true);

    QStringList expected;
    for(const auto& item : std::as_const(fileList)) {
        expected << dir.absoluteFilePath(item);
    }
    expected.sort();

    auto resList = File::listPathRecursively(dir.absolutePath());
    resList.sort();
    QCOMPARE(resList, expected);
}

void TestQtNoidCommonFile::testListPathRecursively_PathIsAFileInTheFolder()
{
    QStringList fileList({"a.txt, b.txt"});

    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    auto res = testDataDirInit(dir, fileList);
    QCOMPARE(res, true);

    QStringList expected;
    for(const auto& item : std::as_const(fileList)) {
        expected << dir.absoluteFilePath(item);
    }
    expected.sort();
    auto resList = File::listPathRecursively(expected.first());
    resList.sort();

    QCOMPARE(resList, expected);
}

void TestQtNoidCommonFile::testListPathRecursively_InvalidPath_data()
{
    QTest::addColumn<QString>("path");

    QTest::addRow("Empty Path") << QString();
    QTest::addRow("Crazy Path") << "./asqwetqxcxz";
}

void TestQtNoidCommonFile::testListPathRecursively_InvalidPath()
{
    QFETCH(QString, path);

    // Invalid path should give an empty list
    auto resList = File::listPathRecursively(path);

    QCOMPARE(resList, {});
}

void TestQtNoidCommonFile::testListPathRecursively_UsingFilters_data()
{
    QTest::addColumn<QStringList>("goodList");
    QTest::addColumn<QStringList>("badList");
    QTest::addColumn<QStringList>("filters");

    QTest::newRow("EmptyFolders+Filter" ) << QStringList() << QStringList() << QStringList("ini");
    QTest::newRow("SingleFile+Filter"   ) << QStringList({"lst.txt"}) << QStringList() << QStringList(".txt");
    QTest::newRow("MultipleFiles+Filter") << QStringList({"lst1.txt", "lst2.txt"})<< QStringList() << QStringList(".txt");
    QTest::newRow("NestedDirs+Filters"  ) << QStringList({"lst1.txt", "lst2.txt", "a/lst1.txt", "a/lst2.txt"})
                                        << QStringList({"lst1.ini", "lst2.ini", "a/lst1.ini", "a/lst2.ini"}) << QStringList("TXT");
}

void TestQtNoidCommonFile::testListPathRecursively_UsingFilters()
{
    QFETCH(QStringList, goodList);
    QFETCH(QStringList, badList);
    QFETCH(QStringList, filters);

    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    auto res = testDataDirInit(dir, goodList+badList);
    QCOMPARE(res, true);

    QStringList expectedGood;
    for(const auto& item : std::as_const(goodList)) {
        expectedGood << dir.absoluteFilePath(item);
    }
    expectedGood.sort();

    auto resGood = File::listPathRecursively(dir.absolutePath(), filters);
    resGood.sort();
    QCOMPARE(resGood, expectedGood);
}

void TestQtNoidCommonFile::testListSubPathRecursively_data()
{
    QTest::addColumn<QStringList>("fileList");

    QTest::newRow("EmptyFolder"         ) << QStringList();
    QTest::newRow("SingleFile"          ) << QStringList({"lst.txt"});
    QTest::newRow("MultipleFiles"       ) << QStringList({"lst1.txt", "lst2.txt"});
    QTest::newRow("NestedDirectories"   ) << QStringList({"lst1.txt", "lst2.txt",
                                                          "a/lst1.txt", "a/lst2.txt"});
}

void TestQtNoidCommonFile::testListSubPathRecursively()
{
    QFETCH(QStringList, fileList);

    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    auto res = testDataDirInit(dir, fileList);
    QCOMPARE(res, true);

    QStringList expected;
    for(const auto& item : std::as_const(fileList)) {
        expected << item;
    }
    expected.sort();

    // qDebug() << __func__ << dir.absolutePath();
    auto resList = File::listSubPathRecursively(dir.absolutePath());
    resList.sort();
    QCOMPARE(resList, expected);
}

void TestQtNoidCommonFile::testListSubPathRecursively_PathIsAFileInTheFolder()
{
    QStringList fileList({"a.txt", "b.txt"});

    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    auto res = testDataDirInit(dir, fileList);
    QCOMPARE(res, true);

    qDebug() << __func__ << dir.absolutePath();


    auto resList = File::listSubPathRecursively(dir.absoluteFilePath(fileList.first()));
    resList.sort();

    // qDebug() << __func__ << resList;

    QCOMPARE(resList, fileList);
}

void TestQtNoidCommonFile::testListSubPathRecursively_InvalidPath_data()
{
    QTest::addColumn<QString>("path");

    QTest::addRow("Empty Path") << QString();
    QTest::addRow("Crazy Path") << "./asqwetqxcxz";
}

void TestQtNoidCommonFile::testListSubPathRecursively_InvalidPath()
{
    QFETCH(QString, path);

    // Invalid path should give an empty list
    auto resList = File::listSubPathRecursively(path);

    QCOMPARE(resList, {});
}

void TestQtNoidCommonFile::testListSubPathRecursively_UsingFilters_data()
{
    QTest::addColumn<QStringList>("goodList");
    QTest::addColumn<QStringList>("badList");
    QTest::addColumn<QStringList>("filters");

    QTest::newRow("EmptyFolders+Filter" ) << QStringList() << QStringList() << QStringList("ini");
    QTest::newRow("SingleFile+Filter"   ) << QStringList({"lst.txt"}) << QStringList() << QStringList(".txt");
    QTest::newRow("MultipleFiles+Filter") << QStringList({"lst1.txt", "lst2.txt"})<< QStringList() << QStringList(".txt");;
    QTest::newRow("NestedDirs+Filters"  ) << QStringList({"lst1.txt", "lst2.txt", "a/lst1.txt", "a/lst2.txt"})
                                        << QStringList({"lst1.ini", "lst2.ini", "a/lst1.ini", "a/lst2.ini"}) << QStringList("TXT");
}

void TestQtNoidCommonFile::testListSubPathRecursively_UsingFilters()
{
    QFETCH(QStringList, goodList);
    QFETCH(QStringList, badList);
    QFETCH(QStringList, filters);

    QDir dir = testDataDir(__func__, QTest::currentDataTag());
    auto res = testDataDirInit(dir, goodList+badList);
    QCOMPARE(res, true);

    QStringList expectedGood = goodList;
    expectedGood.sort();

    auto resGood = File::listSubPathRecursively(dir.absolutePath(), filters);
    resGood.sort();
    QCOMPARE(resGood, expectedGood);
}

void TestQtNoidCommonFile::testTryToGetSubFolderOf_data()
{
    QTest::addColumn<QString>("subRelativeToMain");
    QTest::addColumn<bool>("expectRelative");

    QTest::newRow("SubFolder")        << "sub/folder"       << true;
    QTest::newRow("NestedSubFolder")  << "sub/folder/deeper" << true;
    QTest::newRow("SameAsMainFolder") << "."                 << true;
    QTest::newRow("ParentFolder")     << ".."                << false;
    QTest::newRow("SiblingFolder")    << "../sibling"        << false;
}

void TestQtNoidCommonFile::testTryToGetSubFolderOf()
{
    QFETCH(QString, subRelativeToMain);
    QFETCH(bool, expectRelative);

    QDir mainDir = testDataDir(__func__, QTest::currentDataTag());
    QString absoluteSubPath = QDir::cleanPath(mainDir.absoluteFilePath(subRelativeToMain));

    auto actual = File::tryToGetSubFolderOf(mainDir.absolutePath(), absoluteSubPath);
    QString expected = expectRelative ? QDir::cleanPath(subRelativeToMain) : absoluteSubPath;

    QCOMPARE(actual, expected);
}

void TestQtNoidCommonFile::testTryToGetSubFolderOf_QDirOverload()
{
    QDir mainDir = testDataDir(__func__);
    QString absoluteSubPath = QDir::cleanPath(mainDir.absoluteFilePath("sub/folder"));

    auto actualFromString = File::tryToGetSubFolderOf(mainDir.absolutePath(), absoluteSubPath);
    auto actualFromQDir   = File::tryToGetSubFolderOf(mainDir, absoluteSubPath);

    QCOMPARE(actualFromQDir, actualFromString);
    QCOMPARE(actualFromQDir, QString("sub/folder"));
}

void TestQtNoidCommonFile::testTryToGetSubFolderOfAppFolder()
{
    QString appDir = qApp->applicationDirPath();

    // A path really inside the application folder should come back relative
    QString insidePath = QDir::cleanPath(QDir(appDir).absoluteFilePath("sub/folder"));
    auto expectedInside = File::tryToGetSubFolderOf(appDir, insidePath);
    auto actualInside = File::tryToGetSubFolderOfAppFolder(insidePath);
    QCOMPARE(actualInside, expectedInside);
    QCOMPARE(actualInside, QString("sub/folder"));

    // A path outside the application folder should come back unchanged
    QString outsidePath = QDir::cleanPath(QDir(appDir).absoluteFilePath("../siblingOfAppFolder"));
    auto actualOutside = File::tryToGetSubFolderOfAppFolder(outsidePath);
    QCOMPARE(actualOutside, outsidePath);
}


QTEST_MAIN(TestQtNoidCommonFile)
#include "test_file.moc"


