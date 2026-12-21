

Fatto — ho lanciato 5 revisioni parallele (QtNoidCore+Common, QtNoidApp+UiCommon, QtNoidJson, tutti gli 8 esempi, tutta la documentazione) e ho consolidato i risultati sopra, dal più grave al meno grave.

Prima la buona notizia: i correttivi che avevamo chiuso nella sessione precedente (i punti 1-16: guard uniqueId in `Config::append`, ordine `m_count`/`emit` in `Config::remove`/`onPageAboutToBeDestroyed`/`appendPageAndUpdateIndexs`, i doxygen di `saveValue`/`valuesFromJson`, il refactor `Core::resolveAppBundleRoot`, i commenti stale in `foldercombobox.cpp`/`frmsavedataset.cpp`, il `return` mancante in `AppParametersPageBasicUsage`) sono stati tutti riverificati sul codice live e sono tutti effettivamente applicati correttamente.

Le cose nuove più importanti trovate:

- ~~**Crash reale e facile da riprodurre**: in `AppParametersPageBenchmark`, tutti e 6 i pulsanti di benchmark fanno una divisione per il valore di uno spinbox senza controllo — se lo metti a 0, division by zero.~~
- ~~**`ParametersPage::clear()` ha esattamente lo stesso bug che abbiamo appena sistemato in `Config::clear()`** (ordine bookkeeping/emit), ma non è mai stato toccato — e lo stesso bug di ordine `emit`/`m_count` esiste ancora in `removeParameterInternal`, `onParameterAboutToBeDestroyed` e `appendParameterAndUpdateIndexs` di `ParametersPage`. Praticamente il lavoro fatto su `Config` va "copiato" su `ParametersPage`.~~

- In `Yaml2Json`, gli errori che arrivano da `tree.resolve()` (es. alias YAML che punta a un anchor inesistente) perdono riga/colonna rispetto agli errori di parsing normali — inconsistenza nel reporting, e zero test lo coprono.
- ~~`QtNoidUiCommon::Core::restoreComboBoxTextItems()` modifica la combobox anche quando poi segnala fallimento.~~
-

~~Ho anche trovato e sistemato subito (è documentazione, non codice di produzione) un problema nel file che avevo appena aggiornato per te: avevi incollato gli screenshot ma un path di Windows si era infilato a metà frase nella descrizione, e le sezioni macOS erano senza riferimento immagine — ora è pulito e segue lo stesso schema placeholder già usato altrove.~~

Altri dettagli minori (link rotto in `AppCoreBasicUsage.md`, snippet CMake del README senza `QtNoidUiCommon`, un `#include` senza `#` nel README, uno spinbox read-only che resta cliccabile sulle frecce in `AppParametersPageBasicUsage`, arrotondamento double→qint64 al bordo Exa in `Scale`) sono nella lista sopra ma pesano meno.

Vuoi che andiamo punto per punto come l'altra volta, partendo dal crash del benchmark?


------------


