# ConfigDlg Runner User Guide

This application is the test bench of the configuration dialog of the **QtNoidUiCommon** library. Write the description of a configuration in YAML, convert it to JSON and check the result.

![QtNoidUiCommonPrefDlgRunner](QtNoidUiCommonPrefDlgRunner-windows.png)


* [Quick start](#quick-start)
* [Main window](#main-window)
* [Sample files](#sample-files)
* [Menu reference](#menu-reference)
* [Not available yet](#not-available-yet)

---
# Quick start

1. Select **Test > Generate Samples** to copy the sample files next to the application.
2. Select **File > Load YAML File** (`Ctrl+O`) and open one of the files in the `samples` folder.
3. Press **Apply YAML to Preferences Dialog** (`Ctrl+R`).
4. Open the **JSON** page to see the result. If the conversion fails, the **Errors** page is selected automatically.

---
# Main window

The window has 3 pages:
* **YAML**: the text to convert. You can type or paste directly here
* **JSON**: the result of the conversion, and the schemas added from the **Build** menu
* **Errors**: the conversion errors

When the YAML text has unsaved changes, its page shows `[*]`. The application asks for confirmation before discarding them.

The buttons below the pages:
* **Apply YAML to Preferences Dialog** converts the YAML text to JSON
* **Show Preferences Dialog**: see [Not available yet](#not-available-yet)

The status bar shows the result of the last operation on the files. The last file and the position of the window are restored at the next start.

---
# Sample files

The samples are embedded in the application. **Test > Generate Samples** copies them in the `samples` folder, next to the application, and **Test > Open Samples Folder** opens that folder in the file manager.

---
# Menu reference

**File**
* **New YAML File** (`Ctrl+N`): clears the editor to start a new file
* **Load YAML File** (`Ctrl+O`): opens an existing file
* **Save YAML File** (`Ctrl+S`): saves the current file. If there is no file yet, it asks for a name
* **Save YAML File As**: saves the text to a new file
* **Recent Files**: the last opened files

**Test**
* **Generate Samples**: copies the embedded samples in the `samples` folder
* **Open Samples Folder**: opens the `samples` folder in the file manager

**Build**
* **Insert Parameter** (`Ctrl++`): adds the JSON schema of a `Parameter` to the JSON page
* **Insert ParametersPage**: adds the JSON schema of a `ParametersPage` to the JSON page
* **Insert Config**: adds the JSON schema of a `Config` to the JSON page
* **Apply YAML to Pref Dialog** (`Ctrl+R`): same as the button in the main window

**Help**
* **User Guide** (`F1`): this guide

---
# Not available yet

These commands are visible but still do nothing:
* **Show Preferences Dialog**, also in the **Test** menu
* **Help > About** and **Help > About Qt**
