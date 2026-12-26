# Maths: Simultaneous > Any, long whole numbers, TOOLS while typing, Question

All of this is part of the + (CG100+'s own features). With the + off, the apps are CASIO's.

## Simultaneous > Any

CASIO's Simultaneous solves linear equations from a table. Any takes equations of any kind in 2 to 6 letters, and gives
one point that fits them all.

1. Open Equation, choose Simultaneous and press OK.
2. Press UP to go to Any, the last row, and press OK.
3. Choose how many letters: 2 is x and y, 6 is x, y, z, t, u and v. Press OK.
4. Type each equation and press EXE. The = is SHIFT (. The letters other than x are with ALPHA.
5. Press EXE on Execute. FORMAT changes the answer between exact and decimal. AC stops a long search.

| | |
|---|---|
| ![Any, the last row](../shots/casio/any-list.png) | ![How many letters](../shots/casio/any-letters.png) |
| ![Two equations](../shots/casio/any-setup.png) | ![The answer](../shots/casio/any-result.png) |

Limits:

- It gives one point, not all of them: the one with x nearest 0, and the positive one of a pair. The circle and line
  above also meet at x=-4, y=-3.
- "Not Found" means that the search found no point. It does not prove that there is none. "No Solution" does.
- Every equation needs an =, and only the letters you chose.

## Long whole numbers

In Calculate, turn on SETTINGS > Unlimited Integers. Whole-number answers then show every digit, up to 2700 digits
(1000! has 2568). It works with + - × ÷, powers, factorials, brackets, GCD, LCM, MOD, nPr, nCr and roots that come out.
Ans and the letters A to Z keep every digit too. FORMAT shows the answer as ten digits.
SHIFT FORMAT > Prime Factorization splits it into primes. AC stops it. When the last factor is too long to split (over 18
digits, with no factor below 60000), the title says so.

![60! with all 82 digits](../shots/casio/big-factorial.png)

A line with anything else in it, such as π or sin, gives CASIO's usual answer. So does everything with the setting off.

## TOOLS and SETTINGS while typing

In CASIO's apps these keys do nothing while you type in a field. With the + on, in Equation, Solver, Graph&Table,
Statistics, Distribution, Recursion and Num Ineq:

- TOOLS keeps what you typed, as EXE does, and then opens the app's Tools menu.
- SETTINGS opens over the field. BACK returns to what you were typing.

If what you typed has a mistake in it, TOOLS shows the error first, as EXE does. In the Setup fields of Any and of
Question, the two keys still do nothing while you type: press EXE first.

| | |
|---|---|
| ![TOOLS while a coefficient is typed](../shots/casio/tools-typing.png) | ![SETTINGS while a list is typed](../shots/casio/settings-typing.png) |

## Question

Question lists the topics, then the types of exam question in the topic you choose. Each has a picture.

1. Open Question from HOME.
2. Choose a topic, then a type. UP and DOWN move in a list; PAGE UP and PAGE DOWN move three rows.
3. EXE, OK, RIGHT or NEXT TAB opens the type's Setup. BACK there returns to the types, and BACK again to the topics.
4. To search all of them at once, press ALPHA and type a word from the question, such as PULLEY.

| | |
|---|---|
| ![The topics](../shots/casio/question-list.png) | ![A search](../shots/casio/question-search.png) |

The Further Maths topics show when Further Maths is chosen in System > CG100+ > My Subjects. The exam board there decides
which types a topic has.

![The types of one topic](../shots/casio/question-new.png)

The search also finds apps, settings and commands, below the types. EXE on one opens it as HOME's search does, and BACK
then goes to HOME's search with your word still there.

## How it was tested

These tests ran in the PC simulator:

| test | what it checks | passed |
|---|---|---|
| `anytest.py` | answers against SymPy or bisection, every message and screen of Any | 84 of 84 |
| `v200kinbigtest.py` | random lines and prime factors against Python's own whole numbers and fractions | 7927 of 7927 |
| `ux8test.py` | TOOLS, SETTINGS and CATALOG while typing | 121 of 121 |
| `v1solve2test.py` | the types, their search, what it opens, and their answers | 92 of 92 |
| `v110maths1test.py` | AQA Paper 1 questions, typed key by key, with our menus | 118 of 118 |
| `v110auditmathstest.py` | small fixes across the maths apps | 61 of 61 |
| `v1solvetest.py` | the first types and their answers | 128 of 128 |
| `v110edexceltest.py` | 22 real Edexcel exam questions, typed key by key | all 22 agree with the mark schemes |

**None of this has run on a real calculator in this version.** How long a hard Any search takes there is not known.
