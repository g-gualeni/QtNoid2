# Yaml to Json Test Application User Guide

This application tests the YAML to JSON conversion of the **QtNoidJson** library (`QtNoid::Json::Yaml2Json`).

It has 2 working modes, selected with the tabs at the top of the window:
* [Single File test](#single-file-test): read a single YAML file and convert it to JSON.
* [Dataset collection](#dataset-collection): browse a collection of tests and check that the conversion matches the expected result.
# Menu reference

**File**
* **New File / Dataset** (`Ctrl+N`): new file in Single File mode, new test in Collection mode
* **Open Single YAML File...**: opens a YAML file in Single File mode
* **Recent Single Files**: the last opened files
* **Save Dataset** (`Ctrl+S`): saves the file or the test, depending on the mode
* **Save As**: saves the YAML Input to a new file

**Test**
* **Generate TestData Collection**: copies an embedded collection in the `TestData` folder
* **Open Test Data Folder**: opens the `TestData` folder in the file manager
* **Convert To Json** (`Ctrl+J`): converts the YAML Input

**Help**
* **User Guide** (`F1`): this guide
* **About...**: application and Qt version
* **About Qt...**: information about Qt

---
# Single File test

![Single File](SingleFile.png)

Use this mode to try the conversion on a YAML file of your own.

Text Fields:
* **YAML File**: path of the file being edited

Commands available:
  * **...** opens an existing YAML file
  * **Save** saves the YAML Input to the file. If no file is selected, it asks for a name
  * **New** clears the editor to start a new file
  * Del delete 
  * **Convert to JSON ->** (`Ctrl+J`) converts the YAML Input
Plain text:
* **YAML Input**: the YAML text. You can type or paste directly here
* **Output JSON**: the result of the conversion
* **Output Errors**: the conversion errors. The page is selected automatically when the conversion fails

When the YAML Input has unsaved changes, its tab shows `[*]`.
The last opened files are available in **File > Recent Single Files**.
 
 
 ---
# Dataset collection

![Collection](Collection.png)

Use this mode to run a whole collection of tests, one at a time, and compare the result with the expected one.

The first block is for the test selection:
* **Collection Folder**: the folder that contains the tests. The drop-down list remembers the folders used recently, the folder button opens a new one.
* **Test selector**: the drop-down list on the right shows the current test. Choose any test of the collection from the list. The list is automatically populated using the main folder content.
* **Progress bar**: position of the current test in the collection
* **< and >**: go to the previous or next test

Yaml and JSON plain text edit:
* **Description**: a short description of the test
* **Save** saves the test (see [Saving a dataset](#saving-a-dataset))
* **New** creates a new test (see [Creating a new dataset](#creating-a-new-dataset))

When a test is loaded, the conversion runs automatically. Compare the 3 columns:

* **YAML Input**: the YAML of the test
* **Expected JSON**, **Expected Error**, **Expected Tokens**: the expected results. When the test expects an error, the Expected Error page is selected
* **Output JSON**, **Output Errors**: the result of the QtNoidJson conversion

You can edit the YAML Input and the expected results. Edited pages show `[*]` in their title. You can use the Save button to save current test.
If you move to another test with unsaved changes, the application asks for confirmation before discarding them.

## Dataset folder format

Each test set is a folder with these files, the same format used by the [YAML Test Suite](https://github.com/yaml/yaml-test-suite):
* `===`: the description
* `in.yaml`: the YAML input
* `in.json`: the expected JSON
* `error`: present only when the YAML is invalid and the conversion must fail
* `test.event`: the expected parser tokens
A collection is any folder: the application looks for `in.yaml` in all its subfolders.

## Getting the test collections
The test collections are embedded in the application. 
Use **Test > Generate TestData Collection** and choose a collection: it is copied in the `TestData` folder next to the application.
**Test > Open Test Data Folder** opens that folder in the file manager.

Available collections:
* **QtNoid-yaml2Json-test**: tests written for QtNoidJson
* **Yaml-test-suite**: the official YAML Test Suite
* **SingleFileExamples**: YAML files to try in Single File mode

## Saving a dataset

**Save** (`Ctrl+S`) opens the Save Test Dataset dialog:

* **Collection Folder** and **Dataset Folder**: where to save. Change them to save the test as a new one
* the check boxes select which files to write. The modified pages are already checked
* when the Expected Error page is empty, the `error` file is deleted

	![SaveTestDataset](SaveTestDataset.png)

## Creating a new dataset

**New** (`Ctrl+N`) opens the Create New Dataset dialog. 
Enter the folder, the description and the YAML input: the test is created and loaded.
Commands:
* Open Root folder to select the main folder of the collection
* Open Dataset Folder to select the dataset folder
* ![AddNewFolder](AddNewFolder.png) The New Folder button, create a new folder for the dataset.

	![NewDataset](NewDataset.png)




