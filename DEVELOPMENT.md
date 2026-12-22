# QtNoid Development Status
> See also **[UserStories/RoadMap.md](UserStories/RoadMap.md)**

# Current Sprint (Sprint-005)


# Sprint Goals
* Create QtNoid::UiCommon::Settings that merge schema and value into an automatically generated dialog.
* Create a Settings Designer application that from a YAML input, create the schema, create the Config class, create json values, and generate Automatically the UI
 * QtNoid::UiCommon::About  Dialog that displays: library information, application folder, configuration file
 * initFullDialogGrabShortcut improve capability to grab modal dialog using the dialog title or the dialog object name for the destination file name.

# Library Hierarchy
* QtNoidCore
* QtNoidCommon
* QtNoidApp
* QtNoidUiCommon
* QtNoidJson





**Prima c'è un difetto della 2.2.0 da correggere.** `Parameter::schemaFromJson()` cancella il valore dei parametri senza `min` e `max`, se lo schema viene da `toJsonSchema()`. L'ho riprodotto con Qt 6.12.1 su una copia dei tuoi sorgenti: `5`, `"abc"` e `true` diventano tutti `nullptr`. La correzione è di due condizioni in `parameter.cpp`, righe 265 e 268. Sulla copia funziona, ma non ho eseguito la tua suite di test. Il codice è nel documento, da integrare se ti convince.