# Workflow Git del gruppo

Regola d'oro: **`main` deve sempre compilare. Nessuno lavora o fa push direttamente su `main`.**
Ogni attività ha il suo branch, e arriva su `main` solo tramite una Pull Request (PR).

---

## 0. Setup iniziale (una volta sola, a testa)

```bash
git config --global user.name "Nome Cognome"
git config --global user.email "email-usata-su-github@example.com"

git clone https://github.com/NOME_UTENTE/castaway-island.git
cd castaway-island
```

---

## 1. Iniziare una nuova attività

Un branch per **attività**, non per persona (es. `map-generation`, `workshop`, `mastermind`).

```bash
git switch main
git pull
git switch -c nome-del-branch
```

Controlla di essere sul branch giusto **prima di scrivere codice**:

```bash
git status
```

La prima riga deve dire `On branch nome-del-branch`.

---

## 2. Lavorare e fare commit

Commit piccoli e frequenti, con messaggi che dicono cosa è cambiato.

```bash
git status                       # vedi cosa hai modificato
git add src/map.c include/map.h  # aggiungi SOLO i tuoi file
git commit -m "Add map generation with border beach"
```

Non usare `git add .` se non sei sicuro di cosa stai aggiungendo.
Non committare file compilati (`.o`, eseguibile).

---

## 3. Mandare il branch su GitHub

La prima volta:

```bash
git push -u origin nome-del-branch
```

Le volte successive basta:

```bash
git push
```

---

## 4. Prima di aprire la PR

1. Porta nel tuo branch le novità di `main`:

   ```bash
   git switch main
   git pull
   git switch nome-del-branch
   git merge main
   ```

2. Se Git segnala un conflitto, apri il file, cerca `<<<<<<<`, `=======`, `>>>>>>>`, tieni il codice giusto, cancella i marcatori, poi:

   ```bash
   git add file-in-conflitto.c
   git commit
   ```

   Se non sai quale parte tenere, chiedi a chi ha scritto l'altra.

3. Compila e prova il programma:

   ```bash
   make
   ```

   Se non compila, **non aprire la PR**.

4. Manda su l'ultima versione:

   ```bash
   git push
   ```

---

## 5. Aprire la Pull Request

1. Vai sul repo su GitHub.
2. Clicca il banner giallo **"Compare & pull request"** (o **Pull requests → New pull request**).
3. Controlla che sia: `base: main` ← `compare: nome-del-branch`.
4. Scrivi un titolo e una riga su cosa fa il branch.
5. Clicca **Create pull request**.
6. Avvisa il responsabile (integratore) che la PR è pronta.

Il responsabile controlla, fa **Merge pull request** e poi **Delete branch**.

---

## 6. Dopo la merge

Tutti aggiornano la propria copia:

```bash
git switch main
git pull
git branch -d nome-del-branch    # cancella il branch locale ormai inutile
```

Poi si riparte dal punto 1 con un nuovo branch.

---

## Comandi utili

| Cosa vuoi fare | Comando |
|---|---|
| In che branch sono? | `git status` oppure `git branch` |
| Cosa ho modificato? | `git diff` |
| Storia dei commit | `git log --oneline` |
| Cambiare branch | `git switch nome-branch` |

---

## Problemi comuni

**Ho iniziato a scrivere codice ma sono su `main` (e non ho ancora committato)**
```bash
git switch -c nome-del-branch
```
Le modifiche vengono con te.

**Ho committato su `main` per sbaglio, ma non ho ancora fatto push**
Assicurati che `git status` sia pulito, poi:
```bash
git switch -c nome-del-branch
git switch main
git reset --hard origin/main
```
Il tuo commit resta salvo sul nuovo branch.

**Git non mi lascia cambiare branch**
Hai modifiche non committate. Fai prima `git add` + `git commit`.

**Il push su `main` viene rifiutato**
Va bene così: crea un branch e apri una PR.

**Non so cosa fare**
Non usare mai `git push --force`. Chiedi nel gruppo prima di provare comandi che non conosci.

---

## Regole del gruppo

- `include/types.h` lo modifica solo il responsabile: chi ha bisogno di un cambiamento lo chiede.
- Branch di breve durata (pochi giorni al massimo).
- Ognuno committa con la propria identità, perché la valutazione è individuale.
- Mai committare file compilati o la cartella generata da Doxygen.
