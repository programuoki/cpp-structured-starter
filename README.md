# Struktūrinis programavimas (C++)

Tavo kurso repozitorija. Visos užduotys aprašytos kurso svetainėje:
https://programuoki.lt/mokymasis/cpp-structured/pradzia

## Kaip pradėti

1. CLion pradžios lange: **Clone Repository** → šios repozitorijos adresas → **Clone**.
2. CMake profilis: **Debug (CLion, MinGW)**.
3. Pamokų programas rašai aplanke `practice/NN`, namų darbus – `hw/NN`.
   Sukūręs naują aplanką: **File → Reload CMake Project**.
4. Testai: viršuje pasirink **All CTest** ir ▶.
5. Kiekviena užduotis – vienas commit. Po push GitHub skiltyje **Actions**
   surenka kodą su AddressSanitizer ir paleidžia testus.

## Taškai ir CI

Po kiekvieno push **Actions** skiltyje atsidaryk paskutinį paleidimą. Jo
santraukoje (**Summary**) yra lentelė su kiekvieno namų darbo taškais:

```
HW 1 (Receipt): 10/10 ✓
HW 2 (Semester summary): 0/10 (not done yet)
```

Namų darbas gauna 10 taškų, kai praeina visi jo testai. **0 prie dar
nepadaryto namų darbo – normalu**: semestro pradžioje beveik visur bus 0, o
taškai atsiras, kai padarysi tą namų darbą. CI dėl nepadarytų namų darbų
neraudonuoja; raudonas kryželis reiškia, kad kodas nesikompiliuoja (arba,
žymės paleidime, kad to namų darbo testai praeina ne visi).

## Namų darbų atidavimas

Šią repozitoriją susikuri iš kurso šablono (**Use this template** →
**Private**) ir prijungi puslapyje https://programuoki.lt/handin/cpp-structured.
Namų darbą atiduodi git žyme, kai praeina visi jo testai:

```
git tag hw01
git push origin hw01
```

CI žymės paleidimas žalias tik tada, kai praeina visi to namų darbo testai;
rezultatą mato dėstytojas. Pataisei? `git tag -f hw01`, tada
`git push -f origin hw01`. Aplankų `.github/`, `cmake/`, `tests/` ir
`hw/NN/tests/` nekeisk: dėstytojas mato, jei jie pakeisti.

Kodėl testas nepavyko, rašo žingsnis **Tests**. GitHub renka su naujesniu
GCC nei CLion, todėl gali parodyti įspėjimų, kurių CLion nerodė – ir juos
reikia ištaisyti.

## Kas kur

| Kelias | Kas tai |
|---|---|
| `CMakeLists.txt` | kurso surinkimas: C++20 ir griežtos vėliavėlės (keisti nereikia) |
| `CMakePresets.json` | profiliai Debug, Release ir CI (Linux, ASan + UBSan) |
| `include/input.h`, `src/input.cpp` | saugus įvedimas: `read_int`, `read_double`, `read_line` |
| `practice/` | pamokų programos |
| `hw/NN/` | namų darbai su testais (`hw/NN/tests/`) |
| `test/N/` | kontrolinių pasiruošimo užduotys su testais (taškų neskaičiuoja) |
| `tests/` | `input.h` testai |
| `cmake/` | testų pagalbinės funkcijos |
| `.github/workflows/ci.yml` | testai ir taškai po kiekvieno push |
| `.clang-format` | kodo stilius: CLion **Code → Reformat Code** (Ctrl+Alt+L) |
| `.gdbinit` | Neprivaloma: CLion derintuvas mašininį kodą rodys Intel sintakse, kaip kurso Assembly langas. GDB šį failą skaito tik tada, kai `%USERPROFILE%\.gdbinit` yra eilutė `add-auto-load-safe-path /`. Be jo: **Debug** lango kortelėje **GDB** įvesk `set disassembly-flavor intel` (5 tema) |

---

# Structured Programming (C++)

Your course repository. All tasks are described on the course site:
https://programuoki.lt/mokymasis/cpp-structured/pradzia

## Getting started

1. On CLion's welcome screen: **Clone Repository** → this repository's address → **Clone**.
2. CMake profile: **Debug (CLion, MinGW)**.
3. Lesson programs go in `practice/NN`, homework in `hw/NN`.
   After creating a new folder: **File → Reload CMake Project**.
4. Tests: pick **All CTest** at the top and click ▶.
5. Every task is one commit. After a push, GitHub's **Actions** tab builds the
   code with AddressSanitizer and runs the tests.

## Points and CI

After every push, open the latest run in the **Actions** tab. Its
**Summary** has a table with the points for each homework:

```
HW 1 (Receipt): 10/10 ✓
HW 2 (Semester summary): 0/10 (not done yet)
```

A homework gets 10 points when all its tests pass. **0 for homework you
haven't done yet is normal**: at the start of the semester almost every row
shows 0, and the points appear once you do that homework. Unfinished
homework doesn't turn CI red; a red cross means the code doesn't compile
(or, in a tag's run, that not all of that homework's tests pass).

## Handing in homework

Create this repository from the course template (**Use this template** →
**Private**) and connect it on https://programuoki.lt/handin/cpp-structured.
Hand in a homework with a git tag once all of its tests pass:

```
git tag hw01
git push origin hw01
```

The tag's CI run is green only when all of that homework's tests pass; your
teacher sees the result. Changed something? `git tag -f hw01`, then
`git push -f origin hw01`. Don't change `.github/`, `cmake/`, `tests/` or
`hw/NN/tests/`: your teacher sees it when they are changed.

Why a test failed is in the **Tests** step. GitHub builds with a newer GCC
than CLion's, so it may show warnings CLion didn't – fix those too.

## What is where

| Path | What it is |
|---|---|
| `CMakeLists.txt` | the course build: C++20 and strict flags (no need to change it) |
| `CMakePresets.json` | Debug, Release and CI profiles (Linux, ASan + UBSan) |
| `include/input.h`, `src/input.cpp` | safe input: `read_int`, `read_double`, `read_line` |
| `practice/` | lesson programs |
| `hw/NN/` | homework with tests (`hw/NN/tests/`) |
| `test/N/` | practice-test tasks with tests (no points) |
| `tests/` | tests of `input.h` |
| `cmake/` | test helpers |
| `.github/workflows/ci.yml` | tests and points after every push |
| `.clang-format` | code style: CLion **Code → Reformat Code** (Ctrl+Alt+L) |
| `.gdbinit` | Optional: CLion's debugger shows machine code in Intel syntax, as the course's Assembly view does. GDB reads this file only when `%USERPROFILE%\.gdbinit` has the line `add-auto-load-safe-path /`. Without it: type `set disassembly-flavor intel` in the Debug window's **GDB** tab (topic 5) |
