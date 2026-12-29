# What is known about this game

What is said here is about the USA version's build of 2001-04-08, `SLUS_202.02`, and the linker's map that belongs to it.

## State

**2,000 of 2,005 functions match** (644,780 of 647,640 bytes, 99.56 %) and have no [match] finding (2026-12-27). The other five are written, too: `notes/open/` has the best version of each, and what was tried.

| open function | file | differs in | what |
|---|---|---|---|
| read_usbkeyboard | inp.c | 6 of 34 instructions | their order |
| Result_Passenger_Put | nd_result.c | 3 of 230 | an address that is loaded once more |
| getNearCourseIndex | goi_packs.c | 8 of 215 | a copy more of a table's address at the end of a loop, and what it moves |
| Sound_Execute | rin_SoundMan.c | 15 of 73 | two addresses that are loaded too early |
| SplitConstruct | rdr_shape.c | 0 of 163, in a natural form 61 | a jump into a loop that never repeats, which nobody would have written |

Two were open for long and were solved in [the version that was sold](https://github.com/lemiur/crazy-taxi-usa-retail-decomp), where they have the same code:

- **parentMain** (nd_people.c): `int m_bit = 0;`. Nothing reads this value, but the compiler uses the zero for the test in front of the first loop, and so three other registers find their places (`Uint32 manage_bitno = 0;` would do the same; that variable gets its zero further down, so `m_bit` is the likelier one). And `bw_dis` is the distance behind the taxi, 1200, not the result of nlLength: the records have it in $f0, where that number is loaded.
- **Rdr_SkinConstruct** (rdr_skin.c): a pointer of the right type to the entry, `pTriList = (sRdrVUSkinTriList *) pWithinUpk;`, instead of a cast at each place. The compiler then loads `count` twice, as the original does.

- `python tools/compare.py`, `build/bin/rules` and `python tools/build.py --types` (4,046 of 4,046 layout checks) end with exit code 0.

## What the executable holds

The debug info (`.mdebug`) has source files, lines, functions, types, parameters, locals with their registers, and variables. **The game's own code** is what was compiled in `C:\dev\ct\game\main`: 135 C files, 123 of them with functions, 2,005 functions and 647,640 bytes. `ct` is Crazy Taxi; `common` is what the studio shared between its games.

| folder | files | functions | bytes | |
|---|---|---|---|---|
| `ct/game/logic/src` | 79 | 1,266 | 471,208 | the game: the arcade version's source, with files added for the consoles (`nd_`, `ps2_`) |
| `ct/game/main/src` | 1 | 28 | 8,476 | the start and the timers |
| `ct/game/naomi/src` | 6 | 229 | 30,028 | the library of the arcade board (Naomi), made anew on top of the renderer |
| `ct/game/shinobi/src` | 3 | 74 | 5,904 | the same for the board's system library |
| `common/game/rdr/src` | 12 | 139 | 61,732 | the renderer |
| `common/game/anim/src` | 1 | 10 | 20,300 | animation |
| `common/game/maths/src` | 3 | 36 | 12,976 | maths |
| `common/game/ps2memcard/src` | 2 | 40 | 7,396 | memory card |
| `common/game/res/src` | 1 | 25 | 4,648 | files of the game |
| `common/game/FM/src` | 1 | 28 | 4,568 | files |
| `common/game/sound/src` | 5 | 41 | 4,008 | sound |
| `common/game/Mpeg/src` | 2 | 26 | 3,840 | films |
| `common/game/crunch/src` | 1 | 10 | 3,716 | unpacking |
| `common/game/inp/src` | 1 | 11 | 3,300 | controllers |
| `common/game/mem/src` | 1 | 14 | 2,564 | memory |
| `common/game/Stream/src` | 1 | 17 | 1,832 | streams from the disc |
| `common/game/disc/src` | 1 | 8 | 872 | reading from the disc |
| `common/game/gfx/src` | 1 | 1 | 164 | textures |
| `common/game/timer/src` | 1 | 2 | 108 | the clock |

**Not the game's own, and left out:** the start-up code, newlib (145 functions) and GCC's library (41), whose records have other folders; and Sony's and CRI's libraries, which have no records. The programs of the vector units (seven objects of `common/game/rdr`, 96 KB) are no C and are in `vu/`.

- **Names of the files.** The records name a temporary file as the source of each unit. The real name stands in the first record of a line. Twelve units have no functions and so no line; the map has the objects in the same order as the records, and names them: nd_sprite_data.c, colli_data.c, nd_carsel_datac.c, nd_course_data.c, motion_tbl.c, resident_tbl.c, global.c, polydata.c, ps2_rin_motion.c, ps2_stream.c, polygon.c and qtn.c.
- **What else the map adds:** the order of the objects, the libraries, and the labels of the vector programs. It has no static names; the records do.
- Eight names are given twice, to static functions of two files each: GetAddr, addrGeton, addrGetoff, actGeton, actGetoff, ExchangeParts, BitCount, DrawBox.

## The compiler

**SN Systems' `ee-gcc 2.9-991111b` with Sony's assembler of 2.9-991111, `-O2 -g -G8 -ffast-math -fno-common`, one setting for all files.**

Tried with machine drafts that nobody had touched, 708 functions of 17 folders. A function counts when all its instructions and addresses are the original's.

| compiler | assembler | options | functions that match |
|---|---|---|---|
| **SN's 2.9-991111b** | **Sony's 2.9-991111** | **-O2 -G8 -ffast-math -fno-common** | **534** |
| Sony's 2.9-991111 and 2.9-991111a | the same | the same | 534 each, the same functions |
| Sony's 2.9-991111-01 | the same | the same | 524 |
| Sony's 2.9-990721 | the same | the same | 502 |
| SN's 2.95.3-136 | the same | the same | 434 |
| 2.95.2-273a, 2.95.3-114 | the same | the same | 353 each |
| 2.96 | the same | the same | 318 |
| SN's 2.9-991111b | Sony's 2.9-990721 | the same | 528 |
| | SN's own; Sony's 2.9-991111-01; SN's of 2.95.3-114 | the same | 515 each |
| | Sony's 2.9-991111 | without -ffast-math | 533 |
| | | without -fno-common | 534 |
| | | -G0 | 351 |
| | | -O3 | 473 |
| | | -O1 | 276 |

- **SN's or Sony's:** the instructions don't tell them apart. The records do: the limits of `int` are written with 44 octal digits and each unit names a temporary `.i` file, both signs of SN's compiler, and the map names the library folder of SN's package, `2.9-ee-991111`.
- **-ffast-math:** the one function of the test that needs it is nlSqrt.
- **-fno-common:** the map lists no variable of the game as a common one, and all 1,268 stand among their file's others. It changes no instruction.
- Not tested: options such as `-fno-gcse` and `-fno-strict-aliasing`, and options of single files. Nothing points to them.

## Relatives

Later games of the same studio, Acclaim's in Cheltenham, share code with this one: Alias (220 functions have the same names), [XGIII](https://github.com/lemiur/xgiii-usa-decomp) (50), [XGRA](https://github.com/lemiur/xgra-usa-decomp) and Dakar 2 (6 each). All functions of `vecmat.c` are the same source as in XGIII, and the sound's streams the same as in Alias but for one number. What was taken over was compared with this game's own instructions, lines and types.
From `polar_decomp` to `invert_affine`, `vecmat.c` is Ken Shoemake's "Polar Matrix Decomposition" from the book Graphics Gems IV.

## The other builds

Compared with all addresses left out; the numbers are functions that are the same as here, of 2,005. None of them is decompiled.

| build | the same | debug info |
|---|---|---|
| USA, 2001-02-06 | 1,369 | none, but symbols |
| USA, 2001-04-03 | 1,890 | complete, 2,000 functions |
| USA, 2001-04-20 | 1,833 | none, but symbols |
| USA, 2001-04-27 | 1,800 | of 100 functions |
| Europe, 2001-04-26 | 1,793 | of 100 functions |
| Europe, 2001-05-10 | 1,795 | none, but symbols |
| Japan, 2001-08-14 | 1,784 | none, but symbols |

The build of February has `nlLength` as a function of its own in nlvect.c. Here it is an inline function of nlvect.h, and that is where its name comes from.

## Types

`include/types.h` has 1,231 types from the records, `include/globals.h` the variables that several files use. Every size and offset that the records have is checked by the compiler (`tools/build.py --types`).

- **Tables of more than 8 bytes are declared without their length,** `extern int x[];`, which stands in the comment beside it. The original's headers had it that way, or had no declaration: with the length the compiler works out the address of an element in another way in the file that defines the table. In car.c and colli_obj.c seven functions differ then, CO_Box2Box in 331 of 437 instructions; without it all seven match, and no other function changes. Smaller tables have their length where they lie in the small data: other files reach them from $gp, for which the compiler has to know the size. Those in `.data` and `.rodata` haven't: the original loads their address in two halves. With the length of LRHND_PA 226 of 914 instructions differ in addrSit and 34 of 1,073 in addrGetoff. `tools/compare.py` checks the length of each table against the original.

- `ColliIndex` is a type in collision.c and ps2_collision.c and a variable in colli_wall.c, so it has a header of its own, `include/colli_index.h`.
- `struct _stringname` is one thing in menu.c and another in goi_packs.c. Each file defines its own.
- The three layers have names of their own for the same types: `Float` and `Sint32` in the game, `NLfloat` and `NLint` in the Naomi library, `float` and `s32` in the shared code.

## Where variables stand

The records list a file's variables, for the most part where they stood between the functions. Where they don't, texts and tables show it, because the compiler writes them down in the source's order. gPs2_Obj, the table of all objects, comes first in the records, but it was the last thing in ps2_objmgr.c: its names lie behind the texts of all functions there (from 0x458BE0 on; those of the functions begin at 0x458B18), and the table itself behind gDontShadow.

## Functions without a prototype

The original calls thirty-four functions in at least one file that hadn't seen their prototype. A float is then passed as a double in an ordinary register, and the function reads another one.

| called | by | seen in |
|---|---|---|
| Ps2_SetObjDefaultAlpha | LightEffect | `ori a0,0xffc0; dsll32 a0,a0,14` (1.0) at 132640 |
| SetScreenRatio | ExecRenderTexture1st | the call at 1198CC |
| SetMotionBlurStrength, SetMotionBlurColor | init_Ending | the calls at 150634 and 15064C |
| PutGridPoly | PutCollisionObj | `fptodp` in front of the call at 11E194 |
| PTime_Pos_Set, PTime_Scale_Set | StartIraTimer; MoveIraTimer, further down in the file, has the prototypes | 162BF4, 162C04 |
| PTime_Color_Set | StartIraTimer, MoveIraTimer | 162C2C, 16304C |
| gdc_CoursePointLoadReq | replayChangeControl | doubles in $a1 at 179898, 1798E0, 1798F8 |
| gdc_CourseReq | gdc_CourseAdvLoadSub | 0 in $a2 at 178DEC, where a float is expected |
| SetSpark | PutCollisionEffect | the call at 122AC8, and the registers around it |
| Rdr_PrimLine | nlMultiLineTrnsl, nlMultiLineUseViewMatrixTrnsl | the calls at 197620, 197668 and 197AB0, and the registers around them |
| Rdr_AlphaAllItems | Rdr_EndFrame | the register behind the call, $v1 at 181A8C |
| Init_Fog, InitKyakuStopArea | Initialize | the registers behind the calls at 14F9F0 and 14F94C |
| Exec_Fog | exec_loop_Replay | the register behind the call, $v1 at 150324 |
| Exec_SeaFog, IsSeaFog | exec_loop | only an empty block in the records |
| Rdr_AANoClearEnable | init_Result (cgame.c), init_Title, init_Title2 (adv.c) | the registers behind the calls |
| callLoadData | exec_Sega | the registers behind the call |
| nd_Init_Puru2 | InitSys | the register behind the first call, 2 of 285 instructions |
| LoadBigOne | CT_MainInit | the registers behind the call, 44 of 249 instructions |
| EndPsg_ClearIpBuff | replayChangeControl | the register behind the call, $v1 at 179BB4 |
| Voice_Clear | GameLoadAll | the register behind the call, 2 of 179 instructions |
| Res_PureLoad | GameLoadAll | four values are passed, and the function takes three (119C0C, 119C3C, 119C78, 119CA8) |
| FMCloseAll | FM_Term, which stands in front of it in the same file | the register behind the call, 4 of 13 instructions |
| SetVRMode | replayChangeControl | only empty blocks in the records |
| Rdr_GifUploadTex | Rdr_TexUploadPath2 and four others in rdr_texman.c | only an empty block in the records |
| Res_Load | Rdr_TexInitClutSwap | only an empty block in the records |
| Start_Proposal, Start_Party_Remain_Voice, Start_Pass_Judgement, Start_Pass_Default_Sprite, Start_PoleMarriageKiss | Psg_Execute, actSit, actIraJump, MoveIraTimer, actGetoff | only an empty block in the records |

`include/functions.h` doesn't declare them. A call without a prototype is C of its time and needs no macro. With a prototype, 4 of 41 instructions differ in LightEffect and 23 of 49 in init_Ending.
SetSpark and Rdr_PrimLine take no float, so nothing goes wrong. But the compiler takes a function that it doesn't know for one that returns an int, and that changes the next register: with a prototype, or with `void F();`, 2 of 21 instructions differ in PutCollisionEffect, 2 of 436 in nlMultiLineTrnsl and 2 of 273 in nlMultiLineUseViewMatrixTrnsl. main.c is the other way round: DrawBox matches with a prototype of Rdr_PrimLine, and 2 of 98 differ without. So main.c declares it. In menu.c Pause_ExecRenderTexture1st has a declaration of SetMotionBlurColor of its own: the records show a block without a variable at its top. colli_obj.c had SetSpark's prototype: CO_Box2Box matches with and without it, but without it our records have an empty block that the original's haven't.
Rdr_AlphaAllItems takes nothing, so nothing goes wrong there either; with a prototype 2 of 69 instructions differ in Rdr_EndFrame. It is the same with the next seven: with a prototype of Init_Fog 3 of 174 instructions differ in Initialize, of InitKyakuStopArea 2, of Exec_Fog 2 of 177 in exec_loop_Replay, of Rdr_AANoClearEnable 3 of 20 in init_Result, 5 of 52 in init_Title and 5 of 35 in init_Title2, of callLoadData 2 of 101 in exec_Sega. The four of nd_DCfog.c stand in one header, so all of them are left out. menu.c had a prototype of Rdr_AANoClearEnable, as its records show, and declares it; for main.c, sg_bup.c and gd_pack.c nothing shows it. Rdr_GifUploadTex is called in rdr_texman.c alone. rdr_shape.c, rdr_volshadow.c and nlsprite.c had a prototype of Res_Load and declare it themselves: without it our records have a block that the original's haven't. In ps2_objmgr.c either Res_Load or Rdr_ShapeConstruct had none: the records agree with each of the two. For main.c, ps2_gamemem.c and Snd_EE_main.c nothing shows it.
No instruction depends on the last seven of the table, but with a prototype our records lack a block. In MoveIraTimer and actGetoff ours have the block one level further in: the original's `if` around the call had no braces. Other calls show the same trace, and `functions.h` declares the functions all the same: ResetFadeColor in PutDollarMarker, because PutFlame, Put_Pass_Judgement and Put_Remain_Time_Mini need its prototype, and, not tried, Ps2mc_CardSetOps in buSaveFile, Rdr_SetupCameraAngle in nlPerspective.
gd_pack.c had the prototypes of Res_PureLoad and Rdr_AANoClearEnable, and adv_camera.c, gsystem.c and rin_KyaCamera.c that of SetVRMode: without them our records have blocks that the original's haven't, and in adv_camera.c instructions differ as well. They declare them.
Two are declared with empty brackets where they are called, `int gdc_CoursePointLoadReq();` in goi_packs.c and `void SetScreenRatio();` inside ExecRenderTexture1st: a double is passed, but the records have no block for the call. In GameLoadAll Mem_Malloc has the trace of a missing prototype, too (119BD4); `functions.h` declares it all the same.

## Functions called without their argument

Between the call before and this one no instruction sets the register of the argument. `include/functions.h` declares these four with empty brackets, which is no prototype. It is the same with Start_GetPassenger, the other way round: GS_GameMain (150C54) passes it a 0, and it takes nothing.

| called | by |
|---|---|
| Initialize_Replay | init_Adv (130FA8), init_Adv2 (131148), init_Ending (150604) |
| Initialize_Replay_Part | replayChangeControl (1799C8, 17A160) |
| exec_loop_Replay | exec_Adv (131050), exec_Adv2 (1311B4), exec_Ending (1506A8) |
| Inp_FrameUpdate | main (19D368), Err_message (19DEB0), Err_AssertFail (19DF78), GetMusicSoundState (19E0D8) |

Tested: init_Adv, init_Adv2, init_Ending, exec_Ending and the four callers of Inp_FrameUpdate match without the argument. With their own parameter init_Adv has 9 of 36 other instructions, init_Adv2 9 of 25, init_Ending 13 of 52 and exec_Ending 9 of 20; with NULL the first three have 2 each; with 0 Err_AssertFail has 2 of 84, Err_message 2 of 44, GetMusicSoundState 2 of 160 and main 15 of 370. Without any declaration init_Adv has 2 of 33.
The definitions of Initialize_Replay and exec_loop_Replay stand in cgame.c in front of init_Ending and exec_Ending. With a prototype in the definition those calls don't compile, so the original's were in the old style.

## Accepted forms

`config/accepted.csv` has them function by function, with addresses. The numbers are the ones in front of its evidence.

1. **`nlLength`** (nlvect.h): assembly for vector unit 0, 88 places in 49 functions, all with the same instructions (`tools/inline_asm.py`). C can't give them. It needs `volatile` and a result in a float register: BreakBeachFlag, OnCamInit, Run_Proposal and Put_Fountain match with both, none without `volatile`, three of four with the result in an ordinary register.
2. **Assembly of a function's own** for vector unit 0, only for the instructions of one line each: nlRotateXSC, nlRotateYSC, nlRotateZSC, MatrixMultiply and PointMatrixMultiply in nlxmtr.c, and line 874 in execCamera.
3. **`BREAKPOINT()`**, a macro of ours for `break 1`, which stops the program for the debugger: Strm_OpenFromBank (102AFC), Err_AssertFail (19E00C, 19E050).
4. **The hardware's registers** as `volatile` addresses with Sony's names (`include/library.h`): 18 functions. AICA_MASTER, a register of the arcade board that aica_mono and aica_stereo (packm.c) still write to, is the same: without `volatile` 3 of their 8 and 7 instructions differ.
5. **`ExitHandler()`**, Sony's macro for `sync.l; ei` at the end of an interrupt handler: Mpeg_Handler and SysTimerHandler.
6. **Calls without a prototype or without an argument,** as in the two tables above, each with a `// BUG:` comment, and the old-style definitions of Initialize_Replay and exec_loop_Replay. With their own parameter exec_Adv has 20 other instructions of 70 and exec_Adv2 15 of 61, with NULL both have 2. The calls in replayChangeControl aren't tested yet.
7. **`MIN`, `MAX`, `ABS`, `PI` and `DEG2RAD`** (`include/library.h`): macros of ours, for expressions that repeat a value. The compiler makes `min.s` and `max.s` of the plain comparison.
8. **A `goto` out of a loop** in Mem_Malloc: the code for a block that was found stands behind the `return` for none. With `break` and a second test 39 of 78 instructions differ.
9. **A `goto` back to the same block** in Mem_DefragHeap, which has joined with the one behind it and may join with the next, too. As a `do { } while` 4 of 72 instructions differ at best. Of 40 pairs of plainer expressions for the size that is moved none matches; the nearest differ in 2.
10. **A call behind the `return`** in Strm_GetSize, which is never reached: the function's frame has room for a call with nine arguments. Without it 2 of 5 instructions differ. Which call it was is a guess, and the number of its command, too.
11. **A pointer that moves on once more at the end** of SetLoadImageTagsGeneral, as behind each other tag, though nothing follows. Without it 109 of 173 instructions differ, in their registers.
12. **`&pos` for `pos`** in DrawBox: the instructions add to the address of the parameter. See the mistakes below.
13. **Four empty cases** in nlsndIcsControl. The original compares with 0x10A7 first, has four smaller cases below that, and everything larger goes straight to the end: four or five single commands stood there and did nothing. Without them 11 of 157 instructions differ, with two or three 16. Their numbers are made up.
14. **`MAT33_FLIP_Z`, `MAT33_FROM_NL` and `MAT33_FROM_NL_FLIP_Z`** (vecmat.h): macros of ours for the nine numbers of a matrix, in 13 functions. With them the instructions and the blocks of the records agree. MAT33_FLIP_Z needs a pointer: with the matrix itself 87 of 177 instructions differ in Ps2_ObjPutClutUseViewMatrix. The other two need the matrix: with a pointer 54 of 170 differ in nlObjPutUseViewMatrix.
15. **`goto` in selectMode and selectMode_miniG** (menu.c), for a line of the menu that is passed over. In selectMode 10E558 jumps back to the test of up and down, and 10E560 into the arm for down. With loops at least 48 of 117 instructions differ, with a loop and one `goto` at least 13. selectMode_miniG needs one `goto`; with loops at least 140 instructions differ.
16. **`MENU_BUTTONS`** (menu.c), a macro of ours for the same twelve tests on two members of TaxiSW: all instructions of a use have one source line.
17. **`*(BUS_TIME *) &rtc`** in BupSave and SaveBackupData (backup.c): the date goes over into another structure of the same form. The copy is one of a structure (`ldl`/`ldr`); memcpy gives `ld`.
18. **Two equal arms** in CheckSetDrive (menu.c). The comparison of `op` with 2 is there (116750), and nothing depends on it. That both arms were the same is a guess.
19. **`return;` without a value** in CheckSoftReset (menu.c), which returns a Bool. With 0, 1 or -1, 3 instructions differ. With the result of buStat in a local all match, but the records have no such local.
20. **Texts with a `\0` of their own** in BupGetErrorString and BupGetOperationString (backup.c), as in `"NO DISK\0"`. Five of them are proven, those with 7 or 15 letters: they take 8 bytes more than they would. For the others it is a conclusion, because their length doesn't show it.
21. **A pointer that nothing reads** in pfPutc (pfont.c). The upper half of polygon_point's address is loaded in front of the function's first test (131B70), long before the first use. Without the pointer 16 of 145 instructions differ. The same with the pointer to the car in The_Rule_of_BEACHFLAG (nd_DCmini.c): the car's address is put together in full for a single store (13F1EC, 13F1F4), and the records have a block for the function. Without it 6 of 77 instructions differ, and wherever it is used 21 or more.
22. **A declaration of `ad` of its own** in nd_pack.c, as a table of pointers. mloop.c defines it as numbers of 16 bits. Set_AD loads a word from it and then a byte from there, eight times (1448C4 to 144920). `include/globals.h` leaves `ad` out.
23. **An empty loop** in Init_Result_Value (nd_result.c): 13AEE8 to 13AF0C count six times on line 427. Without it 16 of 71 instructions differ. What stood in it is gone.
24. **Two values that nothing reads** in Put_Pass_Ranking (nd_sprite.c), something divided by 10 twice (lines 3104 and 3105): only the tests of the divisor are left. Without them 4 of 74 instructions differ. That the number is NowRank is a guess.
25. **A `goto` into another arm** in CheckPoleLine (colli_wall.c). `b 0x11F440` stands alone on line 585, behind the two assignments of its arm, and leads into the arm of `else if (t >= length)`. With nested `if`s 11 of 126 instructions differ, with a chain of `else if` 55, with a `goto` out of the last arm 4.
26. **A block of its own** in Car_FallReset (car_main.c), inside the arm of an `if`. The records have two lines at the arm's end, 2094 and 2095, at one instruction (1731D0). Without the block 71 of 430 instructions differ, because a local gets another place on the stack.
27. **`WALL_HAS_NO_BACK` and `WALL_IS_WOOD`** (colli_wall.c), macros of ours for the lowest bit of a wall's `top` and of its `bottom`, which are floats in the records. The code loads the word and takes its lowest bit (11EB0C: `lw`, `andi 1`). The first makes a wall stop only what comes from the front; the second goes to PutCollisionEffect, which makes another noise then, and no sparks.
28. **`((int *) COLLI_GlidIndexTbl)[i]`** (collision.c, ps2_collision.c), and the same with COLLI_GlidIndexIKENAITbl (colli_wall.c): the tables are declared as pointers and hold numbers. In InitCollision the type of the load decides the order of two instructions: with `(int) COLLI_GlidIndexTbl[i]` 2 of 113 differ. The other places match with both.
29. **A header included inside a block:** `nd_DCperi.h` in technicalCheck (popular_car.c), in front of the call of ndPuru2Start. The records begin the block with a line of the header, 49 (1289CC), and go on with line 795. With the include our records are the same; without it the block is missing. No instruction depends on it. The same line stands in actGeton (15F27C). The header's name, folder and line are recorded. That its last declaration, on line 49, is ndPuru2Start's prototype is a conclusion.
30. **A value that nothing reads** in Chat_Choin (rin_chat.c), the remainder of a second division: only the test of its divisor is left (16A0B0 and 16A0B4, line 1221). Without it 36 of 119 instructions differ. What was divided, and that a table was read with it, is a guess. The same in nd_Exec_Puru2 and ndPuru2Stop (nd_DCperi.c): a division by 6, the number of places that each controller has among the ports (14253C to 142548, line 266, and 14298C to 142994, line 521). Without it 5 of 315 and 5 of 25 instructions differ. That it is of the port is a guess, and so is that it was the remainder.
31. **Two tables with one element each** in addrSit (rin_Passenger.c), read with `extRand() % (sizeof(x) / sizeof(x[0]))`. The original draws the random number and drops it (15BCFC, 15BD3C), and has the two addresses in registers that no record names. With the addresses written there 198 of 914 instructions differ; as plain locals our records have two entries more. The tables' names are ours.
32. **`(u64) (u32) vifSize`** in Rdr_ShadowCamInVol (rdr_volshadow.c), in two comparisons of a place with the size of the data (lines 721 and 732). Without the casts 34 of 90 instructions differ, and none of about 115 other forms matches: other signs, orders and types of the locals.
33. **`CLIP_CODE`** (rdr_prim.c), a macro of ours for what Rdr_PrimLine does four times: at which edges a point lies outside. All instructions of each use have one source line (213, 214, 246, 249).

34. **A test that is certain** in exec_loop (cgame.c): `CourseMode != COURSE_ID_DCM || (CourseMode == COURSE_ID_DCM && MiniGame_No != ...)`. It keeps the four comparisons with MiniGame_No apart. Without it the compiler makes a range of them, and 13 of 151 instructions differ.
35. **`corner_size`** in Put_Window_SpriteXandY and Put_Window_SpriteXtoY (nd_DCmini.c), a local of ours for the 8 that each of them uses many times. With the number itself 57 of 279 and 51 of 342 instructions differ.
36. **Code behind a `return`** in PAL_SettingLoop (packm.c), of which the original has only the texts: the names of five files stand in .rodata between two tables of packm.c, and nothing uses them. The function has two empty blocks, and its lines go from 96 to 370, but all it does is return. PAL_FreeTexture has the same five sets of pictures in the same order. Which functions loaded them, and the `switch`, is a guess. Without the code 176 bytes of the file's constants are missing.

No place waits for a decision: `config/proposed.csv` is empty.

## Mistakes of the original

- **LightEffect** (light.c) passes a double to Ps2_SetObjDefaultAlpha, which takes a float: the alpha of the objects becomes what happened to be in the register. The others in the table of functions without a prototype are of the same kind.
- **Twelve calls leave out an argument** ("Functions called without their argument"). Inp_FrameUpdate, which reads it, then works with what is in the register.
- **aica_mono and aica_stereo** (packm.c) still write to the address of the arcade board's sound processor, 0x702800, where this console has ordinary memory.
- **Mem_NewHeap** (mem.c) takes all the memory behind the program, whatever size it was asked for, so that a second heap would lie on the first.
- **DrawBox** (main.c) adds the corners to the address of its parameter `pos`, not to the place that it points to, so that the box is drawn from what lies on the stack.
- **SysTimerRemove** (main.c) looks for the timer the wrong way round and stops at the first of the list. If it isn't the one that goes, those in front of it go, too.
- **FM_Prepare** (FM.c) rounds a size that isn't a multiple of 2,048 down instead of up: the buffer is one or two sectors too small. **FM_Read** forgets the offset in the first sector, so that the end of what it copies can come from a sector that wasn't read. **FM_ReadDirectConcurrent** keeps its callback when the drive refuses, and no other read can begin.
- **Disc_FileReadPartBackground** (disc.c) tells the driver the file's name, but not where to read it to, nor how much of it.
- **Mpeg_AddMovie** (mpeg.c) takes a ninth film, and writes behind the table.
- **Res_LoadAllNonBlocking** (res.c) returns a pointer without a value for a packed file. **Res_AddRefToEmpty** writes through NULL when all entries were in use.
- **ps2memcard.c** chooses card 1 when only card 2 is there, at one of the places where it chooses. The folder's name that it puts together for the deletion isn't used.
- **dbg_msg** (maths.c) takes the other arguments from behind the first one in memory. This processor gets them in registers, so it prints wrong numbers.
- **nlCalcPoints and nlCalcVectors** (nlxmtr.c) work out the place behind the last, n times, instead of each once.
- **nlUnitNormalVectorCW and nlUnitNormalVectorCCW** (nlvect.c) give up when the sum of the normal's three numbers is 0, which happens for some directions of a good triangle, too.
- **nlArcCosec** (nlmath.c) multiplies radians by 65536 instead of 65536 / 2 pi.
- **nlSpriteFreeTexture** (nlsprite.c) leaves out the first picture and clears the one behind the last.
- **nlPrintf** (naomi_stub.c) doesn't pass on the values that belong into the text.
- **pdGetPeripheral** (shinobi_stub.c) limits a stick at -128 and undoes it in the next statement.
- **GS_GameMain** (gsystem.c) passes Start_GetPassenger an argument that it doesn't take.
- **CheckSoftReset** (menu.c) returns without a value while the memory card is at work, so its caller would get what buStat has returned.
- **PutVM_Message** (menu.c) brings its pictures to the front and puts that back only if there is a picture. One message has none in Spanish.
- **SelectMiniGameFunc** (menu.c) looks for the drivers' values at `lang * 4`, and for the headings at `lang * 5`. Only the first language is ever used.
- **lcdResetData** (lcdlib.c) gives lcdFillData the number of the port divided by 6, and lcdFillData divides once more.
- **Set_AD** (nd_pack.c) takes numbers for addresses and would read from anywhere. Nothing calls it.
- **Init_Ranking** (nd_sprite_adv.c) sets nine columns of Rank_Money to 0, which has eight.
- **Check2DArea** (collision.c) sets the number of corners that it was given to 4.
- **CO_Box2Sphere** (colli_obj.c) compares the front with the wrong distance, so that the front wins although a side is nearer.
- **CleanColliObj** (colli_obj.c) gives links back with nlFree that nlMalloc never gave out.
- **InitColliWall** (colli_wall.c) takes entry 28 of a table with 4 for the course -1.
- **carResistance** (car.c): a misplaced parenthesis gives nlAbs the result of a comparison instead of momentRz.
- **Chat_Choin** (rin_chat.c) looks up another recording when the same one would come again, and plays the same one all the same. **Chat_DamnIt** chooses, every second time, the entry that only ends a list, so that nobody swears.
- **LoadTextureGroup** (objtbl.c) goes through ten groups for the number 10, but both of its tables have eight.
- **ndPuru2Reset** (nd_DCperi.c) repeats ndPuru2Stop as long as it returns 0, which it does when it has worked.
- **HomingDensity** (nd_DCfog.c) makes the fog thinner by what nlLdexpf returns. That function is empty on this console and returns 0, so the density stays.
- **Start_LoadSave** (nd_DClcd.c) returns no value when it has worked.
- **addrSit** (rin_Passenger.c) takes the left hand's table for the right hand, too. **GetDangerLength** turns the taxi's diagonals and then takes the ones that aren't turned. **actGetoff** has a noise that is never heard, because both of its limits are the same.
- **Rdr_GifSend** (rdr.c) clears the status of DMA channel 1 and then sends on channel 2.
- **Rdr_SetupCamera and Rdr_SetupCameraAngle** (rdr.c) set the picture's mode to NTSC and make the picture 5 % lower, always. Probably a question was meant, `=` for `==`; that is a guess.
- **Rdr_VUStripShape, Rdr_VUStripShapeRemoveScale and SplitRender** (rdr_shape.c) write the light from all sides to the wrong place for a shape without bit 1 in rdrFlags, because the pointer still leads to the fog. In **Rdr_VUStripShapeClutSwap** the pointer has no value at all then.
- **Rdr_SpritePut** (rdr_sprite.c) doesn't set the four numbers of the blending for a sprite of listType 4.
- **Rdr_FntPrintf and Rdr_FntStrlen** (rdr_font.c) take the other arguments from behind the first one in memory, as dbg_msg does.
- **cameraSetting** (goi_packs.c), which sets up the ending's shots, looks behind the table for the last shot and in front of it for the first. **getReplayChangePos** reads behind the table when the number of the shot is the number of shots.
- **modeSetting** (goi_packs.c) shifts by 32 for the highest level, which this processor takes for 0, so the old choice stays.
- **replayChangeControl** (goi_packs.c) returns no value when it is only told to start anew, and **TrainCarInit** (etc_car.c) none when there is no room for another event.
- **ChangeObjGroup** (change_poly.c) takes the entries of a group for pointers; they are structures.
- **SetPeople** (nd_people.c) adds a vector whose y never got a value to a place.
- **BreakDrumcans** (set_obj_tbl.c) places the parts by the table of the boxes, not by its own.
- **SaveBackupFunc** (menu.c) passes a variable that has no value to callWarnning when a memory card can't be formatted. The error is in another one, retBK.
- **execCamera** (camera.c) reads the entry -1 of a table of views when no view is nearer than the one before.
- **Three calls of the demonstration** (goi_packs.c, adv_pack.c) are in the table of functions without a prototype: the radius within which the course is loaded arrives as a double, and the distance as a whole number.
- **Four functions of the renderer that nothing calls:** Rdr_FntUnload (rdr_font.c) would load the font again that is to go, not the others. Rdr_ShadowVol (rdr_volshadow.c) passes the camera where its place belongs. Rdr_GifTex (rdr_gifpack.c) compares the texture's flags with the numbers of two formats. Rdr_VUSkin (rdr_skin.c) leaves two members unset that Rdr_AllItems reads.

## Not checked

- The game was never run for this project. What the comments say about it comes from reading the code.
- There is no link step: functions are compared one by one.
- 118 matching functions have other records than the original (`tools/records.py` lists them). In at least 90 of them it is a block without a variable that the original has more, or has at another place; some come from calls without a prototype. The instructions don't show what stood there. In nlLocate, SetHelicopter, putSpriteBlock and Rdr_GifTex ours have a local more, and in PutCourse_Crazy_DCM a register for the result of nlLength: nlLocate has matched in no other of about thirty forms, putSpriteBlock in no other of about two hundred.
- The six pictures of the loading screens in main.c, 332,384 bytes, aren't in the source: `config/game.json` names them.

## Tests of the tools

The counts of changed addresses and planted mistakes are from the state before parentMain and Rdr_SkinConstruct matched.

- `tools/selftest.sh` with Hard Hitter Tennis's folder (it needs that game's executable and compiler): both comparison programs and the rule checker give what their examples ask for, among them 248 findings of the rule checker.
- `tools/tests/planted.sh`, a part of it: 55 cases in this project's own files, among them a changed half of an address, a letter of a text, the last place of a float, a member of the same type, a number in a table, two functions in the wrong order, a register, macro, `volatile` or assembly in a function that isn't on the list: all as expected.
- `tools/tests/pairtest.py 100000` changed each of the 30,719 addresses in the matching functions once. 155 changes weren't noticed, all but six of them at constants in the small data. The 96 of an earlier run were looked at: each leads to the next one of two equal constants, such as 0.00001 in anim.c and 65536 / 2 pi in nlmath.c.
- `tools/records.py`: 1,882 of the 2,000 matching functions have the original's blocks and variables, with their types and registers.
- **Planted mistakes:** `build/bin/mutate -s src -n 1 -r 20261227` tried 1,558 changes. 172 didn't compile, and 1,381 of the other 1,386 were noticed. Four of the rest give the same code, among them `while (2)` for `while (1)` and a number in the unreachable part of Strm_GetSize. The fifth, a letter in a text of PAL_SettingLoop's unreachable part, is found by `tools/compare.py` (CONSTANTS), not by `match`.
- 830 functions, 761 of them unread machine drafts, were compared with both comparison programs: they agree on every one.
