# Crazy Taxi decompilation (USA, build of 2001-04-08)

A byte-matching decompilation of **Crazy Taxi** for the PlayStation 2, in the USA version's build of 8 April 2001 (`SLUS_202.02`). Its executable still has the debug info, so types, names, source files and lines are the originals. It is C, and optimised.

**All 2,005 functions of the game's own code are written, and 1,998 of them compile to the original's bytes:** 643,432 of 647,640 bytes (99.35 %). The seven others stand in `notes/open/`, each with what still differs:

| Function | File | What differs |
|---|---|---|
| read_usbkeyboard | inp.c | the order of 6 of 34 instructions |
| Result_Passenger_Put | nd_result.c | 3 of 230 instructions |
| getNearCourseIndex | goi_packs.c | 8 of 215 |
| Sound_Execute | rin_SoundMan.c | 15 of 73 |
| parentMain | nd_people.c | three registers, in 16 of 180 |
| SplitConstruct, Rdr_SkinConstruct | rdr_shape.c, rdr_skin.c | nothing, but only in a form that nobody would have written |

NOTES.md says how the compiler was found, what the executable holds, which odd forms the source has and why, and what is known about the seven functions that are open.

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copy of the game. The texts and tables that stand in the code are here, because the source doesn't match without them. They belong to their owners.
This is an unofficial project, not connected with the game's developers or publishers.

## What counts

2,005 functions, 647,640 bytes, in 123 C files, and 12 files with only variables: all of the game's own code. GCC's library, newlib, Sony's and CRI's libraries and the programs of the vector units are left out (NOTES.md, "What the executable holds").

## Setup

1. Put the executable, `SLUS_202.02`, in `orig/` (8,816,844 bytes). SHA-1: `ba97de47c251c53c248ba571ba097769d9586a99`
2. Unpack these three compilers into folders of their names under one folder in WSL, and enter it as "compilers" in `config/toolchain.json`, or set `HH_COMPILERS` in both Windows and WSL:

   | File | SHA-1 |
   |---|---|
   | `ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111/cc1.exe`, SN's compiler | `401245d4d6e54dd8028ee7e799ca97e3d8de18a1` |
   | `ee-gcc2.9-991111/ee/bin/as`, Sony's assembler | `97bacf4d891313c7aa696215d1c3cab11ed74c78` |
   | `ee-gcc2.9-991111a/bin/ee-gcc`, Sony's, only as the preprocessor | `df20c0ccd691b54780edfd9c51c836d3b7deb0cc` |

   SN's program is a Windows one and runs through WSL as it is. The scripts are written for Windows; plain Linux isn't tested.
3. `python tools/extract.py`, then `python tools/build.py --types`: all 4,046 layout checks must pass.
4. Build the C tools with the host `gcc` in WSL: `wsl.exe -e make -C tools`. They go to `build/bin/`.
5. `python tools/compare.py` must say `1998 of 2005 functions match (643,432 of 647,640 bytes, 99.35%)` and end with exit code 0, and `wsl.exe -e build/bin/rules` must report 0 [match] findings.

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

## Working on a function

```
python tools/show.py Mem_Malloc                 # instructions with source lines, inlined functions, variables with registers
python tools/show.py light.c                    # a file's functions, in order
python tools/texts.py Mem_Log                   # the texts that a function, or a file, uses
python tools/compare.py --todo 20               # the smallest functions still to do
python tools/compare.py                         # the gate: build what changed and compare everything
python tools/records.py mem.c                   # variables and blocks in the debug info, ours against the original's (no file: all of src/)
python tools/inline_asm.py                      # the assembly of the headers against every place of the original
python tools/inlines.py                         # which inline function stands on which lines of a header
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/match Mem_Malloc                      # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match light.c                         # one line for each function in the file
build/bin/draft light.c                         # the variables at the top of a file, with their values
build/bin/near SetFadeColorBaseMulti            # near-twins in this game
build/bin/rules                                 # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- Below a MATCH, `structure:` means that the bytes are right but the records of the lines suggest another form of source. In optimised code many of these lines come from inlined functions and mean nothing.
- `CONSTANTS`, `ORDER`, `VALUE` and `DECLARE` lines are about the constants and variables of a file as a whole. They count.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`. `HH_JOBS` limits the parallel jobs.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares the same static variables. It must also pass the [match] rules (`rules`); until then it stands in `notes/open/`, not in `src/`.

## Compiler

| | |
|---|---|
| Compiler | SN Systems ProDG for PS2, `ee-gcc 2.9-991111b` (`cc1.exe`), C |
| Assembler | Sony's `as` of 2.9-ee-991111 |
| Preprocessor | Sony's `2.9-ee-991111a` |
| Flags | `-O2 -g -G8 -ffast-math -fno-common` for all files, assembler `-g -G8` |

## Layout

| Path | |
|---|---|
| `src/` | the decompiled C and the headers with inline functions, in the original's folders: `src/` is its `C:\dev\` |
| `include/types.h`, `functions.h`, `globals.h`, `colli_index.h` | generated from the debug info; don't edit |
| `include/library.h` | what the game uses of other people's libraries: functions, registers and values. Written by hand |
| `include/names.h` | names of ours for numbers that several files use |
| `config/functions.csv`, `files.csv`, `headers.csv`, `header_lines.csv`, `variables.csv`, `symbols.csv` | generated by `extract.py` |
| `config/inlines.csv` | which inline function stands on which lines of a header; `tools/inlines.py` checks it against the functions that match |
| `config/accepted.csv`, `proposed.csv` | places with odd forms: those that are accepted, function by function, and those that wait for a decision |
| `config/toolchain.json` | compiler, flags, the original's folders, the encoding |
| `docs/idioms.md` | which C gives which instructions. The first section is about this game |
| `notes/open/` | the best version of each function that isn't in `src/`, `NAME.c` |
| `NOTES.md` | what is known about the game and the compiler, and what is open |
| `AGENTS.md` | the source rules |

## Is the comparison to be trusted?

`tools/tests/pairtest.py` changes every address in the matching functions of the original, one at a time: of 30,719 changes it noticed all but 155. `build/bin/mutate` plants mistakes in our source: of 1,386 that compiled it noticed all but five, of which four give the same code and one is found by `compare.py`. NOTES.md, "Tests of the tools", has more.

The tools have tests of their own: `bash tools/selftest.sh FOLDER`, in WSL, where FOLDER is that of Hard Hitter Tennis's decompilation. They need that game's executable in its `orig/`, and its compiler, `ee-gcc2.96`, beside this game's.

## Credits

The tools come from the earlier projects of the same series, [Hard Hitter Tennis](https://github.com/lemiur/hard-hitter-tennis-decomp) first. The mathematics was found with the source of [XGIII](https://github.com/lemiur/xgiii-usa-decomp), and the names of the sound driver's commands with that of Alias.
