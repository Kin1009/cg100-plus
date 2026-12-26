# v200langtext: CG100+'s own text in five languages

- **Nothing here has run on a real calculator.** Simulator, calculator build, and that build in the emulator with CASIO's OS 02.20.
- CG100+'s own words are now in French, Spanish, Portuguese (Portugal), Italian and Dutch: about 19,600 texts and 2,560 patterns with numbers in them, for each language.
- English is pixel for pixel as before: 1,286 routes through all the apps, 0 pixels different.
- **No native speaker has read this.** The 30 least certain lines of each language are at the end, for the Discord.
- The words are a file per language, 614 to 636 KB. A person needs one, their own. The core grew by 12 KB.
- **The installer must send that file.** Without it CG100+ says which one is missing and stays in English beside CASIO's own words.

![](../shots/v200langtext/home.png)

HOME and the welcome tour. In all pictures: Français, Español, Português, Italiano, Nederlands.

## A better path

1. **Write whole sentences in the code.** Lines put together from pieces ("The " + word + " is ") can't be translated well: another language needs another order or another ending. Many were made whole in this job.
   docs/ARCHITECTURE.md, "Languages", has the rules for new text.
2. **Casio's é ends in the byte of a line end and è in the byte of a tab.** Code that splits a text at those bytes cuts words. This broke the tour ("thèmes" lost its è). A shared text splitter would end this; for now there is `lang_break()` and a rule in the docs.
3. **A new English text needs five translations.** `tools/langpack.py --check` lists what is missing and `v200langtest` fails until it is there. `tools/langlist.txt` is gone: the check reads the sources itself.
   A branch that still changes that file gets a merge conflict: delete the file.

## 1. The words

**Was:** only words that Casio's OS has were translated. A French HOME led to English menus, forms and Workings.

**Now:** menus, settings, forms, pop-ups, errors, help, tour, search rows and the words people type, Show Working, method lines, the crash screen, Solve a Question, and all subjects.

- Sources: `cgos/lang/`. One word per idea in each language: `GLOSSARY.md`.
- British exam content stays English, with one line on the page that says so: the formula booklets, Must Know, the Large Data Set, the names AQA and Edexcel, and the English words Solve a Question looks for.
- Decimal point, key names, "My files" and themes named after people or products (Femboy, Gay, Trans, Solarized) stay as they are; the other themes are translated.

![](../shots/v200langtext/solve.png)
![](../shots/v200langtext/subjects.png)
![](../shots/v200langtext/sheets.png)

**Checked:** `v200langtest` fails if a text of the sources has no translation. `v200langtexttest` fills every pattern with numbers and finds each number again in the translation, compares the conclusions a student copies word for word, and searches with
20 words such as "dérivée" and "steekproef".

**After the last merges:** the search inside a subject, the LGBTQ+ themes and Version > TOOLS > Contributors came from main and are translated too. A line found inside a page was shown in English under its translated name; it is shown as the page has it now.
**Still open:** the words inside those pages are searched in English only. "cache" finds the page in every language, "polimorfismo" does not. Names, topics and the listed key words are found in the language.

### Which source settled what

| Point | Settled by |
|---|---|
| Every word Casio has (menus, tests, "Hypothesetest", "Tentativas", "Écart-type") | the tables in OS 02.20. They are asked first when a text is drawn. Twelve words are the exception, see below |
| "Intsect" in Ineq Region Type | OS 02.20 in the emulator, all six languages |
| Spanish: "desviación típica" and "test", not the manual's "desviación estándar" and "prueba" | the OS over the manual |
| French: "graphe", not the manual's "graphique" | the OS over the manual |
| Portuguese: Portugal's words | the OS. The manual's Portuguese is Brazil's ("arquivo", "excluir") |
| Inflection point, confidence interval, degrees of freedom, asymptotes | Casio's manual, the same as ours in the four languages it has |
| Italian | the OS only: there is no Italian manual |
| Mechanics, sciences, computing, exam words Casio does not have | nobody but me: usual school wording from my own knowledge |

- I read the manuals late, after the translation, to check the glossary. About 100 Spanish lines said "prueba" for a hypothesis test and were changed to "test"; the word for a binomial's trials was changed in Spanish and Portuguese.
- **Casio's word in the wrong sense.** Its table has "Weight" as an atomic mass, "Period" as a full stop and "Frequency" as a count in statistics. In Physics that gave "Masse", "Punto" and "Effectifs".
  In the sciences, Computer Science and the formula forms, twelve such words are now our own: Weight, Period, Frequency, Range, Side, Perimeter, Broken, High, Order, Argument, Equation, Input. Graph's tool Range is "Range of f" in the languages.
- The other exception to "Casio wins": the OS calls the slope of a regression "Inclinação" in Portuguese. For a line's gradient we say "declive", as schools in Portugal do.

## 2. Does it fit?

**Was:** nothing measured the languages.

**Now:** wording was shortened, never the font. Names in the subjects' lists have a short form where they are over 18 letters.

![](../shots/v200langtext/settings.png)
![](../shots/v200langtext/oled.png)
![](../shots/v200langtext/tour.png)

**Checked:** the new suite `v200langtexttest` (161 checks) goes through every form, search row, list name, tour row, part of Help and row of System > CG100+ for both boards, and through every third route of crashhunt's (half of them in Full Screen) in all five languages. It fails on text that
is cut or over other text, a missing character, or an English line. Before the end I also ran the overlap check over all the routes, in the normal frame and in Full Screen: only long pages that go on below the edge, as in English.
Themes change colours, not places, so OLED was looked at in pictures and not measured.

Faults found late, by eye or by the older suites, each with a check now:

- Tour rows past the right edge, the lost è, "Repetición de teclas" touching its switch, and HOME's Question cell, whose name was part of its picture.
- The empty search's line was wider than its box in Spanish and Portuguese and left pixels behind.
- Eight names in Solve a Question's list were cut, and "Venn Diagram" and its version with three sets had the same name in three languages.
- The tour's big button covered the word beside it in four languages.
- The words in a science Working's symbols, such as c(stock), were in English: about 80 of them.
- About 25 lines were in English or half in English ("Mean: a nombre"). The check had missed them because the parts were known.

## 3. Speed

**Was:** the first full version froze for more than 10 seconds when Help was opened in a language. Only the emulator showed it.

**Now:** each pattern carries the letter pairs it needs, texts already asked for are kept, and the search's names are packed side by side.

| In the emulator | English | In a language |
|---|---|---|
| Help opens | 140 ms | 240 ms |
| A letter in the search | 60 to 100 ms | 100 to 180 ms |
| Tools, Solve a Question, a key in a form | | as English |

CG100+ Help is a setting now, off at first, and opens as a list; the times are from before that, when it opened as one page.

The first time rows come into a list in a language, their words are unpacked. That pass costs up to 331,000 instructions on this PC, against the 250,000 that `v200holdtest` allows English; the same rows again cost 252,000.
The suite now allows a language 335,000 and 260,000. English keeps its limit.

**Checked:** `v200langtexttest` counts the work of these keys in every language. `costtest` in English: the same 18 keys above its old baseline as main, at the same cost.

## 4. The second reading

Each language was read top to bottom without the English beside it: about 900 lines each, which is all of the menus, settings, help and tour, and about one in 13 of the maths and Working lines. The rest was not read a second time.
Fixed: "stretch" was two words in Spanish and Portuguese; Italian spoke to the reader as "tu" in places; abbreviations had lost their full stop.

## 5. Bugs in English found on the way

- Ineq Region Type said "Intersection" where the OS has "Intsect". This is the only English text that changed.
- Input Descriptions gave wider rows 48 bytes where they need 80.
- A note with |r|<1 in it was split at the bar.

## Size

| | Before | After |
|---|---|---|
| CGOS.g3a (limit 2 MiB) | 1,987,084 | 1,998,888 |
| CGLANGFR.CGP | none | 636,568 |
| CGLANGES.CGP | none | 625,912 |
| CGLANGPT.CGP | none | 623,468 |
| CGLANGIT.CGP | none | 620,644 |
| CGLANGNL.CGP | none | 614,972 |

"Before" is main with `v200subjsearch` on it, as it was landing; Contributors is in "After".

## What was run

- Calculator build: 0 errors, no warnings in the lines of this job. In the emulator, with the language files on it: HOME and Help in all five languages; Tools, Solve a Question, a form and System > CG100+ in French and Dutch.
  That was an earlier build. A later one, before the subject search was merged, was looked at in French only: choosing the language, HOME, Tools, Solve a Question. The final build ran only in the emulator suites. Without the file (tried in French, Spanish and Dutch) one line names it.
- On the public checks (no OS image), `v200langtest` has 12 passes instead of 16. Its pattern checks now use the simulator's real path, which needs Casio's tables. With the image all 9,798 pass.
- The last full run of the suites this branch needs (26 Dec) had two below baseline: `opt1test` 399 of 406 and `v200edgestest` 762 of 764. Both came from `v200contrib`, which is in this branch, and are fixed there. After merging that fix these two and the language suites were run by name, not the full set: the landing does that.
- **Not run:** a real calculator. What to look at there is in DEVICE-TODO.

## For Criftal

- `sci_gcse_stat.inc` and `sci_gcse_alg.inc`: some lines put together from pieces are whole sentences now. The English on the screen is the same.
- `sci.c`: a page's notes are taken from the language as a whole before they are wrapped.
- A few GCSE lines still put a single word into a sentence. I left them; they can read stiffly in a language.
- A new form needs a line in each of `cgos/lang/fr.tsv`, `es`, `pt`, `it`, `nl`, or one in `same.txt`. If a translated name is over 18 letters, add `Name (list)` with a short one.

## Notes

- Inbox: two notes, both followed. Contributors is translated and the old Supporters texts are gone. `v200subjsearch` is merged with the four places taken from the worked-out merge.
- Other repositories: no branches, no changes. The installer has to learn to send `CGLANGxx.CGP`; docs/PARTS-FORMAT.md says how. Its mark is `CGLANG_1`, not the build's set id, so it must not be deleted as "another build's file".

## The 30 least certain lines of each language

For native speakers. "Short" is the form in a list, where 18 letters fit.
### Français

| English | Ours | In doubt |
|---|---|---|
| Stretch | Dilatation | dilatation, or affinité? |
| Route Inspection (short, in lists) | Postier chinois | known as "postier chinois"? |
| Facts to Learn (short, in lists) | À retenir | à retenir |
| Partial Fractions | Éléments simples | for the topic's name |
| Colour-blind Safe | Daltonisme | enough on its own? |
| Behind Menus | Derrière les menus | dimmed screen behind a menu |
| Opening Animations | Animations: ouvrir | ouvrir, or à l'ouverture |
| Selector Animation | Animer sélecteur | short for the moving highlight |
| Key Repeat | Répétition touches |  |
| Must Know | À savoir par cœur | formulas to learn |
| Allocation, Hungarian | Affectation, hongroise | affectation, méthode hongroise |
| Actual significance level | Seuil réel | seuil réel, or risque réel? |
| Complementary function | Solution de l'équation homogène |  |
| Small Angles | Petits angles |  |
| Trapezium Rule | Méthode des trapèzes | méthode, or règle? |
| Change the Subject (short, in lists) | Isoler | isoler une lettre |
| Lens Equation (short, in lists) | Conjugaison | relation de conjugaison |
| Percentage Points (short, in lists) | Quantiles | quantiles |
| Orders from Rates (short, in lists) | Trouver l'ordre |  |
| Count Rate, Dead Time | Taux, temps mort | taux de comptage |
| Banked, Vertical (short, in lists) | Virage, vertical | virage relevé |
| Joined Flywheels (short, in lists) | Volants accouplés |  |
| Back Titration (short, in lists) | Titrage en retour |  |
| Mark and Recapture (short, in lists) | Capture-recapture |  |
| Congruent, Similar (short, in lists) | Isométrie | isométrie for congruent |
| Error Interval (short, in lists) | Encadrement | encadrement |
| Speed (Impulse) (short, in lists) | Vitesse (influx) | influx nerveux |
| Trace Tables (short, in lists) | Tables de trace |  |
| Repeated % Change (short, in lists) | % successifs |  |
| What do you study? | Qu'étudiez-vous ? | a bit formal? |

### Español

| English | Ours | In doubt |
|---|---|---|
| Stretch | Dilatación | dilatación, or estiramiento? |
| Route Inspection (short, in lists) | Cartero chino | cartero chino |
| Standardise | Tipificar | tipificar, in every country? |
| Partial Fractions | Fracciones simples | simples, or parciales? |
| Two-Way Table (short, in lists) | Tabla de conting. | tabla de contingencia |
| Trapezium Rule | Regla del trapecio |  |
| Battery Saver | Ahorro de pilas | pilas, or batería? |
| Colour-blind Safe | Modo daltónico |  |
| Behind Menus | Detrás de menús | dimmed screen behind a menu |
| Selector Animation | Animar selector |  |
| Start-up | Encendido | encendido |
| Must Know | Para memorizar | formulas to learn |
| A-level maths and sciences, GCSE maths | mates y ciencias A-level, mates GCSE | "mates": too casual? |
| Whole exam questions, part by part | Ejercicios de examen, parte por parte | parte, or apartado? |
| every answer, with the Working to write | cada respuesta, con los pasos a escribir |  |
| Allocation, Hungarian | Asignación, húngaro | húngaro |
| Actual significance level | Nivel de significación real |  |
| Impulse | Impulso | impulso beside "impulso nervioso" |
| Momentum, Collisions (short, in lists) | Momento, choques | momento, or cantidad de movimiento? |
| Banked, Vertical (short, in lists) | Peralte, vertical | peralte |
| Projectile Motion (short, in lists) | Tiro parabólico | tiro parabólico |
| Back Titration (short, in lists) | Por retroceso | por retroceso |
| Mean Titre (short, in lists) | Volumen medio | volumen medio |
| Workers and Time (short, in lists) | Obreros y tiempo | obreros, or trabajadores? |
| Averages and Range (short, in lists) | Promedios y rango | promedios |
| Flux and Linkage (short, in lists) | Flujo concatenado | flujo concatenado |
| Share in a Ratio (short, in lists) | Reparto |  |
| Words to Algebra (short, in lists) | Pasar a álgebra |  |
| Quadrats, Density (short, in lists) | Cuadrantes | cuadrantes, or parcelas? |
| Trace Tables (short, in lists) | Tablas de traza |  |

### Português

| English | Ours | In doubt |
|---|---|---|
| Stretch | Dilatação | dilatação |
| Standardise | Padronizar | padronizar: Brazilian? |
| Route Inspection (short, in lists) | Carteiro chinês | carteiro chinês |
| Allocation, Hungarian | Afetação, húngaro | afetação |
| Must Know | A saber de cor | "de cor" |
| Proof | Demonstração | demonstração, or prova? |
| Algebraic Proof (short, in lists) | Prova algébrica | prova |
| Two-Way Table (short, in lists) | Tab. de conting. | tabela de contingência |
| My Subjects | As disciplinas | without "minhas", for its length |
| Battery Saver | Poupança pilhas |  |
| Selector Animation | Animar seletor |  |
| Behind Menus | Atrás dos menus | dimmed screen behind a menu |
| Start-up | Arranque | arranque |
| Finite State Machine | Autómato finito | autómato finito |
| Spearman's Rank (short, in lists) | Postos de Spearman | postos, or ordens? |
| Percentage Points (short, in lists) | Pontos percentuais |  |
| Quadrats, Density (short, in lists) | Quadrados | quadrados |
| Two Speeds, Ratios (short, in lists) | Duas rapidezes | rapidezes: does anyone write it? |
| Speed (Impulse) (short, in lists) | Impulso: rapidez |  |
| Flux and Linkage (short, in lists) | Fluxo ligado | fluxo ligado |
| Back Titration (short, in lists) | Por retorno |  |
| Facts to Learn (short, in lists) | Factos a decorar | decorar |
| Banked, Vertical (short, in lists) | Curva, vertical |  |
| Special Sequences (short, in lists) | Sucessões | sucessões |
| Recurring Decimal (short, in lists) | Dízima periódica | dízima periódica |
| t-Test, Paired (short, in lists) | t emparelhado | emparelhado |
| Oxidation State (short, in lists) | Número de oxidação |  |
| Trace Tables (short, in lists) | Tab. de traçagem | traçagem |
| Mark and Recapture (short, in lists) | Recaptura |  |
| Complementary function | Solução da homogénea |  |

### Italiano

| English | Ours | In doubt |
|---|---|---|
| Stretch | Dilatazione | dilatazione, or stiramento? |
| Route Inspection (short, in lists) | Postino cinese | postino cinese |
| What do you study? | Che cosa si studia? | neutral, without "tu" |
| Whole exam questions, part by part | Interi quesiti d'esame, punto per punto | quesiti beside esercizi |
| Working | Passaggi |  |
| Partial Fractions | Fratti semplici | fratti semplici |
| Selector Animation | Anima selettore |  |
| Key Repeat | Ripetizione tasti |  |
| Colour-blind Safe | Modalità daltonici |  |
| Opening Animations | Animazioni apertura | short for "di apertura" |
| Battery Saver | Risparmio pile |  |
| Must Know | Da sapere a memoria |  |
| Words to Algebra (short, in lists) | Dal testo alle x | "dal testo alle x" |
| Averages and Range (short, in lists) | Medie e range | range, or campo di variazione? |
| Expected Pay-off (short, in lists) | Payoff atteso | payoff |
| Bin Packing (short, in lists) | Bin packing | left in English |
| Percentage Points (short, in lists) | Punti percentuali | quantili? |
| Change the Subject (short, in lists) | Esplicitare | esplicitare |
| Banked, Vertical (short, in lists) | Curva, verticale |  |
| Potential Divider (short, in lists) | Part. di tensione |  |
| Workers and Time (short, in lists) | Operai e tempo | operai |
| Storage, Devices (short, in lists) | Memorie | memorie |
| Mark and Recapture (short, in lists) | Ricattura |  |
| Back Titration (short, in lists) | Retrotitolazione | retrotitolazione |
| Lens Equation (short, in lists) | Eq. delle lenti |  |
| Congruent, Similar (short, in lists) | Congruenti, simili |  |
| Allocation, Hungarian | Assegnazione, ungherese |  |
| Trapezium Rule | Regola dei trapezi |  |
| Finite State Machine | Automa a stati finiti |  |
| Deflected by Plates | Deflessione tra armature |  |

### Nederlands

| English | Ours | In doubt |
|---|---|---|
| Stretch | Uitrekking | uitrekking, or vermenigvuldiging t.o.v. een as? |
| Route Inspection | Route-inspectie | left close to English |
| Partial Fractions | Breuksplitsing | breuksplitsing |
| Completing the square | Kwadraat afsplitsen | kwadraat afsplitsen |
| Trapezium Rule | Trapeziumregel |  |
| Working | Uitwerking |  |
| Key Repeat | Toetsherhaling |  |
| Colour-blind Safe | Kleurenblindmodus |  |
| Behind Menus | Achter menu's | dimmed screen behind a menu |
| Must Know | Uit het hoofd | uit het hoofd |
| What do you study? | Wat studeert u? | "u", and studeren at school |
| Tick [OK] | Aanvinken [OK] |  |
| A-level maths and sciences, GCSE maths | A-level wiskunde en exact, GCSE wiskunde | "exact" for sciences |
| Impulse | Stoot | stoot (impuls is momentum) |
| Angular Impulse (short, in lists) | Stootmoment | stootmoment |
| Describe the Move (short, in lists) | Welke verplaatsing |  |
| Moves and Vectors (short, in lists) | Verplaatsingen | verplaatsingen, or transformaties? |
| Joined Shapes (short, in lists) | Samengesteld |  |
| Congruence Proof (short, in lists) | Congruentiebewijs |  |
| Young Modulus (short, in lists) | Elasticiteitsmod. | elasticiteitsmodulus |
| Inverse Square Law (short, in lists) | Kwadratenwet | kwadratenwet |
| Shifts and Masks (short, in lists) | Schuiven, maskers |  |
| Trace Tables (short, in lists) | Traceertabellen |  |
| Spearman's Rank (short, in lists) | Spearman |  |
| Quadrats, Density (short, in lists) | Kwadranten | kwadranten |
| Allocation, Hungarian | Toewijzing, Hongaars |  |
| Mean of Grouped Data | Gemiddelde van klassen | klassen |
| Sex-Linked Cross (short, in lists) | X-gebonden | X-gebonden |
| Mean Titre (short, in lists) | Gem. titervolume |  |
| Resistivity (short, in lists) | Soort. weerstand | soortelijke weerstand |
