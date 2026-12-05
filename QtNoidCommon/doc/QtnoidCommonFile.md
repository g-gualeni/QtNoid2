## Class: QtNoid::Common::File
This class contains a set of helper methods to work with files
### Static Methods
- `QString File::autoNamingNextName(const QString &fileName)`: splits the file
  name in tokens, finds the last number block if present and add 1 while trying to replicate the numbering scheme. This means that 1 becomes 2, 001 becomes 002 and (1) becomes (2). The fileName can also be a full path. If there are no number blocks it adds ` 001` right before the first "." of the file name.

- `QString autoNaming(const QString &filePath)`: given the file path as a string, calculate the next free name in the folder preserving the numbering pattern or adding ` 001` right before the first "." of the file name.

- `QFileInfo autoNaming(const QFileInfo &fileInfo)`: starting from fileInfo, calculate the next free name in the folder preserving the numbering pattern or adding ` 001` right before the first "." of the file name.
  
- `bool compareIfEqual(const QString &filePath1, const QString &filePath2)`: 
  given two full file path returns true if the files are byte per byte equals.
  
- `bool compareIfEqual(const QFileInfo &fileInfo1, const QFileInfo &fileInfo2)`
  This is the QFileInfo version that compares 2 files and return true if they are equal byte per byte.

- `bool isTextFile(const QString &filePath)`: read the file and return true
  if it guess this is a text file. 
  
- `bool isTextFile(const QFileInfo &fileInfo)`: read the file pointed by
  fileInfo and returns true if it guess this is a text file. 

- `QString resolveFilePath(const QString &filePath, const QString &basePath, const QString &fileSuffix)`:
  Computes the absolute path to use for `filePath`, joining it with `basePath` when one is given. `filePath` can be relative or absolute and can include subfolders, but it cannot be empty. If `basePath` is empty, `filePath` is used as-is and resolved against the current working directory when it's relative. `fileSuffix` controls the extension of the returned path: `"*"` leaves filePath's own suffix untouched, an empty string strips any existing suffix, and any other value forces that suffix instead (a leading "." is added automatically if missing). The returned path is always absolute, regardless of `basePath` or `fileSuffix`. In case of error (an empty `filePath`) the method returns an empty string. 

- `QString saveAsTextFile(const QString &data, const QString &filePath, const QString &basePath="", const QString &fileSuffix="*")`:
  Quick method to save data from a string to a text file, using `resolveFilePath()` to evaluate the full file name and then making sure its destination folder exists on disk - creating it, and any missing parent folder, with `QDir::mkpath()`. Returns the resulting file path or an empty string in case of error.
  
- `QString saveAsTextFile(const QStringList &data, const QString &filePath, const QString &basePath="", const QString &fileSuffix="*")`
  Quick method to save data from a QStringList to a text file, using `resolveFilePath()` to evaluate the full file name and then making sure its destination folder exists on disk - creating it, and any missing parent folder, with `QDir::mkpath()`. In case of error the method returns an empty string.

- `QStringList readAsStringList(const QString &filePath, const QString &basePath="", const QString &fileSuffix="*", bool *ok=nullptr, QString *resultingFullPath=nullptr)`: reads a text file and returns it as a string list. `filePath`, `basePath` and `fileSuffix` are resolved exactly like in `saveAsTextFile()`, using the very same `resolveFilePath()` (join with `basePath` when given, force `fileSuffix` when it's not `"*"`), but no folder is created - a missing destination simply fails to read. The plain return value is ambiguous (an empty list both if the file doesn't exist/can't be opened, and if it exists but is genuinely empty); pass a non-null `ok` to tell the two cases apart: it's set to `false` on any failure to read, `true` otherwise. If `resultingFullPath` is non-null, it is always set to the resolved full path, even on failure - handy to know, or to report, exactly which file was looked for.

- `QString readAsString(const QString &filePath, const QString &basePath="", const QString &fileSuffix="*", bool *ok=nullptr, QString *resultingFullPath=nullptr)`: reads a text file and returns its whole content as a single string. `filePath`, `basePath` and `fileSuffix` are resolved exactly like in `saveAsTextFile()`, using the very same `resolveFilePath()` (join with `basePath` when given, force `fileSuffix` when it's not `"*"`), but no folder is created - a missing destination simply fails to read. The plain return value is ambiguous (an empty string both if the file doesn't exist/can't be opened, and if it exists but is genuinely empty); pass a non-null `ok` to tell the two cases apart: it's set to `false` on any failure to read, `true` otherwise. If `resultingFullPath` is non-null, it is always set to the resolved full path, even on failure - handy to know, or to report, exactly which file was looked for.
  
- `QStringList listPathRecursively(const QString &path, const QStringList &nameFilters)`: returns a string list containing the **full path** of all files matching the given nameFilters, found recursively under the specified path. If path refers to a file, the method returns the file and all siblings files in the same directory. Filters can be a list of strings and validate the file name using endsWith() method.

- `QStringList listSubPathRecursively(const QString &path, const QStringList &nameFilters)`: returns a string list containing the **relative** path of all files found recursively under the specified path that match the given nameFilters. If path refers to a file, the method returns the file and all siblings files in the same directory. Filters can be a list of strings and validate the file name using endsWith() method.

- `QString tryToGetSubFolderOf(const QString &mainPath, const QString &subPath)`: tries to express `subPath` as a path relative to `mainPath`. If `subPath` is really a descendant of `mainPath`, the relative path is returned (e.g. `"sub/folder"`); otherwise - if `subPath` is outside `mainPath`, above it, or on a different drive - `subPath` is returned unchanged. This is useful to store a path in a more portable, relative form only when it is safe to do so.

- `QString tryToGetSubFolderOf(const QDir &mainDir, const QString &subPath)`: same as the `QString` overload above, but takes `mainDir` already as a `QDir`.

- `QString tryToGetSubFolderOfAppFolder(const QString &subPath)`: same as `tryToGetSubFolderOf()`, but always uses the Application Executable or Application Bundle folder (the same folder returned by [Core::appExeOrAppBundlePathAsDir](../../QtNoidApp/doc/QtNoidAppCore.md)) as `mainPath`.

  
### Non Static Methods
* None

⬆ [[QtNoidCommon]]
[← Back to README](../../README.md)


