# QtNoid Development Status (Sprint-005)

> See also **[UserStories/RoadMap.md](UserStories/RoadMap.md)**
* [UiCommonSettingsRunner](#UiCommonSettingsRunner)
* [QtNoidUiCommon](#QtNoidUiCommon)
* [[CommentiDelSommo]]


## Sprint Goals
The main goal is the release of **QtNoid2 2.3.0** with the main focus on creating an automated Multi Page, Modal or Standalone Configuration dialog based on QtNoid::App::Config structure
Implementation details:
* Create QtNoid::UiCommon::ConfigWidget
	* that merge schema and value into an automatically generated dialog.
* Create QtNoid::UiCommon::ConfigDlg
	* used to show ConfigWidget as a modal dialog or a standalone dialog
Related enablers:
* Create an example application (UiCommonSettingsRunner) that:
	* from a YAML input editor, 
	* create the JSON schema, 
	* create the Config class from the schema
	* generate the UI using QtNoid::UiCommon::DlgConfig
	* makes the full stack dynamic so I can edit the YAML and see the resulting dialog
Other secondary implementations:
 * QtNoid::UiCommon::About Dialog that displays: library information, application folder, configuration file
 * QtNoid::UiCommon::HelpMarkDown: class that generate the help menu and link it into the help main menu and link it to F1
 * initFullDialogGrabShortcut improve capability to grab modal dialog using the dialog title or the dialog object name for the destination file name.

## Library Hierarchy
* QtNoidCore
* QtNoidCommon
* QtNoidApp
* QtNoidUiCommon
* QtNoidJson



# Ancillary
- [ ] Create a procedure to start a new sprint
	- [ ] Rename the old DEVELOPMENT adding the revision number
	- [ ] Create a new branch calling it Sprint-xxx
- [ ] Update the BUILD-INSTRUCTIONS
	- [ ] merge info from DEVELOPMENT-2.2.0
- [ ] Rework di autoUpToExaByte() per usare il metodo nativo locale.formattedDataSize(qint64(bytesPerSecond), 1, QLocale::DataSizeSIFormat)));



# QtNoidUiCommon
- [ ] **QtNoid::UiCommon::ParametersPageWidget**
	- [ ] Serve per rappresentare tutti i parametri di una pagina
	- [ ] Usare una Scroll area per svincolare la dimensione del widget dal numero di parametri.
	- [ ] Inserire il filtro in cima alla pagina, se la lista supera un certo numero di parametri
	- [ ] Per ogni parametro
		- [ ] Creare una implementazione diversa basata sul tipo di dato
		- [ ] Mettere una piccola i nel caso in cui ci sia il tooltip
		- [ ] Gestire i tooltip in formato markdown
		- [ ] Inserire un pulsante per rimettere il valore iniziale, prima della modifica
		- [ ] Se il parametro è modificato, metto in bold con asterisco

- [ ] **QtNoid::UiCommon::ParametersPageDlg**
	- [ ] è un wrapper di ParametersPageWidget allo scopo di visualizzarla stand alone o modale
	- [ ] Aggiunge i pulsanti Ok, Cancel, Apply

- [ ] **QtNoid::UiCommon::ConfigWidget**
	* [ ] Creato mockup
	* [ ] Mostra description in alto, come prima cosa
	* [ ] Scompone lo schema in pagine
	* [ ] Fa il rendering delle singole pagine dentro a dei tab
	* [ ] Mostra il tab container con i caption a lato sinistro.
	* [ ] Se un parametro viene modificato in uno dei tab, allora il titolo viene marcato in bold

- [ ] **QtNoid::UiCommon::ConfigDlg**
	* [ ] Crea mockup partendo da ConfigWidget
	* [ ] Testalo nell'esempio QtNoidUiCommonConfigDlgRunner
	* Prende lo schema, e usa il campo label per il titolo del widget
	* used to show ConfigWidget as a modal dialog or a standalone dialog

- [ ] **QtNoid::UiCommon::FileCopyProgressWidget / Dlg ==🔴da fare==
	- [x] Semplice classe per fare la copia di un gruppo di file con progress bar, pausa, continua
	- [x] Creata partendo da CopyProgressDialog
	- [x] Rimpiazzare uso in JsonYamlToJsonTestSuite
	- [x] Collega FileCopyProgressDlg a appConfig in modo da gestire dimensione e posizione
	- [x] Aggiornamento 2 volte al secondo
	- [x] usare 1024 byte e non 1000
	- [ ] Creare la form modale per gestirla come è adesso.
	- [ ] Creare la form e gestirla come una finestra di dialogo libera
		- [ ] Integrare il widget nella form
		- [ ] Esporre il ref all'oggetto widget interno
		- [ ] Cancellare la vecchia implementazione
	- [ ] Controllare e rivedere il test
		- [ ] FileCopyProgressWidget
		- [ ] FileCopyProgressDlg
	- [ ] Creare la documentazione
		- [ ] FileCopyProgressWidget
		- [ ] FileCopyProgressDlg
	- [ ] Know Issue
		- [ ] Inserire nota: funziona bene per piccoli file, su percorsi locali

- [x] **QtNoid::UiCommon::EmbeddedMdHelpDlg**
	- [x] Facciamo una dialog che legge i file md da una cartella 
	- [x] Solo come dialog
	- [x] Mark Down viewer for documentation with hyperlink triggering web browser
	- [x] This should be able to read a file from application compiled resources.
	- [x] This is perfect to create an help file connected to F1.
	- [x] Controllare implementazione
	- [x] Controllare i test 
	- [x] Integrare in QtNoidUiCommonConfigDlgRunner

# QtNoid::UiCommon::AboutDlg ==🔴da fare==
Creare una classe di libreria per mostrare la AboutDlg. Per il momento molto semplice, poi vedremo di aggiungere informazioni
- [ ] Copia AboutDlg di QtNoid::UiCommon::FileCopyProgressDlg Basic Usage
	- [ ] Aggiungi comando per aprire il file di configurazione con un editor di sistema
	- [ ] Aggiungi comando per aprire cartella in cui sta eseguendo
	- [ ] Crea il test
	- [ ] Crea la documentazione
	- [ ] Inserisci uno screenshot per windows
	- [ ] Inserirsci uno screenshot per macOS

# QtNoid::UiCommon::ConfigDlg RoadBlocks
-> come si implementa la classe da usare per editare il valore?
	- Posso specificarla nello schema?
	- Posso fare una sottoclasse di parameters, che è specializzata in base al tipo di dato? 
		- Integer
		- Float
		- Data e ora
		- Colore
		- DropDown List (per esempio per selezionare la lingua da una lista, oppure per selezionare un terminatore di stringa da una lista)
		- Un editor di caratteri ascii con tanto di tabella da cui pescare
		- Font (quindi una stringa con Font Name size, ma che poi apre il font editor e mi visualizza il test con il font selezionato)
		- Indirizzo IPv4 (quindi con 4 campi numerici tra 0:255) che poi va bene anche per le maschere
		- E se fosse la porta di una connessione IP?
		- Una cartella, che pertanto mi permette di aprire una dialog per selezionarla
		- Un file che di nuovo poi permette di selezionarlo tramite il solito file->Open
		- Un Comando, per esempio per controllare se c'è una versione aggiornata di un software, oppure che apre un sottomenu avanzato
		- Una checkbox che può solo essere vero / falso / disattivato
		- E se fosse una tabella di valori in cui selezionare solo alcune righe (ad esempio seleziono solo un set di colonne in una view da database)
		- E se fosse una txt box che mi mostra un indirizzo e-mail
		- E se fosse una txt box che mi mostra un indirizzo web
		- E se fosse la rappresentazione di un angolo, con un supporto grafico del tipo: voglio una tacca ogni 30 gradi o ogni 90°
		- Un numero intero con il separatore delle migliaia
		- Una valuta con la sua unità di misura e le sue regole sul numero di cifre dopo la virgola.
		- E se ci fosse bisogno di uno slider? Con tanto di casella per editare il valore corrente a mano?
		- E se fosse un campo in cui seleziono più di un parametro da una dropdown list, come per esempio un elenco di possibili filtri 
		- E se volessi configurare HotKeys ovvero una lista di shortcut? Tipo Ctrl+Shift+P
		- 
# QtNoid::Json ==🔴da fare==
- [ ] Creare il metodo che fa da JSON a YAML
- [ ] Aggiornare esempio JsonYaml2JsonTestSuite
- [ ] Aggiornare test
- [ ] Aggiornare documentazione

# Examples
## QtNoid::UiCommon::FileCopyProgressDlg Basic Usage - ==🔴da fare==
Creare un esempio che mostri come si usa FileCopyProgress sia nella forma dialog che nella forma Widget.
L'esempio deve creare una serie impostabile a piacere di cartelle su più livelli e di files nelle varie cartelle.
Deve essere possibile decidere la dimensione di ogni file
Poi faccio partire la copia, usando il widget e usando un path di destinazione stabilito, oppure uno a piacere, per provare ad esempio la copia da disco a USB
Volendo, devo poter fare la copia usando la finestra modale.
- [x] Creo il progetto 
- [x] Creo l'help e lo collego
- [x] Creo la struttura base
	- [x] Creazione screenshot
	- [x] Salvataggio delle impostazioni
	- [x] Creo Help e user guide
	- [x] About
	- [x] About Qt
	- [x] Menu development
- [x] Menù test
- [x] Includo il widget 
- [ ] Creo GUI con i vari parametri
	- [x] test path
		- [x] Restore delle ultime cartelle usate
		- [x] SaveToAppConfig delle ultime cartelle usate
	- [x] File Size
	- [x] File Count
	- [x] Folder Count
	- [x] Folder Depth
	- [x] Controllare che ci sia abbastanza spazio per la copia (x2) quando creo la cartella di test
	- [x] Salvare i parametri nel file di configurazione
	- [x] Comando per attivare copia widget
		- [x] Se nascondo il widget, cosa succede alla copia? 
			- [x] Si ferma? - Perchè?
			- [x] Inserire richiesta conferma stop copia
	- [ ] Comando per attivare copia Dialog
	- [ ] Comando per attivare copia Dialog Modale
	- [ ] Testare su macOS
	- [ ] Aggiornare Help
		- [ ] Aggiornare descrizione
		- [ ] Inserire screenshot aggiornato Windows
	- [ ] Aggiornare doc
		- [ ] Inserire screenshot windows
		- [ ] Inserire screenshot macOs
- [x] Menu File
	- [x] Inserire la Recent Folder List usando il modulo di libreria
- [ ] Eventualmente
	- [ ] Se creo la classe FolderComboBox, allora la devo inserire nell'esempio




## QtNoid::UiCommon::ConfigDlg Runner - App Scaffolding - ==🔴in progress==
- [x] Rinomina in QtNoidUiCommonConfigDlgRunner
- [x] Screenshot
- [x] AppConfig
	- [x] Salvataggio file configurazione
	- [x] Restore da file configurazione
	- [x] Creazione file configurazione exnovo
	- [x] Inserire fileConfigurazione in file risorse
- [x] Barra di stato
	- [x] Metodo per scrivere sulla barra di stato
- [ ] Menù
	- [x] File New
	- [x] File Open
	- [x] File Save
	- [x] File Save As
	- [x] Recent files
	- [x] Development Menu
	- [x] Pagina Help (da aggiungere alla libreria)
	- [ ] Test
		- [x] Crea un contenitore per le risorse
		- [x] Generate sample
		- [x] Open Sample Folder
		- [ ] Show Pref Dialog
		- [x] Apply YAML
	- [ ] Menu Build
		- [ ] Manca la conversione da JSON a YAML
		- [ ] Insert Parameter (parziale)
		- [ ] Insert ParamtersPage  (parziale)
		- [ ] Insert Config  (parziale)
	- [ ] Menu Help
		- [x] User Guide
		- [ ] About
		- [ ] About Qt
- [ ] Main Dialog
	- [x] Attiva flag YAML modificato
	- [x] Query per scaricare modifiche prima FileOpen
	- [x] Query per scaricare le modifiche prima di File New
	- [x] Pulsante / Menù Apply (Ctrl+R )
	- [x] Voglio il nome del file corrente nel caption della form (solo file name)
	- [x] Voglio la query prima di chiudere l'applicazione per controllare che non ci siano modifiche.

## QtNoid::UiCommon::ConfigDlg Runner - Config Editing
- [ ] EditorWidget - solo per l'esempio, per il momento
	- [ ] Inserisco Comandi da tastiera
	- [ ] Intercetta il tab e lo customizza
	- [ ] Ctrl+Backspace cancella tutta una riga
	- [ ] Mostra il numero di riga
	- [ ] Quando seleziono più righe e premo tab, tutte le righe si spostano
- [ ] EditorWidgetYaml
	- [ ] Creo una classe a parte per editare YAML
	- [ ] Inserisco il tab di 2 caratteri
	- [ ] Syntax highlight?
