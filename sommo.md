Ecco l'elenco di tutto quello che resta aperto, dal più rilevante al più marginale:

1. **`QtNoidJson/include/QtNoidJson/yaml2json.h:22`** — il costruttore di comodo `Yaml2Json(const QString& yaml, QObject* parent)` non è stato rimosso. Nessun chiamante lo usa più, quindi il rischio pratico è nullo, ma resta una trappola per chi lo userà in futuro collegandosi a `errorOccurred`.
2. **`Examples/JsonYamlToJsonTestSuite/mainwindow.cpp:1000`** (`createNewTestDataset()`) — `QDir(dialog.rootFolder()).filePath(dialog.datasetFolder())` non ha la guardia `QDir::cleanPath(base+"/"+sub)` già applicata al call site gemello di riga 497. Stesso bug di scarto del base path su macOS/Linux.
3. **`Examples/JsonYamlToJsonTestSuite/mainwindow.cpp:772`** (`saveTestDataset_updateCurrentSelectedFile()`) — `QSignalBlocker blocker(this)` blocca i segnali di `MainWindow`, non quelli dei widget figli (`txtCollectionFolder`) che in realtà vengono emessi subito dopo: può far scattare un dialogo "scarta modifiche?" inatteso durante il salvataggio.
4. **`Examples/JsonYamlToJsonTestSuite/mainwindow.cpp:1005` e dintorni** (`saveTestDataset()`, `createNewTestDataset()`) — i fallimenti di `QSaveFile::open()`/`commit()` vanno solo in `qDebug()`, mai in un `QMessageBox`; `createNewTestDataset()` inoltre non ha nemmeno il blocco `do/while(false)+break` che `saveTestDataset()` ha, quindi continua a scrivere anche dopo un fallimento.
5. **`QtNoidCommon/src/text.cpp:253`** (`convertToCamelCase`) — `word.at(0)` non protetto da `isEmpty()`. Ha ora due call site di produzione reali: `Core::groupNameFromObjectOrClass` (`QtNoidApp/src/core.cpp`) e `Development` (`QtNoidApp/src/development.cpp`), entrambi su testi "liberi" (`objectName()`, `windowTitle()`).
6. **`QtNoidApp/src/config.cpp:415`** — `Config::append(ParametersPage*)` non ha il controllo su `uniqueId` che invece `ParametersPage::append(Parameter*)` ha. Asimmetria minore, rischio pratico basso.
7. ==🟡**`QtNoidApp/src/config.cpp:537`** — `Config::clear()` aggiorna `m_pagesByIndex`/`m_count` solo dopo l'intero ciclo di `emit pageRemoved()`, non prima (il resto della bookkeeping è già stato sistemato).==
8. **`QtNoidApp/src/config.cpp:668`** — commento doxygen di `saveValue` ancora copiato da `setValue`, con un `@param listName` inesistente.
9. **`QtNoidApp/src/parameterspage.cpp:156`** — commento doxygen di `valuesFromJson` cita ancora `ParameterList` invece di `ParametersPage`.
10. **`QtNoidApp/src/core.cpp:26,49,71`** — rilevamento bundle macOS (`.app/Contents/MacOS`) ancora triplicato in tre funzioni, mai fattorizzato.
11. **`Examples/JsonYamlToJsonTestSuite/foldercombobox.cpp:47`** — `qDebug()` attivo (non commentato) su ogni doppio click, a differenza del resto della codebase.
12. **`Examples/JsonYamlToJsonTestSuite/frmsavedataset.cpp:102`** — commento TODO obsoleto ("CONTROLLA CHE SIA UN FIGLIO") sopra un controllo già implementato.
13. **`Examples/AppParametersPageBasicUsage/mainwindow.cpp`** (`on_cmdLoadFromJson_clicked`) — manca un `return` dopo l'errore di parsing JSON, probabile doppio messaggio di errore.
14. **`QtNoidCommon/tests/test_text.cpp`** — manca un test per il caso a 2 maiuscole in `tokenizeCamelCase` (`"QLabel"`/`"ACamel"`), proprio quello che ha richiesto l'ultima riscrittura.
15. **`QtNoidCommon/tests/test_file.cpp`** — manca un test per `compareIfEqual` su due file esistenti a dimensione zero (il caso che eserciterebbe il guard su `QFile::map()==nullptr`).
16. **`QtNoidCommon/src/scale.cpp`** — la sottrazione invertita in `tokenizeNumberBlocks` (landmine, oggi innocua per un dettaglio di `QString::mid()`) resta invariata.

I punti 14 e 15 sono test che posso scriverti io quando vuoi, essendo file di test. Il resto tocca codice di produzione, quindi lo lascio a te.