# QtNoid Development Status

> See also **[UserStories/RoadMap.md](UserStories/RoadMap.md)**
>
> See also **[QtNoidJson - DEV](#qtnoidjson-dev)**
> 
> See also [**Gestione Risorse**](GestioneRisorse.md)
> Punti aperti trovati dal [SOMMO[[sommo]]]()
> [[sommo]]



# Current Sprint (Sprint-004)

# Sprint Goals
- Implementation of the QtNoid::Yaml2Json library: 
     - this the first implementation
     - Main goal is to handle all YAML Suite test without crash.     
- Implementation of QtNoid::App::Config class from Parameters
- Implementation of appConfig global instance 
- Implementation of QtNoid::App::Development class to help the application    development
- Implementation of `QtNoid::UiCommon::Core` class with just 2 methods: `restoreComboBoxTextItems() saveComboBoxTextItems()`
- Review of Parameter / ParametersPage after deriving Config / ConfigFile / ConfigGlobal
- New release using Qt 5.12.1
- Release of QtNoid2 version 2.2.0

# Library Hierarchy
* QtNoidCore
* QtNoidCommon
* QtNoidApp
* QtNoidUiCommon
* QtNoidJson



# Progress Status

- [x] Controllo di tutti i progetti Documentazione
- [x] Revisione QtNoid::App::Parameter
- [x] Rinominare la classe ParameterList in ParametersPage per renderla più comprensibile

- [x] Esempio **QtNoid Core Basic Usage** 
	**[QtNoidCoreBasicUsage](Examples/CoreBasicUsage/doc/QtNoidCoreBasicUsage.md)**
	- [x] Aggiornare screenshot macOS
- [x] Esempio **QtNoid::Common Basic Usage**  
	- [x] Dialog review with testing for relative and absolute path
	- [x] Form Geometry stored in JSON
	- [x] Recent folder list stored
	- [x] Example documentation
	- [x] Screenshot Win11
	- [x] Inserire save restore combo box
	- [x] Aggiornare screenshot macOS

- [x] Esempio **QtNoid Common Text Basic Usage
	[QtNoidCommonTextBasicUsage](Examples/CommonTextBasicUsage/doc/QtNoidCommonTextBasicUsage.md)**
	- [x] Creare esempio per QtNoid::Common::Text Basic Usage
	- [x] `tokenize()`
	- [x] `convertToCamelCase()`
	- [x] `convertToSnakeCase()`
	- [x] Inserire Screenshot Win11
	- [x] Aggiornare Doc
	- [x] Inserire screenshot macOS

- [x] Esempio **QtNoid App Core Basic Usage**  [QtNoidAppCoreBasicUsage](Examples/AppCoreBasicUsage/doc/QtNoidAppCoreBasicUsage.md)
	- [x] update to support the new `appExeOrAppBundleDirPath()` API
	- [x] Aggiornare UI
	- [x] Update labels using bold 
	- [x] Update Screenshot win11
	- [x] Aggiornare Doc
	- [x] Aggiornare screenshot macOS

- [x] Esempio **QtNoid App Parameter Basic Usage [QtNoidAppParameterBasicUsage](Examples/AppParameterBasicUsage/doc/QtNoidAppParameterBasicUsage.md)**
	- [x] Fare in modo che la modifica al preset salvi la configurazione nel json
	- [x] Modificare la funzione updateStatusBar() per gestire messaggio e value
	- [x] Log rivisto per renderlo più intelleggibile
	- [x] Creare il test per segnale changed()
	- [x] automatizzareJSON
	- [x] Documentare changed() e spiegare il consolidamento dei messaggi in uno solo
	- [x] Aggiornare UI
	- [x] rendere automatica generazione del JSON usando un nuovo evento della classe Parameter che mi notifica quando qualcosa cambia.
	- [x] Aggiornare Doc
	- [x] Aggiornare screenshot macOS

- [x] Esempio **QtNoid App ParametersPage Basic Usage 
    [QtNoidAppParametersPageBasicUsage](Examples/AppParametersPageBasicUsage/doc/QtNoidAppParametersPageBasicUsage.md)
	- [x] Aggiornare UI
	- [x] Aggiornare documentazione
	- [x] Aggiornare screenshot Win11
	- [x] Aggiornare screenshot macOS

- [x] Esempio **QtNoid App ParametersPage Benchmark** [QtNoidAppParametersPageBenchmark](Examples/AppParametersPageBenchmark/doc/QtNoidAppParametersPageBenchmark.md)
	- [x] Aggiornare UI
	- [x] Scrivere la documentazione
	- [x] Screenshot Win11
	- [x] Screenshot macOS

* [x] Libreria **`QtNoidCore`**
	* [x] Check again

* [x] Libreria **`QtNoidCommon`**
	- [x] Classe **`QtNoid::Common::Text`** 
	     - [x] `TestQtNoidCommonText::testTokenizeJsonArray()` adding more test cases with string or a mixture of strings and numbers  (mixed types array)
	- [x] class **`QtNoid::Common::File`** [QtnoidCommonFile](QtNoidCommon/doc/QtnoidCommonFile.md)
	     - [x] listPathRecursively() converted to static to simplify usage
	     - [x] listPathRecursively(): optimization for speed
	     - [x] create listSubPathRecursively() to return relative path
	     - [x] Doc for listSubPathRecursively()
	     - [x] Test for listSubPathRecursively()
	     - [x] readAsString() to simplify reading a text file and feed it into a QPlainText
	     - [x] readAsString() -> Scrivere doc
	     - [x] readAsString() -> Scrivere test
	     - [x] rivedere readAsString(folder, fileName): implementandola come SaveAsTextFIle
		     - [x] scrivere il test
		     - [x] scrivere la documentazione
		     - [x] rework YamlToJsonTestSuite
	     - [x] rivedere readAsStringList(folder, fileName): implementandola come SaveAsTextFIle
		     - [x] scrivere il test
		     - [x] scrivere la documentazione
		     - [x] eventuale rework se qualche esempio la usa
	     - [x] resolveAndPrepareFilePath nuova funzione pubblica
	     - [x] resolveAndPrepareFilePath documentare
	     - [x] resolveAndPrepareFilePath testare
	     - [x] riscrivi saveAsTextFile usando QSaveFile file(fileName); per usare file temporaneo e poi commit.
	     - [x] `QString tryToGetSubFolderOfAppFolder(const QString &subPath);` calcolo percorso relativo se possibile oppure restituisce  il percorso originale
		 - [x] `QString tryToGetSubFolderOf(const QString &mainPath, const QString &subPath);` prova a calcolare percorso relativo se possibile oppure restituisce  il percorso originale
		 - [x] `QString tryToGetSubFolderOfAppFolder(const QDir mainDir, const QString &subPath);` calcolo percorso relativo se possibile oppure restituisce  il percorso originale
		 - [x] Rework di FolderComboBox in JsonYamlToJsonTestSuite per usare il nuovo metodo
		 - [x] Elimina le vecchie API `tryToGetSubFolderOfAppFolder`

- [x] Libreria **`QtNoidApp`**
	- [x] Aggiungere la dipendenza da `QtNoidCommon`
	- [x] Classe **`QtNoid::App::Core`** [QtNoidAppCore](QtNoidApp/doc/QtNoidAppCore.md)
	     - [x] Rename QtNoid::App::Settings to QtNoid::App::Core
	     - [x] appExeOrAppBundleDirPath();
	     - [x] appExeOrAppBundleFilePath();
	     - [x] Core::appExeOrAppBundlePathAsDir() - Servirebbe la versione che restituisce QDir in modo da semplificare il calcolo dei percorsi.
		     - [x] Codice
		     - [x] Rework di tutti gli altri usi
		     - [x] Test
		     - [x] Documentazione
	     - [x] filePathAsAppSibling() not correct under macOs
	     - [x] doc appExeOrAppBundleDirPath
	     - [x] doc update for appExeOrAppBundleFilePath
	     - [x] test for appExeOrAppBundleDirPath
	     - [x] test update for appExeOrAppBundleFilePath
	     - [x] fullDialogGrab: now returns QImage and fix the QColorSpace          
	     - [x] mainWindowFromWidget(): reference instead of pointer version
	     - [x] groupNameFromObjectOrClass(): reference instead of pointer version
	     - [x] check Core Documentation
		 - [x] test di `mainWindowFromWidget()`: reference instead of pointer version
		 - [x] test di `groupNameFromObjectOrClass()`: reference instead of pointer version

	- [x] Classe  **`QtNoid::App::Paramter`** 
		- [x] all json names should be camelCase lowercase
		- [x] check all properties are in the JsonSchema
		- [x] check all properties are in the << Debug operator
		- [x] check Parameter Documentation
	- [x] Classe **`QtNoid::App::ParamtersPage`**
		- [x] Rename from **`ParameterList`** to **`ParametersPage`** 
		- [x] add the visible flag 
		- [x] test description in schema 
		- [x] test description from schema 
		- [x] test tooltip in schema 
		- [x] test tooltip from schema
		- [x] all json names should be camelCase lowercase
		- [x] add uniqueId
		- [x] test uniqueId
		- [x] test for QDebug operator
		- [x] test tooltip and all parameters are in Debug()
		- [x] test signal nameEdited(old, new)
		- [x] test signal visibleChanged
		- [x] count should be bindable
		- [x] check ParameterList Documentation
		- [x] Inserire segnale `changed()`
		- [x] Inserire segnale `aboutToBeDestroyed()`
	- [x] Classe **`QtNoid::App::Config`**
		- [x] uniqueId for Parameter starts from 20
	    - [x] Add valueAsInt
	    - [x] Add valueAsDouble
	    - [x] Add valueAsString
	    - [x] Add valueAsStringList
	    - [x] Add valueAsBool
	    - [x] change value to restore (restoreAsBool) 
	    - [x] addRecentFile
	    - [x] clearRecentFiles
	    - [x] restoreRecentFiles
	    - [x] remove s_nextUniqueId because it is in ParameterList
	    - [x] add tooltip
	    - [x] all json names should be camelCase lowercase
	    - [x] test Config Debug Output 
	    - [x] check implementation of class Config
	    - [x] class Config Test
	    - [x] test tooltip in schema
	    - [x] test description in schema
	    - [x] test for Config &operator<<(ParameterList& page)
	    - [x] test Parameter::nameEdited / ParameterList::nameEdited to keep names in sync
	    - [x] count should be bindable
	    - [x] add iterator and reverse iterator for Config
	    - [x] restoreComboBoxTextItems
	    - [x] saveComboBoxTextItems
	    - [x] class Config Documentation
		- [x] Studiare la classe Config
		- [x] Inserire Label
		- [x] Inseire UniqueID
		- [x] isValueChanged
		- [x] Inserire changed()
		- [x] aboutToBeDestroyed()
		- [x] Aggiornare la documentazione di Config
		- [x] C'è un test che fallisce
		- [x] Non mi piace changed(). Cambiare la gestione usando un contatore di modifiche
		- [x] Chi lo resetta questo contatore? Posso evitare di mantenere il valore di default? Oppure avrebbe senso dato che potrei gestire il comando Annulla e aggiungere un metodo tipo ResetToDefault?
		- [x] Paramter
		- [x] ParamtersPage
		- [x] Config
		- [x] Non vedo il meccanismo con il contatore delle modifiche
		- [x] saveValue (qsizetype)  / restoreAsQSizeType()
			- [x] Implementazione
			- [x] sistemare i test per la coppia
			- [x] sistemare la documentazione per la coppia
		- [x] eliminare `restoreRecentFiles()`
		- [x] eliminare `clearRecentFiles()`
		- [x] eliminare `addRecentFile()`
	
	- [x] Classe **`QtNoid::App::ConfigFile`**
		- [x] class **ConfigFile** as an extension of Config
		- [x] load / save configuration 
		- [x] class ConfigFile test     
		- [x] test Debug() function for ConfigFile (to be implemented) 
		- [x] new event on a new file loaded (fileLoaded())
		- [x] Inserire signal per il caso errore di caricamento file
		- [x] Creare il test per fileLoadError()
		- [x] Sistemare la documentazione
		- [x] Creare il test per bindableFileName()
		- [x] Controllo generale
		- [x] Controllo dei test
		- [x] Controllo documentazione
	- [x] Classe **`QtNoid::App::ConfigGlobal`**: static wrapper for a singleton Config
		- [x] appConfig macro for easy access
		- [x] class GlobalConfig test
		- [x] class GlobalConfig Documentation
		- [x] Controllo generale
		- [x] Controllo dei test
		- [x] Controllo documentazione
	- [x] Classe **`QtNoid::App::Development`**
		- [x] move initFullDialogGrabShortcut to Development  
		- [x] initFullDialogGrabShortcut(): 
			- [x] Add -windows and -macOs to the screenshot and update doc
	        - [x] fix keySequence usage
	        - [x] Add a test that verify the keysequence are correct
	        - [x] update to handle also a filepath     
	        - [x] update handling for macOs destination path
	        - [x] update handling multiple screenshot using autoNaming().
		- [x] initFullDialogGrabShortcut() - codice
		- [x] initFullDialogGrabShortcut() - test
		- [x] initFullDialogGrabShortcut() - documentazione
		- [x] saveConfigToProject() -> Copy current configuration file into resources 
	        - [x] Method implementation
	        - [x] `createSaveCurrentConfigToProjectMenuAction`: rinominato metodo per creare menu che salva il file di configurazione nelle risorse del progetto. Sistemati anche alcuni malfunzionamenti
			 - [x] Method implementation
			 - [x] Aggiornamento implementazione
	         - [x] Method test
             - [x] Method doc  
		 - [x] initConfigFromResources -> init application config file from resources
			 - [x] rinominata in `createInitConfigFromResourcesMenuAction()`
			 - [x] Controllo / Aggiornamento implementazione
			 - [x] Controllo dei test
			 - [x] Controllo documentazione
			 - [x] Rivedere il salvatagio usando QSaveFile e provare il file prima di cancellare il vecchio. Potrei anche mostrare un pop-up per segnalare che tutto è andato bene o che c'è stato un errore

- [x] Libreria **`QtNoidUiCommon`**
	- [x] classe **`QtNoid::UiCommon::Core`** 
		- [x] Documentare `restoreComboBoxTextItems()` 
		- [x] Documentare `saveComboBoxTextItems()` 
		* [x] `restoreComboBoxTextItems()` clean for duplicated items
	* [x] classe **`QtNoid::UiCommon::RecentFiles`** 
		* [x] Creo progetto
		* [x] Creto test
		* [x] Creo pagina documentazione
		* [x] Costruttore che parte da una QMainWindow
		* [x] Inserisce il menù RecentFiles
		* [x] Poi legge la lista da un json
		* [x] Scrive la lista in un json
		* [x] emette un signal quando un elemento viene selezionato 
		* [x] aggiorna la lista quando viene inserito un nuovo file, che diventa il primo della lista e poi controlla che il file non fosse già presente e controlla che la lunghezza della lista sia di ... 10 elementi
		* [x] inserire setter/getter per numero di elementi della lista

- [x]  Libreria **`QtNoidJson`**
	- [x] Rimuovere Txt2Json
	- [x] Rimuovere JSON Txt2Json Basic Usage example
	- [x] QtNoidJson.md - aggiungere pagina per Yaml2Json
	- [x] Incorporare rapidyaml come libreria


# QtNoidJson

# YAML to JSON test suite example
- [x] Scaffolding
	- [x] Store all the yaml suite in a config file and add a method to
	          generate in the installation folder
	- [x] App Configuration management using QtNoid::App::Config (appConfig)
	     - [x] Save/Restore Geometry
	     - [x] Save restore recent file
	- [x] Add the screenshot command
	- [x] Add the debug menu that can save current config to app resources?
	- [x] Restore app config file from resources, the first time.
	- [x] Save Dataset command and dialog
	- [x] Ctrl+S to save
	- [x] Ctrl+J to convert to Json
	- [x] Create new Dataset command and dialog

- [x] Development of **QtNoid::Json::Yaml2Json JsonYamlToJsonTestSuite**
	- [x] Sistemare save / restore dei parametri iniziali
	- [x] Inserire Tab per selezionale modalità file o collection
		- [x] Crea il tab
		- [x] Salva / recupera la configurazione
		- [x] Attiva il salvataggio del file singolo
		- [x] Cambia menu da load Yaml a load single file
		- [x] Sincronizza contenuto pannelli con contenuto tab source
		- [x] sistemare l'attivazione del file usato l'ultima volta
		- [x] Mostrare il tab di errore se la conversione è fallita o il tab JSON se ha successo
	- [x] Sistemare la gestione della libreria di test
		- [x] Gestire il caricamento in fase di startup
		- [x] Quando clicco su collection carico il test selezionato
		- [x] Mostrare expected error se il file è presente nel test
		- [x] updateUI_loadYamlFile: divedere in due parti con updateUI_loadExpectedFiles
		- [x] updateUI_yamlInput(loadSingleFile(path)); servono o posso collassare su updateUI_loadYamlFile()?
		- [x] Sistema file->Load single file
		- [x] updateUI_statusBar() semplificare e rimuovere il calcolo del percorso spostandolo la responsabilità sul chiamanante
		- [x] yamlStatusBarMsgFromCollectionList sbaglia il calcolo
		- [x] C'è un problema con il marker del file modificato `[*] [*]`
		- [x] Gestire il salvataggio del file yaml usando saveAsTextFile(...)
		- [x] Gestire il caso del YAML modificato, con un pop-up per fare save delle modifiche
			- [x] Per il cambio tab
			- [x] per il caso file-openYaml
			- [x] per il caso doppi click sulla cartella
			- [x] per il caso prev / next
			- [x] per la selezione di un file dalla lista dei files
			- [x] per la selezione di un recent file
	- [x] Usare la nuova classe QtNoid::UiCommon::RecentFiles
	- [x] `createSaveConfigToProjectMenuAction`: rinominato metodo per creare menu che salva il file di configurazione nelle risorse del progetto. Sistemati anche alcuni malfunzionamenti
	- [x] createInitConfigFromResourcesMenuAction: controllo generale della funzione che altro non è che initConfigFromResources rinominata
	- [x] Migliorare il calcolo della cartella base della libreria rendendola invariante rispetto alla selezione. (la prima cartella che ne contiene più di una, oppure una cartella sopra i singoli file)
	- [x] Segnala che il test va salvato se modifico uno dei campi (descrizione, Input, Expected, )
	- [x] Sistemare il salvataggio dei dati in modo da salvare tutti gli elementi della collezione. Se il file errore è vuoto, cancellare il file. Descrivere le operazioni da fare nella finestra di dialogo.
		- [x] Finire di testare il comando che salva un dataset
		- [x] creare il menu e ctrl+s che funziona a seconda del source selezionato
		- [x] Aggiornare flag testo modificato per tutti i campi
		- [x] Se creo un nuovo dataset, devo caricarlo nella form principale
		- [x] Salvare config form per il salvataggio
	- [x] Spostare i ... alla fine della selezione cartella con la collection
	- [x] Sistemare i tooltip dei pulsanti che salvano file singolo o collezione
	- [x] Controllo generale per cercare errori
	- [x] Save Test Dataset
		- [x] Gestire il caso in cui in Save Test Dataset viene selezionata una cartella che non è figlia del percorso base. Va messo un errore.
		- [x] Inserire pulsante select all
	- [x] "D:/TestPoste/Nuova cartella" come mai non va? Mancava il caso del path assoluto
	- [x] Comando per creare un nuovo dataset
		- [x] Creare struttura per New, e per SaveAs
		- [x] Implementare New per singolo YAML
		- [x] Implementare SaveAs per singolo YAML
		- [x] Form per creare un nuovo dataset
			- [x] Implementare selezione root folder
			- [x] Implementare selezione test folder 
			- [x] Attivare il pulsante OK solo se c'è una cartella per Test Folder
			- [x] Possibilità di inserire a mano test folder
			- [x] Aggiornamento main dialog con il nuovo test appena creato
		- [x] Quando premo OK e chiudo:
			- [x] pulisco tutti i campi correnti
			- [x] Recupero la descrizione e la salvo
			- [x] Recupero yaml e lo salvo
			- [x] Imposto il path nel main
	- [x] Rivedere gestione risorse in modo automatico
		- [x] Cambiare il path usando TestData
		- [x] Caricare i file in modo automatico nelle risorse
		- [x] Generare il menu in modo dinamico in base alle cartelle in TestData
	- [x] Form per fare la copia in modo interattivo
		- [x] Migliorare estrazione risorse mettendo magari una dialog per mostrare i progressi
		- [x] Creare finestra di dialogo
	- [x] Form per il confronto file modificati
		- [x] Usare FolderCombobox come source folder
		- [x] Scrivere source folder / destination folder in bold
		- [x] Inserire filtro solo file diversi
		- [x] Mettere le intestazioni della tabella in bold per renderle più leggibili
		- [x] Gestire il caso cancellazione ovvero dal lato del file esistente orfano mettere ->x come comando per cancellarlo
		- [x] Gestire il file compare nel caso in cui il file sia solo da un lato aprendo solo il file esistente, mentre adesso non apre niente
	- [x] Implementare il caso in cui voglio cancellare un test case. 
	- [x] Implementare cancellazione di un yaml file singolo
	- [x] Gestione Help
		- [x] Creazione automatica risorse dalla cartella
		- [x] Creazione file user guide .md
		- [x] Integrazione nel visualizzatore
		- [x] Generare una classe per visualizzare file md
		- [x] Aggiornare screenshot usando modalità release
	- [x] C'è un problema con il calcolo del path quando creo un nuovo  test set.
- [x] Documentation of **QtNoid::Json::Yaml2Json JsonYamlToJsonTestSuite**
	- [x] Creare screenshot Win11
	- [x] Creare screenshot macOS
	- [x] Aggiornare doc QtNoidJsonYamlToJsonTestSuite.md in modo che sia allineato con gli altri esempi.

## Testing JsonYamlToJsonTestSuite con macOS
- [x] Non va il refine del JsonYamlToJsonTestSuite
- [x] Sistemare config default per il single file
- [x] Creare un esempio base per il single file
- [x] Non va il calcolo del path relativo per SingleFile

# Final analysis 
- [x] There is an error with QtNoid::App::Config, in the constructor using JSON and Schema. Since schema is applied before value, read only values are always empty.
- [x] Risolto problema di ricerca dati - finire di sistemare i warnings
- [x] ![](Pasted%20image%2020261209132841.png)
- [x] Risolvere il problema numero 7
- [x] Imposta la versione minima di macOS da usare per le applicazioni. Deve essere allineata a quella richiesta da Qt
	set(CMAKE_OSX_DEPLOYMENT_TARGET "14.4" CACHE STRING "Minimum macOS version")
 
## Fixing  for release
- [x] Eseguibili esempio non funzionano con macOS
	- [x] Rivedere tutti i cmake degli esempi mettendo un gruppo per apple
	- [x] Ottimizzare esempi rimuovendo LIBRARY da install TARGETS
- [x] Creo un flag per attivare / disattivare installazione degli eseguibili
- [x] Semplificare cmake degli esempi creando una funzione per install
- [x] Rendere tutti gli esempi compilabili standalone
- [ ] Rework per copiare le librerie anche nela cartella release assieme agli esempi per semplificare il rilascio.
- [x] C'è un problema con Spikes. L'exe viene copiato in libreria, sistemare




---


# Release Drafting
- [x] Align Version from `QtNoidCoreVersion.h` with `TestQtNoidCore::testVersion() / testBuildInfo()`
- [x] Check the `LEGAL_COPYRIGHT` year
- [x] Doc update
- [x] Clean-up all examples from build folders
- [ ] Archive the DEVELOPMENT doc renaming it to DEVELOPMENT_2.2.0

- [x] Update CLOC Report
	- [x] Update the CLOC-Report.bat updating scanned folders and adding new libraries
	- [x] Update the CLOC executable
	- [x] Run the CLOC-Report.bat and update CLOC-REPORT.md
	- [x] Merge CLOC-Report.txt into CLOC-REPORT.md

- [x] Update the ReleaseNotes.txt
- [ ] Build verification Win: 
	- [x] Cancel the build folder
	- [x] Cancel the Release/QtNoid_2_* folder
	- [x] Cancel the library folder
		- [x] Win Build from scratch for both Debug and Release
- [ ] Build verification macOS: 
	- [ ] Cancel the build folder
	- [ ] Cancel the Release/QtNoid_2_* folder
	- [ ] Cancel the library folder
		- [ ] macOS Build from scratch for both Debug and Release

- [ ] Test verification
	- [ ] Run test for both Debug and Release

- [ ] Examples verification
	- [ ] Run all example from the release folder under Win
	- [ ] Run all example from the release folder under macOS

- [ ] Create artifacts:
	- [x] Under the QtNoid_2_2_0_Win_Qt_6_12_1_llvm_mingw_64_bit
		- [x] Zip the library folder QtNoid_2_2_0_Lib_Win with 7z
		- [x] Zip the QtNoid_2_2_0_Examples_Win with 7z
	- [ ] Under the QtNoid_2_2_0_macOS_Qt_6_12_1_llvm_mingw_64_bit
		- [ ] Zip the library folder QtNoid_2_2_0_Lib_macOS with 7z
		- [ ] Zip the QtNoid_2_2_0_Examples_macOS with 7z
- [ ] GitHub Pull Request
	- [ ] Attach artifacts 7z to GitHub release assets
		- [ ] QtNoid_2_2_0_Examples_Win.7z -> 20.4 MB
		- [ ] QtNoid_2_2_0_Lib_Win.7z -> 2.30 MB
		- [ ] QNoid Examples Win.7z
		- [ ] QtNoid Examples macOS.7z
		- [ ] ReleaseNotes.txt -> 2.90 kB
    
    
