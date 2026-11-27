# Backend 64-Bit Porting Issues

This note summarizes the broad categories of backend code that are likely to break,
miscompile, or corrupt memory when the backend DLLs are built as 64-bit code. It is
not an exhaustive bug list; it is a map of the recurring patterns to audit first.

The short version is that much of the backend is still shaped like a 32-bit
decompilation. Some code merely uses fixed-width game values, which is fine. The
problematic code is where pointer-sized C objects are mixed with 32-bit layout
assumptions.

## Actor Work Struct Layout

The original `sprite_status` occupied 68 bytes on 32-bit MSVC. All 52 distinct
handlers in the R11A dispatch table now access actor state through named fields.
This includes the common checkpoint marker, which also has a converted R4
implementation. Fields shared with legacy stage code, such as the player's
power-up timers and a spring's parent slot, have typed views of the original
scratch area. Private state, including native pointers, lives in the appended
`state` union. See `docs/sprite_status_layout.md` for the original offsets.

The R11A validation compared the original Win32 stage with converted Win32,
Windows x64, and emulated big-endian s390x builds. All 346 scenarios matched
over 82,368 frames, including the shipped `KEY11A.BIN` recording, all 227
present-time object placements, and a scripted finish through the results
screen. The traces included actor fields, child creation and removal, sprite
and tile commands, sound events, score, and checkpoint coordinates. The same
scenarios passed a native Linux build with alignment sanitization enabled.

The remaining time periods in Palmtree Panic Act 1 (R11BÃ¢â‚¬â€œD) and all four in
Act 2 (R12AÃ¢â‚¬â€œD) use the same converted actors plus the Act 2 swing. Each swing
link keeps its pivot, angle, and angular speed in typed state. The two Act 2
future stages also keep their 32-bit background scroll phases in an aligned
array.

Across these seven variants, 2,819 scenarios matched the original Win32
reference over 639,305 frames on converted Win32, Windows x64, emulated
big-endian s390x, and native Linux with alignment sanitization. These runs
covered all 1,961 period-specific placements, every active dispatch handler,
and a scripted finish in each variant. Swing traces covered all eight motion
profiles, full and partially full actor pools, and landing, riding, and
dismounting with either player slot. The comparisons included all 224 visible
scanlines of horizontal scrolling.

Act 3's good and bad futures (R13C and R13D) use native pointers between the
pilot and fourteen boss parts. The limbs have typed joint offsets and debris
velocities. At breakup, a hip inherits the original contribution of its walking
angle step to its horizontal velocity. If fewer than fourteen slots are free,
the pilot retries assembly on the next frame.

For the Act 3 comparison, the Win32 reference compiled the boss source from
`master` against the pre-port stage. Converted Win32, Windows x64, emulated
big-endian s390x, and alignment-sanitized Linux matched over 278 scenarios and
110,918 frames. These included all 61 placements in each future and scripted
fights covering shield contact, three hits, breakup, escape, the end-of-stage
generator, and the results screen. Separate runs exercised every shortage from
zero to thirteen free slots and verified recovery once fourteen became available.

### Collision Chaos (R31AÃ¢â‚¬â€œD, R32AÃ¢â‚¬â€œD, R33C/D)

Round 3 actors use typed state for their timers, velocities, and links. The
projector keeps a native pointer to its explosion sequence. The rotating spike
balls keep both halves of their target coordinates, and the drum updates the
high byte of its fixed-point speed. The scrolling code updates its phase
accumulators as pairs of 16-bit words in the original scanline work buffer.

The comparison uses the pre-port Win32 stage, with the Act 3 boss compiled
directly from `master`. In the animal and capsule sprite tables, rows start
four entries apart and the first three slots select the time period. The
original index included the round number and read beyond both tables. The
reference selects the entry using the act byte and the time period.
It also returns the vertical collision result to the horizontal check's caller,
uses the foreground camera position above the waterline, and starts the bad
future's parallax interpolation with a zero fractional part.

The 4,150 replays cover 936,392 frames per build on Win32, Windows x64,
emulated big-endian s390x, and native Linux with alignment sanitization. The
comparisons include all 2,974 period-specific placements, all active dispatch
handlers, and all 224 visible scanlines. They include partially allocated spike
chains, the pocket and pinball board, and both boss fights through three hits,
escape, generator destruction, and the results screen. The gate and moth
animation sequences have explicit end markers because the animation reader
scans ahead for the first command. When the camera moves left, the placement
loader stops at the first entry before reading the preceding object's position.

### Tidal Tempest (R41Aâ€“D, R42Aâ€“D, R43C/D)

The switch doors and moving walls keep native pointers to their switch flags.
The capsule and projector keep native pointers to their explosion sequences.
The underwater boss uses both public speed fields as the halves of a single
fixed-point value while its shield expands and contracts. Its helpers read and
write the halves by significance on either byte order.

The reference was the pre-port Win32 stage with both Act 3 boss modules from
`master`. For the comparison, the reference uses the act and period to index
the animal sprite table, initializes the foreground scroll word above water,
and explicitly returns the escalator's collision result. The port also uses
unsigned 32-bit arithmetic for the shared random generator so the bubble
trajectories retain the original wraparound under optimization.

All 2,692 scenarios matched across converted Win32, Windows x64, emulated
big-endian s390x, and native Linux with alignment sanitization. The 708,882
frames per build cover all 1,634 period-specific placements, every active
dispatch handler, all 224 visible scroll lines, and the shipped `KEY43C.BIN`
recording. The scripted finishes include both Act 3 futures through the
16-bubble shield, boss escape, generator destruction, and results screen.
Separate allocation checks fill the actor pool, release a slot for the boss
mechanism, and then release more slots for its shield.

### Quartz Quadrant (R51A–D, R52A–D, R53C/D)

The transport tubes keep native pointers to their waypoint tables. The spider
keeps its animation pointer, and the projector and capsule keep pointers to
their explosion sequences. The swing, caterpillar, and bridge use explicit
actor-slot links. The bridge waits for all eight segments before it becomes
rideable. The boss also retries when there are too few slots to create a
required part.

The pre-port Win32 stages supplied the reference, with the Act 3 boss compiled
from `master`. All 3,067 scenarios matched over 779,264 frames per build on
Win32, Windows x64, emulated big-endian s390x, and native Linux with alignment
sanitization. They cover all 2,015 period-specific placements and every active
dispatch handler. The traces include the 224 visible scroll lines, tube entry
through release, bridge deflection, and both conveyor fights through generator
destruction and the results screen. Separate checks exercised all shortages
from zero to seven available bridge segments and allocation retries for the
boss parts. AddressSanitizer also passed the 856 scenarios in R51A, R52B,
and R53C.

### Wacky Workbench (R61A–D, R62A–D, R63C/D)

The catapult and ice actors keep native parent pointers. Transport tubes,
extending blocks, and explosion sequences keep native pointers to their
scripts. Sonic's Round 6 controller and the stage actors now use the same
named player fields for damage, riding, orbiting, jumping, and control lock.
The boss waits for all three mechanism slots before enabling collision.

The reference was the pre-port Win32 stage with the Act 3 boss from
`master`. Both builds use the act and period to index the animal and capsule
sprite tables, initialize the fractional scroll phase in the two past stages,
and explicitly return the collision results for the grasshopper, rotating
platform, and player damage paths.

Converted Win32, Windows x64, native Linux with alignment sanitization, and
emulated big-endian s390x match the reference across 3,671 scenarios and
900,454 frames per build. These cover all 2,501 period-specific placements,
every active dispatch handler, and all 224 visible scroll lines.
Both Act 3 futures run through four scripted hits,
the boss escape, generator destruction, and results. Separate comparisons
exercise catapult launch, ice escape, transport tube release, and jumping off
the rotating platform. Allocation checks cover zero, one, and two available
boss-part slots and recovery after three become free. AddressSanitizer passed
all 999 scenarios in R61A, R62B, and R63C.

### Stardust Speedway (R71A–D, R72A–D, R73C/D)

The firefly controller keeps native pointers to its placement flags and
formation table. The flying enemies keep native animation pointers, and the
projector and capsule keep pointers to their explosion scripts. The rotating
spring links its head, sides, and rider by actor slot. It preserves the
original launch speed at each angle.

Eggman reserves space for both jets, Metal Sonic, and the four beam segments
before starting the race. He prefers slots after his own to preserve update
order and can use earlier slots when necessary. The allocation checks cover
zero through six free slots, recovery when a seventh becomes available, and
a ship in the last slot with free slots scattered earlier in the pool.

The pre-port Win32 stages supplied the reference, with the Act 3 boss from
`master`. The converted Win32 and Windows x64 builds, native Linux with
alignment sanitization, and emulated big-endian s390x matched across 5,355
scenarios and 1,117,903 frames per build. They cover all 4,309 period-specific
placements, every active dispatch handler, and all 224 visible scroll lines.
The scripted races exercise both winners in both futures. Sonic's winning
runs continue through Eggman's departure, Amy's rescue, and the results
screen. AddressSanitizer passed all 1,424 scenarios in R71A, R72B, and R73C.

### Metallic Madness (R81A–D, R82A–D, R83C/D)

The shrinking beam keeps a native pointer to its impact sprite. The transport
tube keeps a pointer to its waypoints, and the scarab keeps pointers to its
placement flags and animation. The springs spawned by the spinning tops and
spike platforms use the same parent slot and offsets as the shared spring
handler. The final boss updates its packed vertical speed through the public
speed fields. Its mechanism waits for four free slots before creating the wings.

The pre-port Win32 stage supplied the reference. Both builds use the act and
period for animal and capsule sprite selection, start the R82A parallax
interpolation with a zero fraction, terminate the disappearing platform's
animation tables, and explicitly return the door, rotating bar, and boss spark
callback results. The R81C palette cycle addresses two colors beyond its
three-entry array and reads its final index from padding. The port stores all
six steps and both extra colors explicitly. The reference uses the palette
bytes at file offsets 0x3e170 and 0x3e180 in the repository's PS2 R81C.ELF.

All 3,204 scenarios matched over 857,257 frames per build on converted Win32,
Windows x64, native Linux with alignment sanitization, and emulated big-endian
s390x. They cover all 2,197 period-specific placements, all 62 distinct active
dispatch handlers, the shipped KEY82A.BIN recording, and scripted four-hit
fights in both futures through Amy's ending transition. Comparisons include
actor state, sprite and sound events, the visible palette, and all 224 scroll
lines. AddressSanitizer passed the 900 scenarios in R81A, R82B, and R83C.
Separate checks exercise boss allocation with zero through four available
slots, recovery when a fifth becomes free, and the bomb's fire burst with
zero through seven free slots.

### Warp

Sonic's four trail sprites use the actor countdown for their 240-frame pause.
Each warp particle stores its two 16.16 velocities and its lifetime in aligned
actor fields. The particle still takes its first movement step on the spawn
frame and expires on the 45th step.

The pre-port Win32 reference and the converted Win32, Windows x64, native Linux
sanitizer, and emulated big-endian s390x builds produced identical traces in
464 scenarios. The comparisons cover actor positions and lifetimes, every sprite
command, palette fades and cycling, scroll values, sounds, and the completion
result. They exercise all 420 possible exit frames, each of the 28 particle
slots as the only free slot, a full pool, and repeat initialization. The x64
frontend also played the full standalone warp and loaded R11B afterward.

### Special stages

All 16 handlers use named fields in `sprite_status_sp`. A UFO keeps native
pointers to its first waypoint, its next path segment, and its shadow. The
shadow points back to its UFO. Sonic's steering and camera share one 16.16
heading. Regular UFOs test bit 8 of the destruction timer and time UFOs test
bit 0, preserving their different explosion rates.

The module decodes the map's little-endian tile words on load. The rotating
floor uses four signed 16-bit values per scanline. Background scrolling reads
the integer and fractional words by their significance on either byte order.

Across the seven regular maps and the bonus map, 48 replays covering 60,375
frames per build matched the pre-port Win32 reference on converted Win32,
Windows x64, native Linux with address and undefined-behavior sanitizers, and
emulated big-endian s390x. The comparisons cover actor state, sprite and tile
commands, audio events, floor projection, scrolling, palette fades, and stage
results. Scripted encounters collected all six UFOs and the time UFO on each
map. Other replays exercised timeout, Time Attack completion and cancellation,
and long-running waypoint movement. A dynamically loaded Linux build matched
the same traces. The x64 frontend loaded all eight maps with the shipped
graphics and returned to R11B after the first map's timeout and results screen.

After that comparison, the portable ending adopted the NTSC Sega CD timing.
Each white fade takes 24 ticks at 60 Hz, eight per color channel. The results
screen draws the initial bonuses during fade-in. It transfers 20 internal
points per tick (200 on the display) for up to 480 ticks and credits any
remaining bonus on the last tick. The frontend keeps time across display
refreshes and holds the indexed image still while the palette changes.
[Sega CD results loop](https://github.com/sonicretro/scddisasm/blob/main/src/Special%20Stage/Main.asm#L356-L404)
and [white fade routines](https://github.com/sonicretro/scddisasm/blob/main/src/Special%20Stage/Main.asm#L2409-L2563).

## Shared DLL ABI Uses Untyped Positional Tables

The round, special, and title DLLs receive frontend services through positional
tables rather than typed structs:

- `src/game.c`: `void DLL_meminit(char ***pBufTbl, void **pFuncTbl)`
- `src/r4/game4.c`: same `DLL_meminit` pattern
- `src/title/*/*entry.c`: `DLLInit(engine_dll *lpDllIn, char ***pBufTbl, void **pFuncTbl)`
- `src/frontend/globals.c`: defines the frontend-side `memoryTbl` and `functionTbl`

This can work in a 64-bit build only if every DLL and the frontend are rebuilt
with exactly matching pointer sizes, slot order, and function prototypes. It is
very easy to be off by one slot or to assign a function through the wrong
prototype.

Specific examples of prototype drift:

- `src/game.c` declares `sPrintf` as `void (*)(char *, const char *, ...)`.
- `src/title/soundtst/sndentry.c` declares `sPrintf` as `void (*)(char *, char *)`.
- Several title DLLs declare `CDPause` as `void (*)(void)`, while the frontend
  implementation is `void CDPause(Sint16 mode)` in `src/frontend/sound.c`.

On x86, calling convention accidents are often masked by the stack-based ABI. On
x64, the Windows calling convention uses registers and has stricter varargs
rules, so mismatched prototypes are much more likely to pass bad arguments or
break when optimized.

## 32-Bit Handles And Pointer-Sized Values

Some title/HMX interfaces store handles or pointer-like values in `Uint32`.
That matches the original 32-bit executable but truncates real pointers or
handles in a 64-bit process.

Examples:

- `src/title/common/engine_dll.h`: `Uint32 hWnd;` and `Uint32 hSurf;`
- `src/title/ta/ta.c`: `Uint32 ghWnd = 0;` and `Uint32 hSurf = 0;`
- `src/title/opening/opnentry.c`: `Uint32 hSurf = 0;`
- `src/title/common/hmx_types.h`: `Uint32 **lphBmp`, `Uint32 *lphTile`,
  `Uint32 *lphGrid`, `Uint32 *hBmp`, and `Uint32 *lphSpr`

The winexe reference shows the same original assumption, for example
`src/winexe/dll.c` casts `hWnd` and `hSurf` to `UINT` before passing them to
title DLLs. A 64-bit frontend should use `uintptr_t`, `intptr_t`, or real opaque
pointer/handle typedefs for these values instead of `Uint32`.

## Pointer-Size-Dependent Shared Structs

Some shared structs are passed across DLL boundaries and contain pointers. They
are safe only if both sides agree on the exact 64-bit layout.

Examples:

- `src/types.h`: `game_info` contains `void *pSprBmp`, `Uint16 *ptv_adr`, and
  `Uint16 *sm_adr0`.
- `src/title/common/hmx_types.h`: `draw_context` contains many HMX object
  pointers and arrays of pointers.
- `src/title/common/engine_dll.h`: `engine_dll` contains many callback pointers
  as `void *`.

If a 32-bit DLL talks to a 64-bit frontend, this cannot work at all. If all
modules are 64-bit, it can work, but the ABI should still be made explicit so
that a future field reorder, packing change, or compiler difference does not
silently desynchronize the frontend and backend.

## Type Punning, Endianness, And Strict Aliasing

The backend frequently reinterprets data through incompatible pointer types or
unions to access low/high bytes and words.

Examples:

- `src/dircol.c`: manually splits `Sint32` values into 16-bit pieces
- Many files use `int_union`, `uint_union`, `short_union`, and `ushort_union`
  as register views.

The register unions in `src/types.h` now place their named halves and bytes in
host order. The main-stage map loader decodes the little-endian map files when
running on a big-endian host. Casts between unrelated pointer types elsewhere
still need an aliasing and alignment audit.

## Whole-Object Copies And Clears

The actor system often copies or clears entire `sprite_status` objects:

- `src/action.c`: `frameout` clears `sizeof(*pActwk)`.
- `src/r4/tobiras4.c`: `sMemCpy(pNewActwk, pActwk, sizeof(*pActwk));`
- `src/actset.c`: actor allocation scans the global `actwk` array as
  `sprite_status` objects.

These are fine only if the real runtime actor object is allowed to grow. In this
codebase, however, many actor fields are addressed by 32-bit byte offsets. Once
`sizeof(sprite_status)` and internal offsets change, these copies preserve the
wrong layout and can copy pointers into places where old code expects 16-bit or
32-bit scratch values.

## Winexe Reference Code Has Additional 32-Bit API Assumptions

This is mostly outside the backend DLLs, but it is useful context because the
backend was decompiled against this ABI. The winexe reference code contains many
Win32-era casts that are not valid on 64-bit Windows:

- `src/winexe/cdaudio.c`: casts parameter pointers to `DWORD` for `mciSendCommand`.
- `src/winexe/wave.c`: stores a pointer in `waveHdr.dwUser` via `(DWORD)pWaveInfo`.
- `src/winexe/winmain.c`: compares module handles with `(ULONG)ghGameStageDll < 32`.
- `src/winexe/dll.c`: casts `HWND`/surface handles to `UINT` for `engine_dll`.

These examples explain why the backend headers still expose 32-bit handle fields.
They should not be copied into a 64-bit frontend.

## Suggested Audit Order

1. Stabilize `sprite_status` so its decompiled byte/word/long slots mean the
   same thing on every target.
2. Remove all pointer-array casts on actor objects, or replace them with actor
   side tables.
3. Change pointer/handle storage in title/HMX interfaces from `Uint32` to
   `uintptr_t` or typed opaque pointers.
4. Replace the untyped positional function tables with typed structs, or at
   least centralize the slot definitions and static-check every prototype.
5. Add compile-time checks for all ABI structs shared across DLL boundaries.
6. Only after the layout is stable, enable 64-bit warnings and fix the remaining
   pointer truncation, aliasing, and prototype warnings.

