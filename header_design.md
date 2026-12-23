# Lighthouse project — header design (starting point)

This design is written in words only, on purpose. Each owner writes the real C declarations in their own header. (In C these are called *functions*, not *methods*. Use that word at the exam.)

Two rules for every header:

- **Only functions other modules call go in the `.h`.** Helpers used inside one file stay in that `.c`, marked `static`. That keeps the headers small and makes clear what each module "offers".
- **Each constant lives in the header of the module that owns the rule.** Map size goes in `map.h`, max health in `team.h`, and so on.

---

## 1. Who depends on whom

```
main.c      ──► game, expedition, utils
expedition  ──► game, map, team, puzzles, utils
game        ──► map, team, utils
puzzles     ──► utils
map         ──► utils
team        ──► (nothing)
utils       ──► (nothing)
```

The arrows only go one way, so no two headers include each other.

`game.h` includes `map.h` and `team.h`, because the game state *contains* a map and a team.

---

## 2. Program flow

```
main
 ├─ init random seed, load default settings
 └─ MAIN MENU loop (reads one char at a time → SOS detection)
     ├─ 1 New game ─► game_new(settings) ─► CAMP loop
     ├─ 2 Credits
     ├─ 3 Cheats  ─► edits the settings used by the next New game
     └─ 4 Quit

CAMP loop (in main.c), every turn:
  game_print_status → read option
   1 expedition_run ──(if it actually happened)──► game_evening
   2 game_gather ──────────────────────────────────► game_evening
   3 game_rest ────────────────────────────────────► game_evening
   4 game_print_storehouse        (no time passes)
   5 game_workshop                (no time passes)
   6 confirm Yes/No ─► game_free ─► back to MAIN MENU
  after every action: if status is WON or LOST → end screen → game_free → MAIN MENU
```

---

## 3. `map.h` — Giro

### Types

- **Terrain** (enum): Beach, Forest, Swamp, Hill, Spring, Path, Camp, Shipwreck, Cave, Den, Lighthouse.
- **TileState** (enum): Hidden, Revealed, Visited.
- **Tile** (struct): its terrain and its state.
- **Map** (struct): a 9×9 grid of tiles.

### Constants

- Map size: 9.
- Camp position: row 4, column 4.

### Functions

| Function | What it does | Called by | Why |
|---|---|---|---|
| `map_generate` | Fills the grid following §4.4. The border is Beach, inner tiles are rolled with a die and the Camp goes in the centre. Shipwreck and Lighthouse go on two different border tiles. Cave and Den go on inner tiles at least 3 steps from the Camp. A Spring is forced if none was rolled. Everything starts hidden except the Camp. | `game_new` | Every new game needs a new island |
| `map_print` | Prints the column numbers, the grid and the legend. It is given the castaway's position, or "no castaway", to draw `#`. | expedition (every step) | One single place that knows the symbols |
| `map_reveal` | Hidden → Revealed for one tile. It does nothing if the tile is out of bounds or already revealed or visited. | the other reveal functions, cheats | Never turns a visited tile back into revealed |
| `map_reveal_around` | Reveals the 8 neighbours of a tile. | expedition (first visit to a Hill) | Hill effect |
| `map_reveal_path` | **Recursive.** For each of the 4 neighbours that is a Path and still hidden: reveal it, then call itself on it. | expedition (first visit to a Path) | Path chain effect |
| `map_reveal_all` | Reveals every tile. | `game_new` (if the cheat is on) | Cheat |
| `map_find` | Gives back the row and column of the first tile with a given terrain. | `game_new` (cheat that unlocks the final mission) | To reveal the Lighthouse |

### Watch out for

- **Stopping the path recursion.** Recurse only into tiles that are still *hidden*. Otherwise two Path tiles keep calling each other forever.
- **Hill reveals don't chain.** A Hill reveals a Path tile with `map_reveal`, which does **not** start the chain (FAQ). The chain starts only when someone steps on the Path.
- **Placing special tiles.** Keep picking random positions until you find a free one, so you never overwrite the Camp or another special tile.
- **Distance from the Camp.** "At least 3 steps" fits the w/a/s/d movement, so count |row difference| + |column difference|. That's our reading of the spec. Mention it in the report.

---

## 4. `team.h` — Saba

### Types

- **Castaway** (struct, a list node): number, health, and a pointer to the next castaway.
- **Team** (struct): a pointer to the first castaway, and the next number to assign. That number only ever increases, so numbers are never reused.

### Constants

- Max health: 10.
- Minimum health for an expedition: 3.

### Functions

| Function | What it does | Called by | Why |
|---|---|---|---|
| `team_init` | Starts an empty team, then adds *n* castaways with a given health. | `game_new` | 4×10 normally, or cheat values |
| `team_add` | Creates a node with the next unique number and adds it at the end of the list. Returns it. | `team_init`, expedition (Beach "another survivor", 6 health) | Keeps the order of arrival for the evening phase |
| `team_change_health` | Adds or removes health from one castaway, kept between 0 and 10. | combat, traps, rest, herbal infusion, evening | **The only place** that applies the 0–10 rule |
| `team_remove_dead` | Unlinks and frees every castaway with 0 health. | `game_evening`, expedition (when its castaway dies) | Dynamic list (needed for "Excellent") |
| `team_count` | Number of castaways alive. | status line, end checks | |
| `team_find` | Returns the castaway with a given number, or "none". | expedition (choosing who goes), workshop (who gets the infusion) | The player chooses by number |
| `team_print` | Prints every castaway with their health. | storehouse view, choosing a castaway, victory screen | |
| `team_has_able` | Is there at least one castaway with 3 or more health? | expedition | Expedition must be refused otherwise (FAQ) |
| `team_free` | Frees the whole list. | `game_free` | No memory leaks between games |

### Watch out for

- **Removing the first node** of the list is a different case from removing one in the middle.
- **Freeing a node.** After you free it, you can't read its `next` anymore. Save `next` first.

---

## 5. `game.h` — Saba (types agreed by all four at the first meeting)

### Types

- **Storehouse** (struct): food, water, wood, rope.
- **Settings** (struct): what a New game starts with.
  - Number of castaways and their health: default 4 and 10.
  - The four storehouse amounts: default 8, 8, 0, 0.
  - "Reveal whole map": default no.
  - "Unlock final mission": default no.

  Cheats edit this struct, and `game_new` reads it. So cheats never touch a running game.
- **GameStatus** (enum): Playing, Won, Lost.
- **Game** (struct):
  - day
  - storehouse
  - team
  - map
  - key items: oil, lens, key (yes/no each)
  - tools built: net, cistern (yes/no each)
  - spring discovered (yes/no)
  - the Mastermind combination (4 digits), plus whether it has been generated yet
  - status

### Constants

- Last day: 30.

### Functions

| Function | What it does | Called by | Why |
|---|---|---|---|
| `game_default_settings` | Fills the settings with the normal values. | `main` (at start) | |
| `game_new` | Sets day 1 and the storehouse, then calls `team_init` and `map_generate`. Then applies the cheat flags: `map_reveal_all`; or giving the 3 items plus `map_find` and `map_reveal` on the Lighthouse. | main menu (New game) | |
| `game_take` | Takes an amount from one resource, never below 0. Tells whether there was enough. | evening, monkeys trap | FAQ: resources never go negative |
| `game_print_status` | The "Day 7 of 30 \| Castaways alive…" line plus the key items found. | camp loop | |
| `game_print_storehouse` | Resources, items, tools, and `team_print`. | camp option 4 | |
| `game_gather` | Each castaway with 3+ health rolls on Table 1. Adds +2 Water if a Spring is known. | camp option 2 | |
| `game_rest` | +3 health to everyone, through `team_change_health`. | camp option 3 | |
| `game_workshop` | Small menu for Table 2. Checks costs before building, and refuses a second net or cistern. | camp option 5 | |
| `game_evening` | The 5 steps of §4.1, in order. Sets the status to Lost if the team is empty, or if day 30 just ended (the day counter passes 30). | camp loop (after options 1–3) | |
| `game_free` | `team_free`. | quit, end of game | |

---

## 6. `expedition.h` — Beato

### Constants

- Max steps: 8.

### Public function (the only one in the header)

| Function | What it does | Called by | Why |
|---|---|---|---|
| `expedition_run` | Checks `team_has_able` and refuses with a message if nobody can go. Lets the player choose a castaway with 3+ health. Then runs the step loop: read w/a/s/d/r, refuse moves off the map, move, resolve the tile, `map_print`. Stops after 8 steps, after `r`, if the castaway dies, or when the game is won. Calls `team_remove_dead` at the end. **Returns whether the expedition actually happened.** | camp option 1 | If it was refused, the camp loop must **not** start the evening |

### Internal helpers (`static` in `expedition.c`, not in the header)

- **Resolving a tile:** if the tile wasn't visited, mark it visited and apply its effect by terrain. Special locations are the exception: they keep their challenge until their item is owned, and the Lighthouse always repeats.
- **One helper each** for the Beach (Table 4), Forest (Table 5) and Swamp events.
- **Combat:** takes the castaway, the Fatal Blow and the Damage, and returns whether the animal lost. It's used by the Boar, the Snake and the Jaguar.
- **Shipwreck, Coral Cave, Jaguar's Den, Lighthouse.**
  - The Cave calls `puzzles_coral_cave`.
  - The Lighthouse checks the 3 items and 10+ Wood. On the first attempt it generates the combination with `puzzles_new_combination`, then calls `puzzles_mastermind`.
    - Win: status = Won.
    - Fail: −10 Wood and the expedition ends.

"Completed" for a special location simply means "its item is owned". No extra flag is needed.

---

## 7. `puzzles.h` — Jack

| Function | What it does | Called by | Why |
|---|---|---|---|
| `puzzles_is_tribonacci` | **Recursive.** Is a number in the Tribonacci sequence? | `puzzles_coral_cave` | Needed for "Excellent" |
| `puzzles_coral_cave` | Picks a random number from 1 to 500 and asks Yes/No. Returns whether the answer was right. | expedition (Cave) | The expedition applies the Lens or the 3 damage |
| `puzzles_new_combination` | Fills 4 random digits from 1 to 9. | expedition (first Lighthouse attempt only) | The combination must stay the same on retries, so it's stored in the Game |
| `puzzles_mastermind` | 8 attempts: read 4 digits, print the two counts. Returns whether the combination was guessed. | expedition (Lighthouse) | |

### Watch out for

- **Repeated digits.** When counting "right digit, wrong position", each digit of the secret and of the guess can be matched **at most once**. Test this with repeated digits, e.g. secret 1 1 2 3 against guess 1 2 1 1.

---

## 8. `utils.h` — Jack

### Constants

- A fixed seed for testing, plus a switch to use the time instead.

### Functions

| Function | What it does | Used by |
|---|---|---|
| `utils_init_random` | Calls `srand` once with the fixed seed or the time. | `main` |
| `utils_roll_die` | Returns 1 to 6. | everyone |
| `utils_flip_coin` | Returns heads or tails. | monkeys trap |
| `utils_read_int` | Prompt plus min/max. Asks again until the input is valid. | camp menu, workshop, cheats, choosing a castaway |
| `utils_read_yes_no` | Accepts Yes/No and asks again otherwise. | quit confirmation, Coral Cave |
| `utils_read_char` | Reads one line and gives back its single character. | main menu (SOS), expedition moves |

**All input goes through these.** Invalid input is then handled once, the same way everywhere. That's required for "Good".

---

## 9. `main.c` — Jack (no header)

- **`main`:** sets up random numbers and the default settings, then runs the main menu loop.
- **SOS detection:** keep a counter of how many symbols of the 9-symbol sequence `. . . - - - . . .` have been matched so far.
  - The right next symbol: counter + 1.
  - Any other character: counter back to 0. (If that character is itself `.`, it can count as the start of a new sequence. Decide which behaviour you want.)
  - Counter reaches 9: Cheats becomes visible and the menu becomes 1–4.
- **Cheats menu:** edits the Settings struct.
- **Camp loop:** as in section 2. End screens (GAME OVER messages, or victory with the day reached and `team_print`) are printed here, so they live in one place.

---

## 10. Build order, so everything can be tested early

1. **First meeting:** all the types in sections 3–5, plus `utils`.
2. **First milestone:** `map_generate` + `map_print`, and `team_init` + `team_print`. New game now starts and shows a map.
3. **Day cycle:** expedition movement with no events yet, `game_evening` and the camp loop. You can now play days.
4. **Rules:** terrain events, combat, gather, rest, storehouse.
5. **Toward Sufficient:** at least 2 special locations, then the Lighthouse.
6. **Toward Good and Excellent:** the rest, then the Doxygen comments completed.
