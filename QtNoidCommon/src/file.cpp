
#include "QtNoidCommon/file.h"
#include "QtNoidCommon/text.h"
#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QSaveFile>
#include <QTime>
#include <QUrl>


namespace QtNoid {
namespace Common {

QString File::autoNamingNextName(const QString& currentName)
{
    QFileInfo FI(currentName);
    QString baseName = FI.baseName();

    auto tokens = QtNoid::Common::Text::tokenize(baseName, "", false, 1);

    // Get Last Number
    bool isOk = false;
    int index = 0;
    QString currentCounter;
    QString newFileName;

    for (auto it = tokens.rbegin(); it != tokens.rend(); ++it) {
        auto token = *it;
        index = token.toInt(&isOk);
        if(isOk){
            // We have a counter
            currentCounter = token;
            break;
        }
    }

    // If no counter just add 001
    if(currentCounter.isEmpty()){
        if(FI.completeSuffix().isEmpty()) {
            newFileName = QString("%1 001").arg(baseName);
        }
        else {
            newFileName = QString("%1 001.%2").arg(baseName, FI.completeSuffix());
        }
        if(FI.filePath() != FI.fileName()) {
            // There is also a path
            newFileName = FI.path() + "/" + newFileName;
        }
        return newFileName;
    }

    // We have a counter
    newFileName = currentName;
    int counterLen = currentCounter.length();
    index++;
    QString newCounter = QString("%1").arg(index, counterLen, 10, QChar('0'));
    auto start = newFileName.lastIndexOf(currentCounter);
    newFileName.replace(start, counterLen, newCounter);

    return newFileName;
}

QString File::autoNaming(const QString& filePath)
{
    QFileInfo fileInfo(filePath);
    if(!fileInfo.exists())
        return filePath;

    QString newPath = filePath;
    do {
        newPath = autoNamingNextName(newPath);
    } while(QFile::exists(newPath));

    return newPath;
}

QFileInfo QtNoid::Common::File::autoNaming(const QFileInfo& fileInfo)
{
    if(!fileInfo.exists())
        return fileInfo;

    QString newFileName = fileInfo.absoluteFilePath();

    do {
        newFileName = autoNamingNextName(newFileName);
    } while(QFile::exists(newFileName));

    return QFileInfo(newFileName);
}

bool File::compareIfEqual(const QString& filePath1, const QString& filePath2)
{
    return compareIfEqual(QFileInfo(filePath1), QFileInfo(filePath2));
}

bool File::compareIfEqual(const QFileInfo& fileInfo1, const QFileInfo& fileInfo2)
{
    // Non existing files are equal
    if (!fileInfo1.exists() && !fileInfo2.exists()) {
        return true;
    }
    // If one is not existing then they are different
    if (!fileInfo1.exists() || !fileInfo2.exists()) {
        return false;
    }
    // Different Size means are different
    qint64 size = fileInfo1.size();
    if (size != fileInfo2.size()) {
        return false;
    }

    if (size == 0) {
        // Two existing, equally-sized, zero-byte files have no content to
        // differ on - QFile::map() cannot map 0 bytes anyway.
        return true;
    }

    // same fisical path are equals
    if (fileInfo1.canonicalFilePath() == fileInfo2.canonicalFilePath()) {
        return true;
    }

    QFile f1(fileInfo1.absoluteFilePath());
    QFile f2(fileInfo2.absoluteFilePath());

    if (!f1.open(QIODevice::ReadOnly)) {
        return false;
    }
    if (!f2.open(QIODevice::ReadOnly)) {
        return false;
    }

    uchar* f1Buff = f1.map(0, size);
    uchar* f2Buff = f2.map(0, size);

    if(f1Buff == nullptr || f2Buff == nullptr){
        if(f1Buff) f1.unmap(f1Buff);
        if(f2Buff) f2.unmap(f2Buff);
        return false;
    }

    int res = memcmp(f1Buff, f2Buff, static_cast<unsigned int>(size));

    f1.unmap(f1Buff);
    f2.unmap(f2Buff);

    if(res ==0) {
        // the two files are Equal
        return true;
    }

    return false;
}

bool File::isTextFile(const QString& filePath)
{
    QFileInfo FI(filePath);
    return isTextFile(FI);
}

bool File::isTextFile(const QFileInfo& fileInfo)
{
    // Sanity check
    if (!fileInfo.exists()) {
        return false;
    }

    if(!fileInfo.isFile()) {
        return false;
    }

    // Read filesize or max 50.000 char and look for \0
    qint64 size = qMin(static_cast<qint64>(50000), fileInfo.size());
    if(size == 0) {
        return false;
    }

    QFile file(fileInfo.absoluteFilePath());

    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    QTextStream stream(&file);
    stream.setAutoDetectUnicode(true);
    QString content = stream.read(size);
    Q_UNUSED(content)

    // This test cover files with the BOM. Detection in this case
    // is quite reliable using QTextStream::encoding().
    if(stream.encoding() >= QStringConverter::Utf16) {
        // this is UNICODE text for sure
        return true;
    }

    // If codec is 0 then I can check if there are null characters
    // Count the number of control characters
    file.seek(0);
    QByteArray rawData = file.read(size);
    int controlChars = 0;
    for (size_t ii=0; ii< rawData.size(); ii++) {
        unsigned char c = static_cast<unsigned char>(rawData[ii]);
        if (c == 0 || (c < 32 && c != 9 && c != 10 && c != 13)) {
            controlChars++;
        }
    }
    if(controlChars == 0) {
        // No control chars, means it is a 8 bit char text.
        return true;
    }

    // All the rest is not text
    return false;
}


QString File::tryToGetSubFolderOfAppFolder(const QString &subPath)
{
    const QString &appFilePath = qApp->applicationDirPath();
    QDir mainDir;
    if(appFilePath.contains(".app/Contents/MacOS")){
        // This is a bundle for macOS
        QFileInfo FI(appFilePath);
        QDir dir;
        FI.setFile(dir.cleanPath(FI.filePath() + "/../../../"));
        mainDir = QDir(FI.filePath());
    }
    else {
        mainDir = QDir(appFilePath);
    }

    const QString rel = mainDir.relativeFilePath(subPath);
    if(QDir::isRelativePath(rel) && rel != ".." && !rel.startsWith("../")) {
        return rel;
    }
    return subPath;
}


QString File::tryToGetSubFolderOf(const QString &mainPath, const QString &subPath)
{
    const QDir mainDir(mainPath);
    const QString rel = mainDir.relativeFilePath(subPath);
    if(QDir::isRelativePath(rel) && rel != ".." && !rel.startsWith("../")) {
        return rel;
    }
    return subPath;
}

QString File::tryToGetSubFolderOf(const QDir &mainDir, const QString &subPath)
{
    const QString rel = mainDir.relativeFilePath(subPath);
    if(QDir::isRelativePath(rel) && rel != ".." && !rel.startsWith("../")) {
        return rel;
    }
    return subPath;
}

QString File::resolveFilePath(const QString& filePath, const QString& basePath, const QString& fileSuffix)
{
    if(filePath.isEmpty()) {
        return {};
    }
    QString newPath;
    if(basePath.isEmpty()) {
        newPath = filePath;
    }
    else {
        // newPath = QDir(basePath).filePath(filePath);
        newPath = QDir::cleanPath(basePath + "/" + filePath);
    }
    QFileInfo fileInfo(newPath);

    QString newFileSuffix = fileSuffix.trimmed();
    if(newFileSuffix != "*") {
        if(newFileSuffix.isEmpty()){
        }
        else if(!newFileSuffix.startsWith(".")) {
            newFileSuffix.prepend(".");
        }
        fileInfo.setFile(fileInfo.absoluteDir(), fileInfo.completeBaseName() + newFileSuffix);
    }

    return fileInfo.absoluteFilePath();
}


QString File::saveAsTextFile(const QString& data, const QString& filePath, const QString& basePath, const QString& fileSuffix)
{
    const QString& path = resolveFilePath(filePath, basePath, fileSuffix);
    if(path.isEmpty()) {
        return {};
    }
    if(!QDir().mkpath(QFileInfo(path).absolutePath())){
        return {};
    }

    auto file = QSaveFile(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return {};
    }
    QTextStream textStream(&file);
    textStream << data;
    if(!file.commit()) {
        return {};
    }
    return path;
}


QString File::saveAsTextFile(const QStringList& data, const QString& filePath, const QString& basePath, const QString& fileSuffix)
{
    const QString& path = resolveFilePath(filePath, basePath, fileSuffix);
    if(path.isEmpty()) {
        return {};
    }
    if(!QDir().mkpath(QFileInfo(path).absolutePath())){
        return {};
    }

    auto file = QSaveFile(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return {};
    }
    QTextStream textStream(&file);
    textStream << data.join("\n");
    if(!file.commit()) {
        return {};
    }

    return path;
}


QStringList File::readAsStringList(const QString& filePath, const QString& basePath, const QString& fileSuffix, bool* ok, QString* resultingFullPath)
{
    if(ok) {
        *ok = false;
    }

    // Using filePath, basePath and fileSuffix generate the resulting path
    const QString resolvedPath = resolveFilePath(filePath, basePath, fileSuffix);
    if(resultingFullPath) {
        *resultingFullPath = resolvedPath;
    }
    if(resolvedPath.isEmpty()) {
        return {};
    }

    QFile inFile(resolvedPath);
    if(!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }
    QTextStream stream(&inFile);

    QStringList lines;
    while (!stream.atEnd()) {
        lines << stream.readLine();
    }
    inFile.close();

    if(ok) {
        *ok = true;
    }
    return lines;
}

QString File::readAsString(const QString& filePath, const QString& basePath, const QString& fileSuffix, bool* ok, QString* resultingFullPath)
{
    if(ok) {
        *ok = false;
    }

    const QString resolvedPath = resolveFilePath(filePath, basePath, fileSuffix);
    if(resultingFullPath) {
        *resultingFullPath = resolvedPath;
    }
    if(resolvedPath.isEmpty()) {
        return {};
    }

    QFile inFile(resolvedPath);
    if(!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }
    QTextStream stream(&inFile);

    QString content = stream.readAll();
    inFile.close();

    if(ok) {
        *ok = true;
    }
    return content;
}


QStringList File::listPathRecursively(const QString& path, const QStringList& nameFilters)
{
    QFileInfo pathFI(path);
    QString basePath;
    QStringList list;

    if(path.isEmpty()) {
        // Sanity check on empty path
        return {};
    }
    else if (pathFI.exists() && pathFI.isFile()) {
        // It's a file, let's get its path
        basePath = pathFI.absolutePath();
    } else {
        // It's a path
        basePath = QDir(path).absolutePath();
    }

    // Use System to list also broken .lnk files
    constexpr QDir::Filters filters = QDir::Files | QDir::NoDotAndDotDot | QDir::System;

    // Iterate also on sub directories
    QDirIterator it(basePath, filters, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        QString filePath = it.next();
        bool matches = nameFilters.isEmpty();
        if (!matches) {
            for (const QString& ext : nameFilters) {
                if (filePath.endsWith(ext, Qt::CaseInsensitive)) {
                    matches = true;
                    break;
                }
            }
        }
        if (matches) {
            // Speed-up avoiding a copy of the string
            list.append(std::move(filePath));
        }
    }

    return list;
}


QStringList File::listSubPathRecursively(const QString& path, const QStringList& nameFilters)
{
    QFileInfo pathFI(path);
    QString basePath;
    QStringList list;

    if(path.isEmpty()) {
        // Sanity check on empty path
        return {};
    }
    else if (pathFI.exists() && pathFI.isFile()) {
        // It's a file, let's get its path
        basePath = pathFI.absolutePath();
    } else {
        // It's a path
        basePath = QDir(path).absolutePath();
    }

    // Use System to list also broken .lnk files
    constexpr QDir::Filters filters = QDir::Files | QDir::NoDotAndDotDot | QDir::System;

    // Iterate also on sub directories
    QDirIterator it(basePath, filters, QDirIterator::Subdirectories);
    int basePathLen;
    if(basePath.endsWith('/') || basePath.endsWith('\\')) {
        basePathLen = basePath.length();
    }
    else {
        basePathLen = basePath.length() + 1;
    }

    while (it.hasNext()) {
        QString filePath = it.next();
        bool matches = nameFilters.isEmpty();
        if (!matches) {
            for (const QString& ext : nameFilters) {
                if (filePath.endsWith(ext, Qt::CaseInsensitive)) {
                    matches = true;
                    break;
                }
            }
        }
        if (matches) {
            // Speed-up avoiding a copy of the string
            filePath.remove(0, basePathLen);
            list.append(std::move(filePath));
        }
    }

    return list;
}

} // namespace Common
} // namespace QtNoid
