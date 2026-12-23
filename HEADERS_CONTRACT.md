# Contratto degli header

Riassume, per ogni header, **cosa deve contenere**: tipi, costanti e funzioni con input e output.
Si basa su `header_design.md`. Le dichiarazioni C vere le scrive ogni owner nel proprio `.h`.

Convenzioni usate qui:

- **"per puntatore"** significa che la funzione può modificare l'oggetto (quindi si passa l'indirizzo).
- **"sì/no"** è un `int` con 1/0.
- Righe e colonne sono contate da 0.
- Nella tabella, la colonna *Ritorna* dice cosa restituisce la funzione. "niente" vuol dire `void`.

Dipendenze: `main → game, expedition, utils` | `expedition → game, map, team, puzzles, utils` | `game → map, team, utils` | `puzzles → utils` | `map → utils` | `team`, `utils` → nulla.
`game.h` include `map.h` e `team.h`. Ogni `.h` ha le include guard.

---

## `utils.h` (Jack)

**Costanti:** il seme fisso per i test; un interruttore per usare invece l'ora.

| Funzione | Riceve | Ritorna |
|---|---|---|
| `utils_init_random` | niente | niente |
| `utils_roll_die` | niente | numero da 1 a 6 |
| `utils_flip_coin` | niente | testa/croce (0 o 1) |
| `utils_read_int` | testo del prompt, minimo, massimo | intero valido nell'intervallo (richiede finché è valido) |
| `utils_read_yes_no` | testo del prompt | sì/no (richiede finché l'input è Yes o No) |
| `utils_read_char` | niente | il carattere di una riga che ne contiene uno solo; un valore "non valido" se ce ne sono di più o nessuno |

---

## `team.h` (Saba)

**Tipi**

| Tipo | Campi |
|---|---|
| `Castaway` (nodo di lista) | numero (id unico), salute, puntatore al `Castaway` successivo |
| `Team` | puntatore al primo `Castaway`, prossimo numero da assegnare (cresce sempre) |

**Costanti:** salute massima 10; salute minima per una spedizione 3.

| Funzione | Riceve | Ritorna |
|---|---|---|
| `team_init` | `Team` (per puntatore), quanti naufraghi, salute iniziale | niente |
| `team_add` | `Team` (per puntatore), salute | puntatore al nuovo `Castaway` (NULL se `malloc` fallisce) |
| `team_change_health` | `Castaway` (per puntatore), variazione (+/−) | la nuova salute, sempre tra 0 e 10 |
| `team_remove_dead` | `Team` (per puntatore) | quanti naufraghi ha rimosso |
| `team_count` | `Team` | numero di naufraghi |
| `team_find` | `Team`, numero | puntatore al `Castaway` oppure NULL |
| `team_print` | `Team` | niente |
| `team_has_able` | `Team` | sì/no (almeno uno con 3+ di salute) |
| `team_free` | `Team` (per puntatore) | niente |

---

## `map.h` (Giro)

**Tipi**

| Tipo | Contenuto |
|---|---|
| `Terrain` (enum) | Beach, Forest, Swamp, Hill, Spring, Path, Camp, Shipwreck, Cave, Den, Lighthouse |
| `TileState` (enum) | Hidden, Revealed, Visited |
| `Tile` | `Terrain` + `TileState` |
| `Map` | griglia 9×9 di `Tile` |

**Costanti:** `MAP_SIZE` = 9; riga e colonna del Camp = 4 e 4.

| Funzione | Riceve | Ritorna |
|---|---|---|
| `map_generate` | `Map` (per puntatore) | niente |
| `map_print` | `Map`, riga e colonna del naufrago (un valore speciale, per esempio −1, se non c'è nessuno) | niente |
| `map_reveal` | `Map` (per puntatore), riga, colonna | niente |
| `map_reveal_around` | `Map` (per puntatore), riga, colonna | niente |
| `map_reveal_path` | `Map` (per puntatore), riga, colonna. **Ricorsiva** | niente |
| `map_reveal_all` | `Map` (per puntatore) | niente |
| `map_find` | `Map`, terreno cercato, riga e colonna di uscita (per puntatore) | sì/no (trovato) |

---

## `game.h` (Saba)

**Tipi**

| Tipo | Campi |
|---|---|
| `Storehouse` | food, water, wood, rope |
| `Settings` | numero di naufraghi iniziali; salute iniziale; le 4 quantità del magazzino; flag "rivela tutta la mappa"; flag "sblocca missione finale" |
| `GameStatus` (enum) | Playing, Won, Lost |
| `Game` | giorno; `Storehouse`; `Team`; `Map`; oggetti chiave (olio, lente, chiave: sì/no ciascuno); strumenti costruiti (rete, cisterna: sì/no ciascuno); sorgente scoperta (sì/no); combinazione Mastermind (4 cifre) + flag "già generata"; `GameStatus` |

**Costanti:** ultimo giorno 30.

| Funzione | Riceve | Ritorna |
|---|---|---|
| `game_default_settings` | `Settings` (per puntatore) | niente |
| `game_new` | `Game` (per puntatore), `Settings` | niente |
| `game_take` | `Game`, puntatore al campo della risorsa (es. il cibo), quantità | sì/no (c'era abbastanza). La risorsa non scende mai sotto 0 |
| `game_print_status` | `Game` | niente |
| `game_print_storehouse` | `Game` | niente |
| `game_gather` | `Game` (per puntatore) | niente |
| `game_rest` | `Game` (per puntatore) | niente |
| `game_workshop` | `Game` (per puntatore) | niente |
| `game_evening` | `Game` (per puntatore) | niente (aggiorna `status`) |
| `game_free` | `Game` (per puntatore) | niente |

---

## `puzzles.h` (Jack)

| Funzione | Riceve | Ritorna |
|---|---|---|
| `puzzles_is_tribonacci` | un intero. **Ricorsiva** | sì/no |
| `puzzles_coral_cave` | niente | sì/no (risposta giusta) |
| `puzzles_new_combination` | array di 4 cifre (per puntatore) | niente |
| `puzzles_mastermind` | array di 4 cifre (la combinazione segreta) | sì/no (indovinata entro 8 tentativi) |

---

## `expedition.h` (Beato)

**Costanti:** passi massimi 8.

| Funzione | Riceve | Ritorna |
|---|---|---|
| `expedition_run` | `Game` (per puntatore) | sì/no: la spedizione è avvenuta davvero. Se è stata rifiutata (nessun naufrago con 3+ di salute) ritorna no e il campo **non** avvia la sera |

Tutto il resto (eventi di spiaggia, foresta e palude, combattimento, Relitto, Grotta, Tana, Faro) è `static` dentro `expedition.c`.

---

## `main.c` (Jack, nessun header)

Contiene: `main`, il menu principale con il rilevamento di SOS, il menu Cheats, il ciclo del Camp Menu, le schermate di fine partita.

---

## Punti da decidere insieme prima di scrivere codice

1. **Catena dei Path (da correggere nel design).** Il design dice di ricorrere solo sulle caselle ancora *Hidden*. Ma una collina può aver già reso *Revealed* una casella Path. Allora, quando si visita un altro Path vicino, la catena si ferma lì e i Path nascosti dietro restano nascosti, contro la specifica. Soluzione: la ricorsione deve passare anche attraverso i Path già rivelati. Per non andare in loop, tieni un piccolo array 9×9 locale di "già esaminata in questa chiamata".
2. **Numerazione del menu principale.** Prima di SOS il menu è 1–3 con Quit al 3, dopo è 1–4 con Quit al 4. `main` deve gestire questa differenza, non `utils`.
3. **`utils_read_char` con righe lunghe.** Cosa succede se l'utente scrive "12" o "ww" nel menu o nelle mosse? Va trattato come input non valido e richiesto di nuovo.
4. **Il `#` e il Camp.** Quando il naufrago è sul Camp, la mappa mostra `#` o `@`? Decidete una volta (negli esempi della specifica, `@` torna a vedersi appena si esce).
5. **Valori dei Cheats.** Mettete limiti sensati (almeno 1 naufrago, salute da 1 a 10) con `utils_read_int`, così non si parte con la squadra vuota.
6. **Distanza dal Camp.** "Almeno 3 passi" è |Δriga| + |Δcolonna| ≥ 3, e Grotta e Tana vanno sulle caselle interne (righe e colonne da 1 a 7). Scrivetelo nel report.
