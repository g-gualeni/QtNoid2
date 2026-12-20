

Fatto — ho lanciato 5 revisioni parallele (QtNoidCore+Common, QtNoidApp+UiCommon, QtNoidJson, tutti gli 8 esempi, tutta la documentazione) e ho consolidato i risultati sopra, dal più grave al meno grave.

Prima la buona notizia: i correttivi che avevamo chiuso nella sessione precedente (i punti 1-16: guard uniqueId in `Config::append`, ordine `m_count`/`emit` in `Config::remove`/`onPageAboutToBeDestroyed`/`appendPageAndUpdateIndexs`, i doxygen di `saveValue`/`valuesFromJson`, il refactor `Core::resolveAppBundleRoot`, i commenti stale in `foldercombobox.cpp`/`frmsavedataset.cpp`, il `return` mancante in `AppParametersPageBasicUsage`) sono stati tutti riverificati sul codice live e sono tutti effettivamente applicati correttamente.

Le cose nuove più importanti trovate:

- **Crash reale e facile da riprodurre**: in `AppParametersPageBenchmark`, tutti e 6 i pulsanti di benchmark fanno una divisione per il valore di uno spinbox senza controllo — se lo metti a 0, division by zero.
- ~~**`ParametersPage::clear()` ha esattamente lo stesso bug che abbiamo appena sistemato in `Config::clear()`** (ordine bookkeeping/emit), ma non è mai stato toccato — e lo stesso bug di ordine `emit`/`m_count` esiste ancora in `removeParameterInternal`, `onParameterAboutToBeDestroyed` e `appendParameterAndUpdateIndexs` di `ParametersPage`. Praticamente il lavoro fatto su `Config` va "copiato" su `ParametersPage`.~~

- In `Yaml2Json`, gli errori che arrivano da `tree.resolve()` (es. alias YAML che punta a un anchor inesistente) perdono riga/colonna rispetto agli errori di parsing normali — inconsistenza nel reporting, e zero test lo coprono.
- ~~`QtNoidUiCommon::Core::restoreComboBoxTextItems()` modifica la combobox anche quando poi segnala fallimento.~~
-

Ho anche trovato e sistemato subito (è documentazione, non codice di produzione) un problema nel file che avevo appena aggiornato per te: avevi incollato gli screenshot ma un path di Windows si era infilato a metà frase nella descrizione, e le sezioni macOS erano senza riferimento immagine — ora è pulito e segue lo stesso schema placeholder già usato altrove.

Altri dettagli minori (link rotto in `AppCoreBasicUsage.md`, snippet CMake del README senza `QtNoidUiCommon`, un `#include` senza `#` nel README, uno spinbox read-only che resta cliccabile sulle frecce in `AppParametersPageBasicUsage`, arrotondamento double→qint64 al bordo Exa in `Scale`) sono nella lista sopra ma pesano meno.

Vuoi che andiamo punto per punto come l'altra volta, partendo dal crash del benchmark?


------------

Ho trovato il punto che probabilmente ricordi: è in `QtNoidApp/src/development.cpp`, dentro `Development::createSaveCurrentConfigToProjectMenuAction()`.

cpp

```cpp
const QStringList& resourcesList = Common::File::listSubPathRecursively(projectFolder, {".qrc"});
if(resourcesList.isEmpty()) {
    return {};
}
// Skip all possible qrc that are part of build
QString resourceFileAbsPath;
for (const QString& candidateFile : resourcesList) {
    const QStringList parts = QDir::fromNativeSeparators(candidateFile).split('/', Qt::SkipEmptyParts);
    if(!parts.contains("build", Qt::CaseInsensitive)) {
        resourceFileAbsPath = QDir(projectFolder).absoluteFilePath(candidateFile);
        break;
    }
}
```

Questa funzione cerca il `.qrc` del progetto per poi riscrivere dentro le resources la copia aggiornata di `appConfig`, e scarta deliberatamente ogni `.qrc` il cui percorso (relativo a `projectFolder`, grazie a `listSubPathRecursively`) contiene una componente letterale `"build"` — per non prendere per sbaglio una copia generata/shadow-build invece di quella vera nei sorgenti.

Buone notizie: c'è già un test dedicato esattamente a questo, `testCreateSaveCurrentConfigToProjectMenuAction_skipsQrcInBuildFolder` (righe ~365-420 di `test_app_development.cpp`), che crea un `.qrc` decoy sotto `build/resources/` e uno vero sotto `resources/`, e verifica che venga aggiornato solo quello vero. L'ho riletto ora ed è corretto.

C'è però un buco di copertura che ho verificato tracciando il codice: se TUTTI i `.qrc` trovati stanno sotto `build/` (nessuna copia "vera" fuori da build), il `for` non assegna mai `resourceFileAbsPath`, che resta una stringa vuota. Non va in crash — `Common::File::listPathRecursively("")` ha già un guard esplicito (`if(path.isEmpty()) return {};`), quindi la funzione degrada correttamente restituendo `nullptr` e un `qDebug()` — ma questo comportamento non è coperto da nessun test oggi, quindi nulla impedirebbe a qualcuno di romperlo in futuro senza accorgersene.

Vuoi che scriva un test per questo caso (tutti i `.qrc` sotto `build/`, nessuno "vero")? Oppure intendevi qualcos'altro — magari il vecchio problema del test che sembrava "appeso" (`testCreateSaveCurrentConfigToProjectMenuAction`, risolto poi come falso allarme del debugger)?


