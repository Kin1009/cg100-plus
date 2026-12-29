# REPORT v210perf, all keys

Milliseconds from a key to the last change of the screen (a blinking cursor not counted), in the emulated calculator: 2.0.2, main (7bc82ce1e), this branch. Written by a script from the measurements of [REPORT-v210perf.md](REPORT-v210perf.md).
After BACK from a page to HOME's search, main has the page gone sooner but the list of results only half a second later: its number leaves the list out in Light.

## Screens 2.0.2 had

| screen | key | Light 2.0.2 | main | after | OLED 2.0.2 | main | after |
|---|---|---|---|---|---|---|---|
| HOME | 1 RIGHT | 3 | 3 | 3 | 21 | 21 | 20 |
| HOME | 2 DOWN | 3 | 3 | 3 | 27 | 28 | 26 |
| HOME | 3 LEFT | 3 | 3 | 3 | 20 | 20 | 19 |
| HOME | 4 UP | 3 | 3 | 3 | 27 | 28 | 27 |
| HOME | 5 PGDOWN | 3 | 3 | 3 | 28 | 29 | 28 |
| HOME | 6 PGUP | 3 | 3 | 3 | 28 | 29 | 27 |
| HOME | 7 TOOLS | 24 | 24 | 24 | 88 | 89 | 86 |
| HOME | 8 BACK | 14 | 14 | 14 | 47 | 47 | 46 |
| HOME search | 1 Q | 92 | 95 | 94 | 103 | 107 | 105 |
| HOME search | 2 U | 76 | 75 | 74 | 92 | 94 | 91 |
| HOME search | 3 A | 91 | 95 | 93 | 103 | 108 | 106 |
| HOME search | 4 D | 72 | 75 | 74 | 89 | 95 | 91 |
| HOME search | 5 DOWN | 2 | 2 | 2 | 17 | 17 | 15 |
| HOME search | 6 DOWN | 2 | 2 | 2 | 15 | 16 | 14 |
| HOME search | 7 BACK | 14 | 14 | 14 | 47 | 48 | 46 |
| Calculate typing | 1 1 | 7 | 7 | 7 | 15 | 16 | 15 |
| Calculate typing | 2 PLUS | 7 | 7 | 7 | 15 | 16 | 15 |
| Calculate typing | 3 2 | 7 | 7 | 7 | 15 | 16 | 16 |
| Calculate typing | 4 FRAC | 9 | 9 | 9 | 18 | 19 | 18 |
| Calculate typing | 5 3 | 9 | 9 | 9 | 17 | 18 | 17 |
| Calculate typing | 6 RIGHT | 9 | 9 | 9 | 18 | 19 | 19 |
| Calculate typing | 7 LEFT | 9 | 9 | 9 | 18 | 19 | 19 |
| Calculate typing | 8 DEL | 9 | 9 | 9 | 17 | 18 | 17 |
| Calculate typing | 9 EXE | 15 | 16 | 15 | 55 | 56 | 55 |
| Calculate typing | 10 UP | 9 | 9 | 9 | 26 | 27 | 26 |
| Calculate typing | 11 UP | 9 | 9 | 9 | 18 | 18 | 18 |
| Calculate typing | 12 DOWN | 9 | 9 | 9 | 18 | 18 | 18 |
| Calculate typing | 13 DOWN | 9 | 9 | 9 | 17 | 18 | 17 |
| Calculate typing | 14 SQRT | 10 | 10 | 10 | 19 | 20 | 20 |
| Calculate history | 1 UP | 10 | 10 | 10 | 26 | 27 | 27 |
| Calculate history | 2 UP | 10 | 10 | 10 | 23 | 24 | 24 |
| Calculate history | 3 UP | 10 | 10 | 10 | 22 | 23 | 23 |
| Calculate history | 4 UP | 10 | 10 | 10 | 24 | 24 | 24 |
| Calculate history | 5 DOWN | 10 | 10 | 10 | 23 | 23 | 23 |
| Calculate history | 6 DOWN | 10 | 10 | 10 | 23 | 24 | 23 |
| Calculate history | 7 1 | 10 | 10 | 10 | 20 | 20 | 20 |
| Calculate history | 8 2 | 10 | 10 | 10 | 20 | 21 | 20 |
| Calculate history | 9 EXE | 21 | 21 | 21 | 78 | 79 | 77 |
| Calculate menus | 1 TOOLS | 18 | 18 | 18 | 67 | 69 | 66 |
| Calculate menus | 2 DOWN | 3 | 3 | 3 | 20 | 20 | 18 |
| Calculate menus | 3 DOWN | 3 | 3 | 3 | 21 | 21 | 19 |
| Calculate menus | 4 BACK | 6 | 6 | 6 | 23 | 24 | 24 |
| Calculate menus | 5 SETTINGS | 14 | 15 | 15 | 64 | 66 | 63 |
| Calculate menus | 6 DOWN | 3 | 3 | 3 | 23 | 23 | 21 |
| Calculate menus | 7 DOWN | 3 | 4 | 4 | 23 | 24 | 21 |
| Calculate menus | 8 DOWN | 4 | 4 | 4 | 23 | 23 | 21 |
| Calculate menus | 9 OK | 12 | 12 | 12 | 61 | 62 | 60 |
| Calculate menus | 10 BACK | 14 | 15 | 15 | 70 | 71 | 69 |
| Calculate menus | 11 BACK | 6 | 6 | 6 | 23 | 24 | 24 |
| Calculate menus | 12 FORMAT | 6 | 6 | 6 | 14 | 15 | 14 |
| Calculate menus | 13 BACK | 6 | 6 | 6 | 14 | 15 | 14 |
| Calculate menus | 14 CATALOG | 26 | 26 | 26 | 72 | 73 | 71 |
| Calculate menus | 15 DOWN | 3 | 3 | 3 | 17 | 17 | 15 |
| Calculate menus | 16 DOWN | 3 | 3 | 3 | 15 | 16 | 14 |
| Calculate menus | 17 BACK | 6 | 6 | 6 | 23 | 24 | 24 |
| Calculate menus | 18 VARIABLE | 17 | 17 | 17 | 63 | 64 | 62 |
| Calculate menus | 19 DOWN | 11 | 11 | 11 | 29 | 29 | 27 |
| Calculate menus | 20 BACK | 6 | 6 | 6 | 23 | 24 | 24 |
| Graph list | 1 UP | 13 | 13 | 13 | 27 | 28 | 26 |
| Graph list | 2 UP | 13 | 13 | 13 | 28 | 29 | 27 |
| Graph list | 3 DOWN | 13 | 13 | 13 | 28 | 29 | 27 |
| Graph list | 4 TOOLS | 23 | 24 | 24 | 86 | 88 | 84 |
| Graph list | 5 DOWN | 3 | 3 | 3 | 22 | 22 | 20 |
| Graph list | 6 BACK | 13 | 14 | 14 | 39 | 40 | 38 |
| Graph list | 7 SETTINGS | 23 | 23 | 23 | 86 | 88 | 84 |
| Graph list | 8 BACK | 13 | 13 | 13 | 39 | 39 | 38 |
| Graph list | 9 1 | 13 | 13 | 13 | 21 | 22 | 22 |
| Graph | 1 EXE | 75 | 76 | 73 | 106 | 108 | 104 |
| Graph | 2 RIGHT | 75 | 76 | 72 | 104 | 105 | 102 |
| Graph | 3 LEFT | 74 | 76 | 72 | 101 | 103 | 99 |
| Graph | 4 UP | 52 | 53 | 51 | 78 | 79 | 77 |
| Graph | 5 PLUS | 67 | 68 | 65 | 91 | 92 | 89 |
| Graph | 6 MINUS | 74 | 75 | 72 | 101 | 102 | 99 |
| Graph | 7 TOOLS | 13 | 13 | 13 | 70 | 70 | 68 |
| Graph | 8 DOWN | 3 | 3 | 3 | 22 | 22 | 20 |
| Graph | 9 BACK | 5 | 5 | 5 | 32 | 32 | 32 |
| Trace | 1 3 | 293 | 311 | 255 | 377 | 395 | 339 |
| Trace | 2 RIGHT | 9 | 9 | 9 | 22 | 23 | 22 |
| Trace | 3 RIGHT | 9 | 9 | 9 | 19 | 19 | 19 |
| Trace | 4 RIGHT | 9 | 9 | 9 | 18 | 19 | 18 |
| Trace | 5 LEFT | 9 | 9 | 9 | 18 | 19 | 18 |
| Trace | 6 DOWN | 126 | 130 | 122 | 141 | 146 | 137 |
| Trace | 7 RIGHT | 18 | 18 | 18 | 32 | 33 | 32 |
| Trace | 8 RIGHT | 18 | 18 | 18 | 29 | 30 | 29 |
| Trace | 9 UP | 121 | 126 | 117 | 135 | 140 | 131 |
| Trace | 10 DOWN | 126 | 131 | 122 | 143 | 148 | 139 |
| Trace | 11 OK | 28 | 28 | 28 | 36 | 37 | 37 |
| Trace | 12 BACK | 15 | 15 | 15 | 25 | 26 | 26 |
| Trace, family | 1 3 | 206 | 221 | 171 | 298 | 314 | 261 |
| Trace, family | 2 RIGHT | 16 | 16 | 16 | 26 | 27 | 26 |
| Trace, family | 3 RIGHT | 16 | 16 | 16 | 25 | 25 | 25 |
| Trace, family | 4 DOWN | 17 | 17 | 17 | 25 | 25 | 24 |
| Trace, family | 5 DOWN | 17 | 17 | 16 | 25 | 26 | 25 |
| Trace, family | 6 DOWN | 17 | 17 | 16 | 26 | 26 | 25 |
| Trace, family | 7 LEFT | 16 | 17 | 16 | 26 | 26 | 25 |
| Trace, family | 8 UP | 16 | 17 | 16 | 23 | 24 | 23 |
| Graph Solve | 1 1 | 21 | 21 | 21 | 99 | 99 | 98 |
| Graph Solve | 2 OK | 291 | 305 | 162 | 314 | 328 | 184 |
| Graph Solve | 3 RIGHT | 10 | 10 | 10 | 19 | 20 | 19 |
| Graph Solve | 4 BACK | 5 | 5 | 5 | 18 | 18 | 18 |
| Graph Solve | 5 TOOLS | 13 | 13 | 13 | 70 | 70 | 68 |
| Graph Solve | 6 2 | 13 | 14 | 13 | 75 | 77 | 74 |
| Graph Solve | 7 4 | 23 | 23 | 22 | 50 | 50 | 50 |
| Graph Solve | 8 OK | 39 | 39 | 39 | 67 | 68 | 67 |
| Graph Solve | 9 OK | 286 | 287 | 74 | 316 | 317 | 103 |
| Graph Solve | 10 RIGHT | 13 | 13 | 12 | 24 | 24 | 23 |
| Graph Solve | 11 BACK | 5 | 5 | 5 | 19 | 20 | 19 |
| View Window | 1 OK | 21 | 21 | 21 | 84 | 85 | 82 |
| View Window | 2 DOWN | 3 | 3 | 3 | 22 | 22 | 20 |
| View Window | 3 DOWN | 3 | 3 | 3 | 21 | 22 | 19 |
| View Window | 4 ALPHA | 3 | 3 | 3 | 17 | 17 | 17 |
| View Window | 5 ALPHA | 3 | 3 | 3 | 17 | 17 | 17 |
| View Window | 6 5 | 2 | 2 | 2 | 8 | 9 | 9 |
| View Window | 7 EXE | 26 | 27 | 27 | 91 | 92 | 90 |
| View Window | 8 BACK | 13 | 13 | 13 | 37 | 38 | 37 |
| Table | 1 DOWN | 10 | 10 | 9 | 22 | 23 | 22 |
| Table | 2 DOWN | 10 | 10 | 9 | 22 | 23 | 21 |
| Table | 3 DOWN | 10 | 10 | 9 | 22 | 23 | 22 |
| Table | 4 DOWN | 10 | 11 | 10 | 24 | 25 | 23 |
| Table | 5 RIGHT | 11 | 11 | 10 | 21 | 22 | 21 |
| Table | 6 LEFT | 10 | 10 | 9 | 22 | 22 | 21 |
| Table | 7 UP | 10 | 10 | 10 | 22 | 23 | 22 |
| Table | 8 TOOLS | 19 | 19 | 18 | 72 | 73 | 70 |
| Table | 9 BACK | 10 | 10 | 10 | 30 | 31 | 30 |
| Equation | 1 DOWN | 9 | 9 | 9 | 32 | 33 | 31 |
| Equation | 2 DOWN | 9 | 9 | 9 | 30 | 31 | 28 |
| Equation | 3 UP | 9 | 9 | 9 | 31 | 32 | 29 |
| Equation | 4 OK | 14 | 14 | 14 | 43 | 44 | 42 |
| Equation | 5 DOWN | 14 | 14 | 14 | 32 | 33 | 31 |
| Equation | 6 BACK | 9 | 9 | 9 | 36 | 37 | 34 |
| Equation | 7 1 | 9 | 9 | 9 | 19 | 20 | 20 |
| Equation | 8 2 | 9 | 9 | 9 | 19 | 20 | 20 |
| Equation | 9 1 | 9 | 9 | 9 | 19 | 20 | 20 |
| Equation | 10 EXE | 14 | 14 | 14 | 43 | 44 | 42 |
| Equation | 11 3 | 14 | 14 | 14 | 24 | 25 | 24 |
| Equation | 12 EXE | 7 | 7 | 7 | 25 | 26 | 25 |
| Equation | 13 2 | 7 | 7 | 7 | 15 | 16 | 16 |
| Equation | 14 EXE | 7 | 7 | 7 | 17 | 18 | 17 |
| Equation | 15 EXE | 8 | 8 | 8 | 25 | 26 | 25 |
| Equation | 16 BACK | 6 | 6 | 6 | 21 | 22 | 21 |
| Trig Solve | 1 NEXTTAB | 155 | 170 | 125 | 151 | 167 | 121 |
| Trig Solve | 2 TOOLS | 229 | 229 | 181 | 306 | 310 | 259 |
| Trig Solve | 3 BACK | 29 | 21 | 21 | 52 | 45 | 44 |
| Trig Solve | 4 PREVTAB | 11 | 12 | 12 | 32 | 36 | 36 |
| Distribution | 1 DOWN | 9 | 9 | 9 | 32 | 33 | 30 |
| Distribution | 2 UP | 9 | 9 | 9 | 30 | 31 | 28 |
| Distribution | 3 OK | 11 | 11 | 11 | 35 | 36 | 36 |
| Distribution | 4 DOWN | 11 | 11 | 11 | 26 | 27 | 26 |
| Distribution | 5 5 | 11 | 11 | 11 | 22 | 22 | 22 |
| Distribution | 6 EXE | 16 | 16 | 15 | 68 | 69 | 67 |
| Distribution | 7 BACK | 11 | 11 | 11 | 36 | 37 | 36 |
| Statistics | 1 UP | 7 | 7 | 7 | 19 | 20 | 19 |
| Statistics | 2 UP | 7 | 7 | 7 | 19 | 19 | 19 |
| Statistics | 3 UP | 7 | 7 | 7 | 19 | 20 | 19 |
| Statistics | 4 UP | 7 | 7 | 7 | 18 | 19 | 19 |
| Statistics | 5 DOWN | 7 | 7 | 7 | 19 | 19 | 19 |
| Statistics | 6 RIGHT | 7 | 7 | 7 | 20 | 21 | 20 |
| Statistics | 7 LEFT | 7 | 7 | 7 | 18 | 18 | 18 |
| Statistics | 8 TOOLS | 14 | 15 | 15 | 70 | 71 | 69 |
| Statistics | 9 DOWN | 3 | 3 | 3 | 20 | 20 | 18 |
| Statistics | 10 BACK | 7 | 7 | 7 | 28 | 29 | 29 |
| Statistics | 11 SETTINGS | 16 | 16 | 16 | 71 | 72 | 70 |
| Statistics | 12 DOWN | 3 | 3 | 3 | 23 | 23 | 21 |
| Statistics | 13 BACK | 7 | 7 | 7 | 28 | 29 | 29 |
| Statistics | 14 9 | 8 | 8 | 8 | 17 | 18 | 18 |
| Statistics | 15 EXE | 7 | 7 | 7 | 20 | 21 | 20 |
| Spreadsheet | 1 DOWN | 7 | 7 | 7 | 17 | 18 | 18 |
| Spreadsheet | 2 DOWN | 7 | 7 | 7 | 17 | 18 | 18 |
| Spreadsheet | 3 RIGHT | 7 | 7 | 7 | 18 | 19 | 18 |
| Spreadsheet | 4 1 | 9 | 9 | 9 | 16 | 17 | 17 |
| Spreadsheet | 5 2 | 9 | 9 | 9 | 17 | 18 | 17 |
| Spreadsheet | 6 EXE | 9 | 9 | 9 | 20 | 21 | 20 |
| Spreadsheet | 7 UP | 8 | 8 | 8 | 20 | 20 | 20 |
| Spreadsheet | 8 LEFT | 8 | 8 | 8 | 19 | 20 | 19 |
| Spreadsheet | 9 TOOLS | 15 | 16 | 16 | 66 | 68 | 65 |
| Spreadsheet | 10 BACK | 8 | 8 | 8 | 27 | 28 | 27 |
| Geometry | 1 RIGHT | 27 | 27 | 27 | 39 | 39 | 39 |
| Geometry | 2 LEFT | 27 | 27 | 27 | 38 | 39 | 38 |
| Geometry | 3 1 | 12 | 12 | 12 | 30 | 30 | 30 |
| Financial | 1 RIGHT | 17 | 17 | 17 | 28 | 28 | 28 |
| Financial | 2 DOWN | 17 | 17 | 17 | 31 | 31 | 31 |
| Financial | 3 OK | 12 | 12 | 12 | 34 | 34 | 34 |
| Financial | 4 DOWN | 12 | 12 | 12 | 27 | 27 | 28 |
| Prob Sim | 1 DOWN | 8 | 8 | 8 | 30 | 31 | 28 |
| Prob Sim | 2 DOWN | 8 | 8 | 8 | 29 | 30 | 27 |
| Prob Sim | 3 OK | 10 | 10 | 10 | 33 | 34 | 33 |
| Prob Sim | 4 EXE | 15 | 15 | 15 | 66 | 66 | 65 |
| System | 1 DOWN | 15 | 15 | 15 | 29 | 29 | 28 |
| System | 2 DOWN | 15 | 15 | 15 | 29 | 29 | 28 |
| System | 3 DOWN | 15 | 15 | 15 | 29 | 29 | 28 |
| System | 4 UP | 15 | 15 | 15 | 29 | 29 | 28 |
| System | 5 OK | 10 | 10 | 9 | 32 | 32 | 30 |
| System | 6 DOWN | 6 | 7 | 6 | 13 | 13 | 13 |
| System | 7 BACK | 15 | 15 | 15 | 41 | 41 | 40 |
| Database | 1 DOWN | 10 | 9 | 9 | 29 | 28 | 26 |
| Database | 2 DOWN | 11 | 10 | 10 | 27 | 27 | 25 |
| Database | 3 UP | 10 | 9 | 9 | 29 | 28 | 26 |
| Database | 4 OK | 20 | 20 | 20 | 43 | 43 | 42 |
| Database | 5 BACK | 10 | 9 | 9 | 33 | 33 | 31 |
| Database | 6 DOWN | 11 | 10 | 10 | 27 | 27 | 25 |
| Database | 7 OK | 31 | 32 | 32 | 44 | 46 | 45 |
| Database | 8 DOWN | 5 | 5 | 5 | 16 | 16 | 15 |
| Database | 9 DOWN | 5 | 5 | 5 | 16 | 16 | 15 |
| Database | 10 BACK | 11 | 10 | 10 | 32 | 32 | 30 |
| Periodic Table | 1 RIGHT | 14 | 14 | 14 | 42 | 42 | 42 |
| Periodic Table | 2 RIGHT | 14 | 14 | 14 | 43 | 44 | 43 |
| Periodic Table | 3 DOWN | 14 | 14 | 14 | 46 | 46 | 46 |
| Periodic Table | 4 OK | 42 | 42 | 42 | 64 | 64 | 64 |
| Periodic Table | 5 BACK | 14 | 14 | 14 | 58 | 58 | 58 |
| Periodic Table | 6 PLUS | 209 | 209 | 206 | 243 | 244 | 241 |
| Formulae | 1 OK | 48 | 51 | 49 | 77 | 79 | 75 |
| Formulae | 2 DOWN | 13 | 13 | 13 | 30 | 30 | 28 |
| Formulae | 3 PGDOWN | 12 | 12 | 12 | 51 | 54 | 45 |
| Formulae | 4 OK | 219 | 229 | 169 | 243 | 255 | 194 |
| Formulae | 5 DOWN | 13 | 13 | 13 | 26 | 27 | 26 |
| Formulae | 6 BACK | 12 | 12 | 12 | 52 | 55 | 46 |
| Notes | 1 2 | 45 | 43 | 38 | 65 | 64 | 58 |
| Notes | 2 DOWN | 12 | 12 | 12 | 17 | 17 | 17 |
| Notes | 3 DOWN | 12 | 12 | 12 | 17 | 17 | 17 |
| Notes | 4 UP | 12 | 12 | 12 | 17 | 17 | 17 |
| Notes | 5 PGDOWN | 12 | 12 | 12 | 17 | 17 | 17 |
| Notes | 6 PLUS | 47 | 47 | 41 | 69 | 70 | 63 |
| Notes | 7 BACK | 11 | 11 | 11 | 37 | 38 | 37 |
| Sliders | 1 4 | 46 | 47 | 44 | 72 | 73 | 70 |
| Sliders | 2 RIGHT | 40 | 41 | 39 | 59 | 60 | 58 |
| Sliders | 3 RIGHT | 39 | 40 | 38 | 57 | 58 | 56 |
| Sliders | 4 LEFT | 33 | 33 | 32 | 51 | 51 | 50 |
| Sliders | 5 DOWN | 36 | 37 | 35 | 48 | 48 | 47 |
| Sliders | 6 RIGHT | 39 | 40 | 37 | 57 | 58 | 56 |
| Sliders | 7 2 | 40 | 40 | 39 | 87 | 88 | 86 |
| Sliders | 8 EXE | 39 | 40 | 38 | 64 | 65 | 63 |
| Sliders | 9 BACK | 26 | 26 | 25 | 46 | 46 | 45 |
| Circle | 1 OK | 117 | 118 | 116 | 152 | 153 | 152 |
| Circle | 2 RIGHT | 145 | 145 | 143 | 185 | 186 | 184 |
| Circle | 3 UP | 121 | 122 | 120 | 177 | 177 | 175 |
| Circle | 4 PLUS | 114 | 115 | 67 | 175 | 175 | 174 |
| Question list | 1 0 | 315 | 277 | 213 | 9 | 9 | 9 |
| Question list | 2 DOWN | 2 | 2 | 2 | 28 | 29 | 28 |
| Question list | 3 DOWN | 2 | 2 | 2 | 30 | 30 | 29 |
| Question list | 4 PGDOWN | 4 | 4 | 4 | 21 | 22 | 20 |
| Question list | 5 T | 125 | 129 | 126 | 9 | 9 | 9 |
| Question list | 6 A | 95 | 95 | 94 | 92 | 158 | 88 |
| Question list | 7 OK | 11 | 11 | 11 | 21 | 21 | 21 |
| Question list | 8 BACK | 58 | 58 | 58 | 24 | 24 | 23 |
| Question list | 9 BACK | 14 | 14 | 14 | 21 | 20 | 20 |
| Question list | 10 0 | 61 | 62 | 61 | 22 | 22 | 21 |
| Question solver | 1 EXE | 215 | 225 | 165 | 236 | 248 | 186 |
| Question solver | 2 DOWN | 9 | 9 | 9 | 22 | 23 | 22 |
| Question solver | 3 0 | 10 | 10 | 10 | 19 | 20 | 19 |
| Question solver | 4 EXE | 10 | 10 | 10 | 23 | 24 | 23 |
| Question solver | 5 DOWN | 10 | 10 | 10 | 23 | 23 | 23 |
| Question solver | 6 9 | 10 | 10 | 10 | 19 | 20 | 20 |
| Question solver | 7 EXE | 10 | 10 | 10 | 23 | 24 | 23 |
| Question solver | 8 2 | 11 | 11 | 11 | 20 | 21 | 20 |
| Question solver | 9 EXE | 11 | 11 | 11 | 30 | 30 | 30 |
| Question solver | 10 NEXTTAB | 231 | 250 | 189 | 252 | 271 | 210 |
| Question solver | 11 DOWN | 14 | 14 | 14 | 31 | 32 | 31 |
| Question solver | 12 DOWN | 14 | 14 | 14 | 31 | 32 | 31 |
| Question solver | 13 PGDOWN | 12 | 12 | 12 | 29 | 30 | 29 |
| Question solver | 14 PREVTAB | 11 | 11 | 11 | 34 | 35 | 35 |
| Question solver, stats | 1 EXE | 214 | 225 | 164 | 234 | 245 | 184 |
| Question solver, stats | 2 DOWN | 9 | 9 | 9 | 20 | 21 | 20 |
| Question solver, stats | 3 DOWN | 9 | 9 | 9 | 21 | 21 | 21 |
| Question solver, stats | 4 DOWN | 9 | 9 | 9 | 21 | 22 | 22 |
| Question solver, stats | 5 UP | 9 | 9 | 9 | 21 | 22 | 21 |
| Must Know | 1 EXE | 52 | 56 | 53 | 81 | 89 | 82 |
| Must Know | 2 DOWN | 10 | 10 | 10 | 24 | 24 | 23 |
| Must Know | 3 DOWN | 10 | 10 | 10 | 22 | 22 | 21 |
| Must Know | 4 PGDOWN | 13 | 13 | 13 | 22 | 22 | 21 |
| Must Know | 5 UP | 13 | 13 | 13 | 22 | 22 | 21 |
| CG100+ settings | 1 OK | 13 | 13 | 13 | 38 | 39 | 38 |
| CG100+ settings | 2 DOWN | 13 | 13 | 13 | 28 | 29 | 28 |
| CG100+ settings | 3 OK | 13 | 13 | 13 | 23 | 24 | 24 |
| CG100+ settings | 4 OK | 13 | 13 | 13 | 23 | 24 | 24 |
| CG100+ settings | 5 DOWN | 13 | 13 | 13 | 27 | 28 | 27 |
| CG100+ settings | 6 DOWN | 13 | 13 | 13 | 27 | 28 | 27 |
| My files | 1 OK | 31 | 32 | 32 | 44 | 46 | 45 |
| My files | 2 DOWN | 5 | 5 | 5 | 16 | 16 | 15 |
| My files | 3 DOWN | 5 | 5 | 5 | 16 | 16 | 15 |
| My files | 4 UP | 5 | 5 | 5 | 16 | 16 | 15 |
| My files | 5 UP | 5 | 5 | 5 | 16 | 16 | 15 |
| My files, table | 1 OK | 110 | 109 | 103 | 134 | 133 | 127 |
| My files, table | 2 DOWN | 14 | 14 | 14 | 26 | 26 | 26 |
| My files, table | 3 DOWN | 14 | 14 | 14 | 26 | 26 | 26 |
| My files, table | 4 RIGHT | 14 | 14 | 14 | 24 | 24 | 24 |
| My files, table | 5 PGDOWN | 14 | 14 | 14 | 35 | 35 | 35 |
| My files, table | 6 BACK | 5 | 5 | 5 | 24 | 24 | 23 |
| My files, text | 1 OK | 202 | 207 | 203 | 226 | 231 | 227 |
| My files, text | 2 DOWN | 20 | 20 | 21 | 46 | 46 | 46 |
| My files, text | 3 DOWN | 20 | 20 | 20 | 47 | 47 | 47 |
| My files, text | 4 PGDOWN | 20 | 21 | 21 | 47 | 47 | 47 |
| My files, text | 5 PLUS | 187 | 194 | 189 | 213 | 220 | 213 |
| My files, text | 6 BACK | 5 | 5 | 5 | 22 | 23 | 21 |
| My files, picture | 1 OK | 12 | 12 | 12 | 17 | 17 | 17 |
| My files, picture | 2 PLUS | 232 | 233 | 206 | 238 | 239 | 212 |
| My files, picture | 3 RIGHT | 740 | 741 | 682 | 771 | 772 | 713 |
| My files, picture | 4 RIGHT | 21 | 21 | 21 | 26 | 26 | 26 |
| My files, picture | 5 MINUS | 21 | 21 | 21 | 26 | 26 | 26 |
| My files, picture | 6 BACK | 5 | 5 | 5 | 23 | 24 | 22 |
| Undo | 1 AC | 6 | 6 | 6 | 14 | 15 | 14 |
| Undo | 2 SHIFT | 6 | 6 | 6 | 24 | 25 | 24 |
| Undo | 3 BACK | 8 | 8 | 8 | 18 | 19 | 18 |
| Conic Graphs | 1 DOWN | 13 | 13 | 13 | 37 | 37 | 35 |
| Conic Graphs | 2 DOWN | 13 | 13 | 13 | 37 | 37 | 34 |
| Conic Graphs | 3 OK | 11 | 11 | 11 | 35 | 98 | 34 |
| Memory | 1 DOWN | 10 | 10 | 10 | 26 | 26 | 25 |
| Memory | 2 NEXTTAB | 88 | 128 | 51 | 119 | 160 | 81 |
| Memory | 3 PREVTAB | 10 | 10 | 10 | 37 | 37 | 36 |
| Apps, one | 1 1 | 58 | 10 | 9 | 82 | 36 | 33 |
| Apps, one | 2 HOME | 14 | 14 | 14 | 48 | 49 | 48 |
| Apps, one | 3 2 | 13 | 14 | 14 | 65 | 67 | 62 |
| Apps, one | 4 HOME | 15 | 15 | 15 | 50 | 50 | 49 |
| Apps, one | 5 3 | 12 | 12 | 12 | 61 | 62 | 58 |
| Apps, one | 6 HOME | 14 | 15 | 15 | 51 | 51 | 50 |
| Apps, one | 7 4 | 9 | 10 | 10 | 50 | 51 | 49 |
| Apps, one | 8 HOME | 15 | 15 | 15 | 49 | 50 | 48 |
| Apps, one | 9 5 | 12 | 12 | 12 | 61 | 126 | 59 |
| Apps, one | 10 HOME | 14 | 14 | 14 | 49 | 49 | 48 |
| Apps, one | 11 6 | 16 | 17 | 17 | 61 | 63 | 61 |
| Apps, one | 12 HOME | 14 | 14 | 14 | 49 | 49 | 48 |
| Apps, one | 13 7 | 11 | 12 | 12 | 53 | 54 | 51 |
| Apps, one | 14 HOME | 15 | 15 | 15 | 48 | 49 | 48 |
| Apps, one | 15 8 | 51 | 51 | 49 | 98 | 131 | 92 |
| Apps, one | 16 HOME | 14 | 14 | 14 | 50 | 50 | 49 |
| Apps, one | 17 1 | 9 | 9 | 9 | 51 | 54 | 51 |
| Apps, one | 18 HOME | 14 | 14 | 14 | 48 | 49 | 48 |
| Apps, one | 19 2 | 12 | 12 | 12 | 59 | 61 | 57 |
| Apps, one | 20 HOME | 15 | 15 | 15 | 50 | 50 | 49 |
| Apps, one | 21 5 | 12 | 12 | 12 | 60 | 62 | 59 |
| Apps, one | 22 HOME | 14 | 14 | 14 | 49 | 49 | 48 |
| Apps, two | 1 9 | 74 | 75 | 71 | 124 | 127 | 119 |
| Apps, two | 2 HOME | 14 | 14 | 14 | 51 | 51 | 50 |
| Apps, two | 3 XTT | 51 | 51 | 49 | 92 | 156 | 88 |
| Apps, two | 4 HOME | 14 | 14 | 14 | 50 | 50 | 49 |
| Apps, two | 5 FRAC | 12 | 13 | 13 | 51 | 54 | 51 |
| Apps, two | 6 HOME | 14 | 14 | 14 | 50 | 95 | 49 |
| Apps, two | 7 SQRT | 95 | 95 | 94 | 136 | 166 | 133 |
| Apps, two | 8 HOME | 14 | 14 | 14 | 50 | 51 | 50 |
| Apps, two | 9 POW | 50 | 51 | 51 | 98 | 100 | 98 |
| Apps, two | 10 HOME | 14 | 14 | 14 | 49 | 50 | 48 |
| Apps, two | 11 SQUARE | 8 | 8 | 8 | 39 | 40 | 38 |
| Apps, two | 12 HOME | 14 | 14 | 14 | 48 | 49 | 48 |
| Apps, two | 13 EXP | 109 | 107 | 53 | 147 | 145 | 93 |
| Apps, two | 14 HOME | 14 | 14 | 14 | 50 | 51 | 49 |
| Apps, two | 15 COMMA | 39 | 40 | 39 | 131 | 84 | 82 |
| Apps, two | 16 HOME | 14 | 15 | 15 | 49 | 50 | 49 |
| Apps, two | 17 SIN | 24 | 24 | 24 | 85 | 115 | 81 |
| Apps, two | 18 HOME | 16 | 16 | 16 | 50 | 51 | 49 |
| Apps, two | 19 COS | 17 | 17 | 17 | 111 | 65 | 62 |
| Apps, two | 20 HOME | 15 | 15 | 15 | 49 | 50 | 49 |
| Apps, two | 21 TAN | 18 | 19 | 19 | 64 | 63 | 61 |
| Apps, two | 22 HOME | 15 | 15 | 15 | 49 | 50 | 49 |
| Apps, two | 23 POW | 18 | 18 | 18 | 57 | 58 | 57 |
| Apps, two | 24 HOME | 15 | 15 | 15 | 49 | 49 | 48 |
| Recursion | 1 DOWN | 8 | 8 | 8 | 22 | 23 | 21 |
| Recursion | 2 DOWN | 7 | 7 | 7 | 20 | 21 | 20 |
| Recursion | 3 UP | 8 | 8 | 8 | 23 | 23 | 22 |
| Recursion | 4 TOOLS | 15 | 15 | 15 | 70 | 71 | 68 |
| Recursion | 5 BACK | 8 | 8 | 9 | 32 | 32 | 31 |
| Recursion | 6 SETTINGS | 18 | 18 | 18 | 74 | 75 | 71 |
| Recursion | 7 BACK | 8 | 8 | 8 | 31 | 32 | 30 |

## Screens of 2.1

| screen | key | Light 2.0.2 | main | after | OLED 2.0.2 | main | after |
|---|---|---|---|---|---|---|---|
| Notes | 1 EXE | – | 30 | 26 | – | 53 | 47 |
| Notes | 2 DOWN | – | 10 | 11 | – | 25 | 24 |
| Notes | 3 DOWN | – | 11 | 11 | – | 24 | 23 |
| Notes | 4 EXE | – | 50 | 43 | – | 72 | 64 |
| Notes | 5 DOWN | – | 10 | 10 | – | 22 | 21 |
| Notes | 6 EXE | – | 14 | 14 | – | 38 | 37 |
| Notes | 7 EXE | – | 134 | 113 | – | 164 | 143 |
| Notes | 8 PGDOWN | – | 29 | 29 | – | 48 | 48 |
| Notes | 9 PGDOWN | – | 13 | 13 | – | 40 | 40 |
| Notes | 10 DOWN | – | 16 | 16 | – | 41 | 41 |
| Notes | 11 DOWN | – | 19 | 19 | – | 48 | 48 |
| Notes | 12 PGUP | – | 13 | 13 | – | 35 | 35 |
| Notes | 13 BACK | – | 53 | 14 | – | 76 | 40 |
| Notes | 14 BACK | – | 11 | 12 | – | 33 | 32 |
| Notes | 15 BACK | – | 11 | 11 | – | 35 | 34 |
| Notes, a drawing | 1 EXE | – | 420 | 320 | – | 446 | 363 |
| Notes, a drawing | 2 PGDOWN | – | 14 | 14 | – | 26 | 25 |
| Notes, a drawing | 3 PGDOWN | – | 14 | 14 | – | 26 | 25 |
| Notes, a drawing | 4 PGDOWN | – | 14 | 14 | – | 26 | 25 |
| Notes, a drawing | 5 PGUP | – | 14 | 14 | – | 26 | 25 |
| Notes, a drawing | 6 DOWN | – | 14 | 14 | – | 31 | 31 |
| Notes, a drawing | 7 UP | – | 14 | 14 | – | 29 | 29 |
| Notes, a drawing | 8 TOOLS | – | 101 | 26 | – | 160 | 86 |
| Notes, a drawing | 9 BACK | – | 14 | 14 | – | 42 | 42 |
| Notes, a drawing | 10 BACK | – | 70 | 138 | – | 641 | 228 |
| Notes, formulas | 1 EXE | – | 276 | 212 | – | 301 | 234 |
| Notes, formulas | 2 PGDOWN | – | 54 | 50 | – | 76 | 72 |
| Notes, formulas | 3 PGDOWN | – | 51 | 46 | – | 72 | 68 |
| Notes, formulas | 4 PGDOWN | – | 29 | 26 | – | 50 | 47 |
| Notes, formulas | 5 DOWN | – | 33 | 30 | – | 52 | 49 |
| Notes, formulas | 6 PGUP | – | 50 | 46 | – | 71 | 67 |
| Notes, formulas | 7 BACK | – | 84 | 158 | – | 680 | 253 |
| Notes, in the search | 1 P | – | 108 | 105 | – | 121 | 118 |
| Notes, in the search | 2 E | – | 132 | 106 | – | 150 | 124 |
| Notes, in the search | 3 N | – | 154 | 142 | – | 181 | 166 |
| Notes, in the search | 4 D | – | 116 | 96 | – | 137 | 114 |
| Notes, in the search | 5 U | – | 120 | 98 | – | 145 | 122 |
| Notes, in the search | 6 L | – | 120 | 100 | – | 127 | 107 |
| Notes, in the search | 7 U | – | 122 | 100 | – | 130 | 108 |
| Notes, in the search | 8 M | – | 121 | 100 | – | 139 | 116 |
| Notes, in the search | 9 DOWN | – | 2 | 2 | – | 16 | 14 |
| Notes, in the search | 10 DOWN | – | 2 | 2 | – | 17 | 15 |
| Notes, a practical | 1 EXE | – | 207 | 139 | – | 226 | 157 |
| Notes, a practical | 2 PGDOWN | – | 36 | 32 | – | 45 | 41 |
| Notes, a practical | 3 PGDOWN | – | 10 | 10 | – | 29 | 29 |
| Notes, a practical | 4 DOWN | – | 11 | 11 | – | 27 | 27 |
| Notes, a practical | 5 BACK | – | 59 | 116 | – | 612 | 208 |
| CAS | 1 EXE | – | 57 | 43 | – | 69 | 56 |
| CAS | 2 7 | – | 5 | 5 | – | 11 | 11 |
| CAS | 3 PLUS | – | 5 | 5 | – | 11 | 11 |
| CAS | 4 XTT | – | 5 | 5 | – | 12 | 12 |
| CAS | 5 EXE | – | 370 | 194 | – | 378 | 202 |
| CAS | 6 TOOLS | – | 26 | 26 | – | 69 | 67 |
| CAS | 7 DOWN | – | 7 | 7 | – | 29 | 28 |
| CAS | 8 BACK | – | 6 | 6 | – | 19 | 19 |
| CAS | 9 LPAR | – | 6 | 6 | – | 12 | 12 |
| CAS | 10 XTT | – | 6 | 6 | – | 12 | 12 |
| CAS | 11 PLUS | – | 6 | 6 | – | 13 | 13 |
| CAS | 12 1 | – | 7 | 7 | – | 13 | 13 |
| CAS | 13 RPAR | – | 7 | 7 | – | 14 | 14 |
| CAS | 14 SQUARE | – | 8 | 8 | – | 15 | 15 |
| CAS | 15 EXE | – | 320 | 144 | – | 328 | 153 |
| CAS | 16 CATALOG | – | 20 | 19 | – | 66 | 64 |
| CAS | 17 DOWN | – | 3 | 3 | – | 20 | 18 |
| CAS | 18 BACK | – | 8 | 8 | – | 22 | 22 |
| Documents | 1 OK | – | 201 | 175 | – | 210 | 187 |
| Documents | 2 DOWN | – | 11 | 11 | – | 19 | 19 |
| Documents | 3 DOWN | – | 11 | 11 | – | 19 | 19 |
| Documents | 4 PGDOWN | – | 12 | 12 | – | 29 | 29 |
| Documents | 5 PGUP | – | 11 | 11 | – | 27 | 27 |
| Documents | 6 OK | – | 13 | 13 | – | 19 | 19 |
| Documents | 7 5 | – | 14 | 14 | – | 20 | 20 |
| Documents | 8 EXE | – | 78 | 69 | – | 93 | 80 |
| Documents | 9 TOOLS | – | 20 | 20 | – | 74 | 72 |
| Documents | 10 BACK | – | 12 | 12 | – | 29 | 29 |
| Documents | 11 BACK | – | 190 | 162 | – | 209 | 180 |
| Units | 1 CATALOG | – | 26 | 26 | – | 76 | 73 |
| Units | 2 BACK | – | 6 | 6 | – | 24 | 23 |
| Units | 3 TOOLS | – | 17 | 17 | – | 65 | 63 |
| Units | 4 BACK | – | 6 | 6 | – | 24 | 23 |
| Units | 5 EXE | – | 8 | 8 | – | 18 | 18 |
| Units, a sum | 1 EXE | – | 13 | 13 | – | 37 | 37 |
| Units, a sum | 2 DOWN | – | 12 | 12 | – | 21 | 21 |
| Units, a sum | 3 DOWN | – | 12 | 12 | – | 21 | 21 |
| Units, a sum | 4 EXE | – | 183 | 138 | – | 226 | 179 |
| Units, a sum | 5 DOWN | – | 12 | 12 | – | 33 | 33 |
| Units, a sum | 6 EXE | – | 21 | 21 | – | 67 | 66 |
| Practise | 1 EXE | – | 243 | 178 | – | 262 | 196 |
| Practise | 2 DOWN | – | 10 | 9 | – | 23 | 22 |
| Practise | 3 DOWN | – | 9 | 10 | – | 22 | 20 |
| Practise | 4 EXE | – | 64 | 62 | – | 87 | 85 |
| Practise | 5 DOWN | – | 12 | 12 | – | 27 | 25 |
| Practise | 6 EXE | – | 92 | 61 | – | 107 | 84 |
| Practise | 7 1 | – | 9 | 9 | – | 15 | 15 |
| Practise | 8 EXE | – | 13 | 14 | – | 32 | 32 |
| Practise | 9 DOWN | – | 8 | 8 | – | 19 | 19 |
| Practise | 10 EXE | – | 32 | 31 | – | 50 | 50 |
| Show Me | 1 EXE | – | 32 | 29 | – | 84 | 80 |
| Show Me | 2 DOWN | – | 3 | 4 | – | 24 | 22 |
| Show Me | 3 DOWN | – | 4 | 4 | – | 24 | 22 |
| Show Me | 4 EXE | – | 8 | 8 | – | 30 | 29 |
| Slope Field | 1 EXE | – | 241 | 181 | – | 301 | 236 |
| Slope Field | 2 DOWN | – | 3 | 3 | – | 20 | 18 |
| Slope Field | 3 DOWN | – | 3 | 3 | – | 22 | 20 |
| Slope Field | 4 DOWN | – | 4 | 4 | – | 24 | 22 |
| Slope Field | 5 EXE | – | 225 | 175 | – | 247 | 195 |
| Slope Field | 6 XTT | – | 13 | 13 | – | 22 | 22 |
| Slope Field | 7 EXE | – | 13 | 13 | – | 26 | 25 |
| Slope Field | 8 0 | – | 13 | 13 | – | 22 | 22 |
| Slope Field | 9 EXE | – | 13 | 13 | – | 26 | 25 |
| Slope Field | 10 1 | – | 14 | 14 | – | 22 | 22 |
| Slope Field | 11 EXE | – | 13 | 13 | – | 23 | 24 |
| Slope Field | 12 EXE | – | 120 | 120 | – | 232 | 170 |
| Slope Field | 13 TOOLS | – | 17 | 17 | – | 86 | 84 |
| Slope Field | 14 BACK | – | 5 | 5 | – | 138 | 138 |
| Slope Field | 15 RIGHT | – | 92 | 92 | – | 136 | 136 |
| GCSE form | 1 EXE | – | 140 | 91 | – | 164 | 114 |
| GCSE form | 2 5 | – | 11 | 11 | – | 20 | 20 |
| GCSE form | 3 EXE | – | 11 | 11 | – | 25 | 25 |
| GCSE form | 4 DOWN | – | 10 | 10 | – | 25 | 24 |
| GCSE form | 5 DOWN | – | 10 | 10 | – | 24 | 24 |
| GCSE sciences | 1 EXE | – | 56 | 31 | – | 79 | 53 |
| GCSE sciences | 2 PGDOWN | – | 10 | 10 | – | 28 | 28 |
| GCSE sciences | 3 PGDOWN | – | 9 | 9 | – | 26 | 26 |
| GCSE sciences | 4 DOWN | – | 10 | 10 | – | 29 | 28 |
| GCSE sciences | 5 BACK | – | 63 | 121 | – | 610 | 209 |
| Subjects | 1 0 | – | 3 | 3 | – | 9 | 9 |
| Subjects | 2 HOME | – | 14 | 14 | – | 20 | 20 |
| Biology | 1 EXE | – | 56 | 31 | – | 81 | 56 |
| Biology | 2 DOWN | – | 10 | 10 | – | 25 | 25 |
| Biology | 3 5 | – | 11 | 11 | – | 21 | 21 |
| Biology | 4 EXE | – | 11 | 11 | – | 26 | 26 |
| Biology | 5 BACK | – | 61 | 116 | – | 606 | 205 |
| Chemistry | 1 EXE | – | 69 | 42 | – | 95 | 67 |
| Chemistry | 2 DOWN | – | 11 | 11 | – | 25 | 25 |
| Chemistry | 3 5 | – | 11 | 11 | – | 21 | 21 |
| Chemistry | 4 EXE | – | 12 | 12 | – | 27 | 27 |
| Chemistry | 5 BACK | – | 59 | 119 | – | 610 | 207 |
| Physics | 1 EXE | – | 76 | 47 | – | 101 | 71 |
| Physics | 2 DOWN | – | 10 | 10 | – | 26 | 25 |
| Physics | 3 5 | – | 11 | 11 | – | 22 | 21 |
| Physics | 4 EXE | – | 12 | 12 | – | 27 | 26 |
| Physics | 5 BACK | – | 96 | 191 | – | 689 | 280 |
| Computer Science | 1 EXE | – | 59 | 45 | – | 75 | 62 |
| Computer Science | 2 DOWN | – | 8 | 8 | – | 20 | 20 |
| Computer Science | 3 DOWN | – | 8 | 8 | – | 20 | 20 |
| Computer Science | 4 BACK | – | 45 | 111 | – | 596 | 200 |
| Further Maths | 1 EXE | – | 416 | 317 | – | 440 | 358 |
| Further Maths | 2 DOWN | – | 11 | 11 | – | 25 | 25 |
| Further Maths | 3 5 | – | 12 | 12 | – | 22 | 21 |
| Further Maths | 4 EXE | – | 12 | 12 | – | 27 | 28 |
| Further Maths | 5 BACK | – | 46 | 103 | – | 594 | 218 |
| numpy | 1 NEXTTAB | – | 487 | 218 | – | 526 | 254 |
| Off and on | 1 AC | – | 790 | 792 | – | 797 | 789 |
| Off and on | 2 ON | – | 42 | 42 | – | 49 | 49 |
