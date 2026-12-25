# Class: EmbeddedMdHelpDlg
This class, derived from `QDialog`, shows a help file written in Markdown and embedded in the resources of the executable. The help travels with the application: there are no files to install and no path to configure.

## How it works
1. Add the `.md` file and its images to the resources of the application.
2. Create the dialog and call `setMdFile()` with the resource path, such as `:/Help/UserGuide.md`.
3. Call `exec()` or `show()` because  `setMdFile()` does not show the dialog by itself.

The dialog is read only and its default title is **Help**.

## Add the help file to the resources
Pack the help file and its images in one folder, for example `resources/Help`, and add the whole folder to the application resources using CMake.
Modifications to `CMakeLists.txt`:

```cmake
file(GLOB_RECURSE HELP_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/Help/*"
)

qt_add_resources(${PROJECT_NAME} "Help"
    PREFIX "/Help"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources/Help"
    FILES ${HELP_FILES}
)
```

The content of the folder `resources/Help` is now available from the application at runtime as `:/Help`.

## Images and links
How images and link should be written in the Markdown file?

| In the Markdown file        | Result                                                 |
| --------------------------- | ------------------------------------------------------ |
| `![Image](SingleFile.png)`  | The image is loaded from the folder of the help file   |
| `[text](#single-file-test)` | Scrolls to the heading **Single File test**            |
| `[text](Other.md)`          | Opens another embedded file in the same dialog         |
| `[text](Other.md#section)`  | Opens another embedded file and scrolls to the heading |
| `[text](https://www.qt.io)` | Opens the page in the system browser                   |

The link to a heading is made as on GitHub: lower case, a `-` for each space, and no punctuation. If two headings have the same text, the link goes to the first one: the GitHub suffixes `-1`, `-2` are not supported.

## Properties
* None, other than those of `QDialog`

## Static Methods
* None

## Constructors
- `EmbeddedMdHelpDlg(const QString &windowTitle = tr("Help"), QWidget *parent = nullptr)`: creates the dialog, empty.

## Destructors
- `~EmbeddedMdHelpDlg()`

## Methods
- `bool setMdFile(const QString &resourcePath)`: loads the help file. Returns `false` if the file cannot be read, and in this case the previous content is kept. It can be called again to show another file. The path of a file on disk works too, for example to preview the help while writing it.
- `QString mdFile() const`: the path given to the last successful `setMdFile()`. It does not change when the user follows a link to another file.

## Signals
* None, other than those of `QDialog`

## Size and position
The dialog does not save its geometry. The application can do it with `appConfig`, as in the example below.

## Example
```cpp
#include "QtNoidApp/QtNoidApp"
#include "QtNoidUiCommon/QtNoidUiCommon"

void MainWindow::onActionUserGuideTriggered()
{
    const QString userGuide = ":/Help/UserGuide.md";

    QtNoid::UiCommon::EmbeddedMdHelpDlg dialog(tr("User Guide"), this);
    if (!dialog.setMdFile(userGuide)) {
        QMessageBox::warning(this, tr("Error"), 
            tr("Unable to open: %1").arg(userGuide));
        return;
    }

    const QString pageName = QtNoid::App::Core::groupNameFromObjectOrClass(&dialog);
    dialog.restoreGeometry(appConfig->restoreAsByteArray("geometry", dialog.saveGeometry(), pageName));
    dialog.exec();
    appConfig->saveValue("geometry", dialog.saveGeometry(), pageName);
}
```

The class is used by the example [JsonYamlToJsonTestSuite](../../Examples/JsonYamlToJsonTestSuite/doc/QtNoidJsonYamlToJsonTestSuite.md) to show its User Guide.

[⬆ Back to QtNoidUiCommon](QtNoidUiCommon.md)
[← Back to README](../../README.md)
