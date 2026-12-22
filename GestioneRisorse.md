
Creo un percorso 
`:/TestData/`
in cui metto tutti i file e le relative cartelle che prendo da:
`/resources/TestData`
In questo modo non devo sapere in anticipo che set di test sono disponibili

E li inglobo usando il comando:
```cmake
# Get all files under /resources/TestData,
file(GLOB_RECURSE TESTDATA_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/TestData/*"
)

qt6_add_resources(${PROJECT_NAME} "TestData"
    PREFIX "/TestData"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources/TestData"
    FILES ${TESTDATA_FILES}
)
```

A questo punto posso recuperare tutti i file semplicemente controllando il contenuto di
`:/TestData`

Ci troverò 2 cartelle:
* Yaml2Json-test-suite
* yaml-test-suite

Quindi posso usare i loro nomi per creare automaticamente le voci di menu sotto a 
 --> Test
	 --> Generate Test Data
Poi quando invoco il menù vado a leggere tutti i file del percorso
Mostro una progress bar
Inizio la copia
--> Potrei creare una classe: File Marshaling Progress Bar...
	- Dato un set di file
	- Data una operazione da fare (copia / sposta / cancella)
	- Data una cartella di destinazione
	- Date alcune opzioni quali per esempio flattening / thousandGrouping
	- Mostra una finestra di dialogo con 
		- Progress bar / contatore / nome ultimo file processato
		- Pulsante Annulla
		- Pulsante OK quando l'operazione è stata completata
		- Magari anche una indicazione di byte / sec o dei file / sec


**A questo punto, la gestione dei file modificati si semplifica tantissimo dato che posso lavorare direttamente sulle cartelle di partenza, senza alcun riferimento al contenuto delle risorse.**

---

Dice il sommo

Per questo verso — cartella su disco che si riflette automaticamente nel file delle risorse — la soluzione giusta non è a runtime in C++, ma a livello di build con CMake: generare la lista dei file del `.qrc` da quello che c'è davvero nella cartella, invece di tenerla scritta a mano.

Ho controllato il tuo progetto: il target è `qt_add_executable(${PROJECT_NAME} ...)` con `CMAKE_AUTORCC ON`, e il `.qrc` attuale ha una sola sezione `<qresource prefix="/TestData">` con dentro, elencati a mano, tutti i file sia di `Txt2Json-test-suite` che di `yaml-test-suite` (3425 righe in tutto).

L'idea: togli dal `.qrc` i file sotto `Txt2Json-test-suite` (e se vuoi anche quelli di `yaml-test-suite`), e li generi invece con `file(GLOB_RECURSE ... CONFIGURE_DEPENDS)` + `qt6_add_resources()` in `CMakeLists.txt`. Così ogni file che aggiungi, togli o rinomini in quella cartella viene ripreso automaticamente al prossimo build, senza toccare il `.qrc`.

Nel `CMakeLists.txt`, dopo la definizione del target (`qt_add_executable(${PROJECT_NAME} ...)`), aggiungi:

cmake


```cmake
# Prende automaticamente tutti i file sotto resources/Txt2Json-test-suite,
# senza doverli elencare a mano nel .qrc
file(GLOB_RECURSE TXT2JSON_TESTDATA_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/Txt2Json-test-suite/*"
)

qt6_add_resources(${PROJECT_NAME} "Txt2JsonTestData"
    PREFIX "/TestData/Txt2Json-test-suite"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources/Txt2Json-test-suite"
    FILES ${TXT2JSON_TESTDATA_FILES}
)
```

`BASE` dice a Qt da dove togliere il percorso fisico, `PREFIX` cosa rimetterci al suo posto nel percorso virtuale: il risultato sono esattamente gli stessi percorsi `:/TestData/Txt2Json-test-suite/QtNoid-2.2.0/Array-001/===` che hai oggi, quindi `generateTestDataFromResource()` e tutto il resto del codice continuano a funzionare senza modifiche.

Poi, dal `JsonYamlToJsonTestSuite.qrc`, togli semplicemente tutte le righe `<file>Txt2Json-test-suite/...</file>` (restano solo quelle di `yaml-test-suite` e il file json nella sezione `/`), oppure fai lo stesso identico trattamento anche per `yaml-test-suite` con un secondo blocco `file(GLOB_RECURSE ...)` + `qt6_add_resources()`, e a quel punto il `.qrc` si riduce alla sola sezione `/` con `JsonYamlToJsonTestSuite.json`.

Un paio di cose da sapere:

- `CONFIGURE_DEPENDS` fa sì che CMake rilegga la cartella e riconfiguri il progetto ogni volta che lanci una build (con Ninja o Makefiles, i generatori che usa di solito Qt Creator) — quindi è "automatico" nel senso che non devi più editare il `.qrc` a mano, ma serve comunque una build per far ripartire la riconfigurazione, non è istantaneo mentre modifichi i file.
- Qt isola ogni `qt6_add_resources()` in un file `.qrc` generato internamente con un nome diverso da quello che gli passi come secondo argomento (es. `"Txt2JsonTestData"`), quindi puoi chiamarlo come preferisci, basta che non collida con altri resource name nello stesso target.

Sì — con `":"` ottieni il contenuto di **tutto** il filesystem virtuale delle risorse, non solo quello che definisci tu. Qt tratta `":"` come la radice dell'albero `:/`, quindi `QDirIterator`/`QDir` lo accettano come punto di partenza esattamente come farebbero con `":/"`, e `listPathRecursively` scendendo ricorsivamente ti elenca ogni file incorporato, a prescindere da quale `<qresource>` o quale chiamata a `qt6_add_resources()` lo abbia messo lì.

Questo significa che nel risultato trovi mescolati insieme:

- il file della sezione `/` del tuo `.qrc` originale (`:/JsonYamlToJsonTestSuite.json`),
- tutto `/TestData/...`, sia che venga dal `.qrc` statico sia che arrivi dai blocchi generati con `file(GLOB_RECURSE...)` + `qt6_add_resources()`,
- ed eventuali risorse incorporate da altre librerie linkate nello stesso eseguibile (se `QtNoidApp`, `QtNoidCommon`, `QtNoidJson` o `QtNoidUiCommon` avessero un proprio `.qrc` interno, comparirebbero anche quelle) — non è uno sguardo isolato al tuo `.qrc`, ma all'intero albero `:/` risultante nel programma finale.

Due cose da tenere a mente: `listPathRecursively` filtra solo i file (`QDir::Files`), quindi non vedi le "cartelle" virtuali, solo i percorsi completi dei file foglia; e con quasi 3500 voci nel tuo caso, va bene come dump di debug una tantum, ma non è il tipo di chiamata da lasciare in un percorso eseguito ad ogni avvio.