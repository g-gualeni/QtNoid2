# Class: FileCopyProgressDlg
This class, derived from `QDialog`, copies a list of files into a destination folder and shows the progress. The user can pause and resume the copy, or cancel it.

The files are given as paths relative to a base folder, and the same relative structure is created in the destination folder. The base folder can be a folder on disk or a Qt resource prefix such as `:/TestData`, so the class can also be used to extract the files embedded in the application.

## How it works
1. Create the dialog and call `startCopy()` with the base folder, the list of files and the destination folder.
2. Call `exec()` or `show()`: `startCopy()` does not show the dialog by itself.
3. When the copy ends the dialog stays open and shows the result, until the user closes it.
4. Read `copiedCount()` and `errorCount()`.

The files are copied one at a time from the event loop of the calling thread, no other thread is used. The dialog responds between one file and the next: during the copy of a single very large file it does not.

The dialog is modal and its title is **Copying Files**. Use `setWindowTitle()` and `setModal()` to change them.

## How it looks 

![FileCopyProgressDlg-Pause](FileCopyProgressDlg-Pause.png)

![FileCopyProgressDlg-Error](FileCopyProgressDlg-Error.png)

![FileCopyProgressDlg-Done](FileCopyProgressDlg-Done.png) 


## Time and speed
The line below the progress bar shows, for example, `Time: 12.3 s - 85.4 files/s - 3.2 MB/s`:
- **Time**: the time spent copying. The pauses are not counted. From one minute on the format is `h:mm:ss`.
- **files/s**: the average number of files copied per second.
- **bytes/s**: the average number of bytes copied per second, with the unit chosen automatically (bytes, kB, MB, ...; 1 kB = 1024 bytes).

The speeds are averages from the start of the copy, and the files with errors are not counted. During the copy the line is refreshed at most 2 times per second, between one file and the next; at the end it shows the final values. The numbers follow the default `QLocale`.



## Copy rules
- The folders that do not exist, including the destination folder, are created.
- **Existing files are not overwritten**: if a file already exists in the destination folder it is left as it is and counted as an error.
- A file that cannot be copied is counted as an error, and the copy goes on with the next one.
- The copied files keep the permissions of the source, plus read and write for the owner. Without this, the files extracted from the resources would be read only.
- If the user hit cancel, the files already copied stay in the destination folder.

## Result of the dialog
The **Cancel**/**Close** button, the Esc key and the close button of the window all behave in the same way:

| When the dialog is closed                   | `exec()` returns                        | Signals                    |
| ------------------------------------------- | --------------------------------------- | -------------------------- |
| During the copy, or while it is paused      | `QDialog::Rejected`, and the copy stops | `rejected()`, `finished()` |
| After the end of the copy, also with errors | `QDialog::Accepted`                     | `accepted()`, `finished()` |

`QDialog::Accepted` means that all the files were processed, not that all of them were copied: check `errorCount()` too.

## Properties
* None, other than those of `QDialog`

## Static Methods
* None

## Constructors
- `FileCopyProgressDlg(QWidget *parent = nullptr)`: creates the dialog, without starting any copy.

## Destructors
- `~FileCopyProgressDlg()`: if a copy is in progress it stops. The files already copied stay in the destination folder.

## Methods
- `startCopy(const QString &baseFolder, const QStringList &relPathFiles, const QString &destinationFolder)`: resets the counters and starts the copy. The first file is copied when the event loop runs, so normally after `exec()` or `show()`. If the list is empty the dialog shows "No files to copy." and the copy is already finished. It can be called again to use the same dialog for another copy.
	- `baseFolder`: the folder, or the resource prefix, that contains the files. The final `/` is optional.
	- `relPathFiles`: the files to copy, with paths **relative** to `baseFolder`, for example `"yaml/test1.yaml"`. [QtNoid::Common::File](../../QtNoidCommon/doc/QtnoidCommonFile.md)`::listSubPathRecursively()` returns a list in this format.
	- `destinationFolder`: the folder where the relative structure is created.
- `copiedCount()`: returns the number of files copied so far, without errors.
- `errorCount()`: returns the number of files that could not be copied so far.
- `reject()`: reimplemented from `QDialog`. During the copy it stops the copy and closes the dialog with `QDialog::Rejected`; after the end of the copy it closes the dialog with `QDialog::Accepted`.

## Signals
* None, other than those of `QDialog`

## Examples
**1. Extract the files embedded in the application resources.**
```cpp
#include "QtNoidCommon/QtNoidCommon"
#include "QtNoidUiCommon/QtNoidUiCommon"

using namespace QtNoid::UiCommon;

bool MainWindow::extractTestData(const QString &destinationFolder)
{
    const QString baseFolder = ":/TestData";
    QtNoid::Common::File file;
    const QStringList files = file.listSubPathRecursively(baseFolder);

    FileCopyProgressDlg dialog(this);
    dialog.setWindowTitle(tr("Copying Test Data"));
    dialog.startCopy(baseFolder, files, destinationFolder);
    const bool completed = dialog.exec() == QDialog::Accepted;

    return completed && dialog.errorCount() == 0;
}
```

**2. Without blocking the caller.**
```cpp
auto *dialog = new FileCopyProgressDlg(this);
dialog->setAttribute(Qt::WA_DeleteOnClose);
connect(dialog, &QDialog::finished, this, [this, dialog](int result) {
    if (result == QDialog::Accepted)
        statusBar()->showMessage(tr("%1 files copied, %2 errors")
                                     .arg(dialog->copiedCount())
                                     .arg(dialog->errorCount()));
});
dialog->startCopy("C:/data", {"a.yaml", "sub/b.yaml"}, "D:/backup");
dialog->show();
```

The class is used by the example [JsonYamlToJsonTestSuite](../../Examples/JsonYamlToJsonTestSuite/doc/QtNoidJsonYamlToJsonTestSuite.md) to extract the test data.

[⬆ Back to QtNoidUiCommon](QtNoidUiCommon.md)
[← Back to README](../../README.md)
