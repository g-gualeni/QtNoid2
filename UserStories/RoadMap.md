# Next Sprint Ideas / Roadmap

> Back to [DEVELOPMENT.md](../DEVELOPMENT%202.2.0%20-%20Sprint-004.md)

## Library hierarchy
* [QtNoid::Core library](#QtNoid%20Core%20library)
* [QtNoid::Common library](#QtNoid%20Common%20library)
* [QtNoidApp library](#QtNoidApp%20library)
* [QtNoid::Json library](#QtNoid%20Json%20library)
* [QtNoid::UiCommon:](#QtNoid%20UiCommon)
* [Examples](#Examples) 
* **[New Libraries](#New%20Libraries)**



---
# Known Issue
* [ ] fullDialogGrab()  wrong display captured on macOS. It take a screenshot from the main display of the computer.
* [ ] fullDialogGrab test has some issue when the display is arranged to 125% on windows.


---

## QtNoid::Core library
This is just the library version.
-> No planned updates

## QtNoid::Common library
As a sibling of the `QtNoid::Common::File` class:
- [ ] **QtNoid::Common::FileBatchOperation** (no UI): batch file operation engine
	- Input: file list, operation (copy / move / delete), destination folder
	- Options: flattening, thousandGrouping, ...
	- Runs in a worker thread and reports progress via signals
	  (files processed, bytes processed, current file name)
	- Can be cancelled at any time
	- Used by `QtNoid::UiCommon::FileOperationDialog`

## QtNoidApp library
- [ ] **QtNoid::App::Development**
	- initFullDialogGrabShortcut improve capability to grab modal dialog using the dialog title or the dialog object name for the destination file name.


## QtNoid::Json library
- [ ] Implement json to yaml method
- [ ] I don't like the dependency based on GitHub I want something static that can be a backup if the connection to GitHub is not available.

## QtNoid::UiCommon:
this is a collection of simple functionality that all desktop application need, so the name common.

- [ ] **QtNoidUiCommon::Core**
	- No planned changes

- [ ] **QtNoid::UiCommon::`FileOperationDialog`:**
	- Progress dialog for QtNoid::Common::`FileBatchOperation` operations
	- Given a file set, an operation (copy / move / delete),
	  a destination folder and options (flattening / thousandGrouping)
	- Options can be read only or can be changed by user 
	- We can also add a Start / Pause / Stop command
	- Displays:
		- Progress bar and file counter (n / total)
		- Name of the last processed file
		- Throughput: bytes/s and files/s
	- Cancel button while running
	- OK button when the operation is completed

- [ ] **QtNoidUiCommon::ComboFile:** 
	- Combo box wrapper to manage a file name
	- mainly to collect recent files in a drop down list
	- With a rightClick menu:
		- Show File in OS Browser (File Explorer)

- [ ] **QtNoidUiCommon::ComboFolder:** 
	- Based on FolderComboBox from JsonYamlToJsonTestSuite
	- QComboBox control used control folder selection from filesystem
	- With a rightClick menu
		- Reset recent file list
		- Open Folder
		- Show Folder in OS Browser (File Explorer)
		- Create New Folder
	- Storing recent path list in the combo box drop-down
	- Double click to open the openFolder QFileDialog
	- Automatically select just the folder even if we select a file

- [ ] **QtNoid::UiCommon::About**
	- About Dialog that displays:
		- library information, 
		- application folder access, 
		- configuration file access
	- Add a static method to create the About menu

- [ ] **QtNoid::UiCommon::Log**
	- UI for log display (Clear / Save to file / load from file)

- [ ] **QtNoid::UiCommon::HelpMarkDown**
	- Mark Down viewer for documentation with hyperlink triggering web browser
	- This should be able to read a file from application compiled resources.
	- This is perfect to create an help file connected to F1.
	- I can create also a single line that init the menu and create a lambda with the help page

- [ ] **QtNoid::UiCommon::Settings:**
	- merge schema and value into an automatically generated dialog.

- [ ] **QtNoid::UiCommon::Yaml**: 
	- help the creation of a YAML script.
	- 

- [ ] **QtNoid::UiCommon::Compare**: rework from JsonYamlToJsonTestSuite
	- Given 2 folders
	- Compares files content and create a UI that can be used to manually updated changed files.
	- It opens also a compare text view to spot the differences

---
# Examples
## JsonYamlToJsonTestSuite
- [ ] Automatic test and report
- [ ] Show a message if the expected JSON and the calculated JSON are not equal
- [ ] Implement JSON to YAML
- [ ] Improve the double click command for FolderComboBox




---
# New Libraries
## QtNoid::UiLogger:
this is a library with all you need to get logger from a device, save them, merge, display, rotate log files, search and so on


## QtNoid::UiDisplay:
this is a library that handle image display:  ImageViewer with all functionality: Zoom, Pan, Keystone, Pixel value zoom, Histogram, Image Component, Histogram Stretching using CLAHE
	 **Keystone**: When a projector is tilted up, down, or sideways relative to the wall, the image stops being a perfect rectangle and becomes a **trapezoid** (narrower at one end, wider at the other). The term comes from its resemblance to the wedge-shaped keystone in stone arches.
Support for HEIC Images using a plugin: https://github.com/novomesk/qt-heic-image-plugin
## QtNoid::UiCommander:
this is a library with all widget and class necessary to play with files with a strong commitments on images:
- [ ] File Move/Copy/Rename/Marshal using pattern matching
- [ ] File preview as tiles
- [ ] File selection

## QtNoid::ImgCollection
Library to handle images as a collection creating a database of thumbnails, smart thumbnails, pre calculated preview
The resulting collection can be feed into UICommander or UI Display for a fast image browsing

## QtNoid::UiJson
Library to display JSON files with code highlighting
- [ ] Yaml / JSON UI editor
- [ ] Apply syntax highlighting
- [ ] Simplify creation using snippets


