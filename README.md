# Go Game project in university

This is a go game project made by 2 university students which is written entirely in C++ using SFML library for UI

This project only works on windows OS.

## Demo video

[Watch the project demo on YouTube](https://www.youtube.com/watch?v=lg47zERbiPs)

## AI instruction

The KataGo opponent integration is an inherited feature from the original project, not a new feature added in the CS160 upgrade. This project's AI integration supports Windows only and cannot be used on macOS.

Since AI is very heavy and cannot be compacted, this is an instruction on how to download and include AI in the game, step by step.

Step 1: Make an empty folder, name it "Katago".

Step 2: Click https://github.com/lightvector/KataGo/releases/download/v1.16.4/katago-v1.16.4-opencl-windows-x64.zip to download.

Step 3: Extract the downloaded file to "Katago" folder.

Step 4: Click https://media.katagotraining.org/uploaded/networks/models/kata1/kata1-b28c512nbt-s12043015936-d5616446734.bin.gz to download the model.

Step 5: Rename the downloaded file in step 4 into "model.bin.gz" and put it in "Katago" folder, DO NOT extract the file. You can visit https://katagotraining.org/networks/ to manually download any model you want, the rename step is the same, just to make sure that it MUST HAVE ".bin.gz" and not ".txt.gz".

Step 6: Put the whole "Katago" folder into the Game folder (the same folder level as "include" and "src").

Voila, this is the end of the AI instruction.

## Simple instruction

Ensure that CMake is available in your machine. You can download CMake from the official website https://cmake.org/download/

After that open the terminal in the current location pointing to the root of the project, then run these command lines

Remember to connect the device to the internet since CMake will download SFML after you run the programs

```
cmake -B build
cmake --build build
```

After all the preparations are finished, from the root of the project go to the `build/bin/Debug/` gogame and run the `gogame.exe`

More detail instructions are inside the `INTRUCTIONS.md` file

## Beginner assistance

Assistance is on by default. Use **Assistance: ON/OFF** in the game side panel to show or hide the learning overlays.

- Hover over a stone to outline its connected group and mark its empty neighboring intersections in green. The side panel shows the number of stones and distinct liberties; a liberty shared by several stones counts once.
- Red-orange outlines mark groups in **atari** (exactly one liberty). Hovering such a group also shows `ATARI` in the readout.
- Assistance follows the displayed position, including captures, undo/redo and history previews. It does not play a move or change the rules.
- Rejected suicide and superko moves open an English explanation. Close it to continue playing; these explanations remain available when assistance is off.

## Timed games and komi

The New Game screen offers **Untimed**, **1 min**, **5 min** and **10 min** of main time per player, without increments or overtime. Click **Komi: ... (edit)** to enter a value from -50 to 50 in half-point steps; komi is added to White's area score. The selected value is shared by live scoring, history review and KataGo.

Both clocks appear in the game side panel. A green outline identifies the active player, `*` marks a running timed clock and `||` marks a paused clock. A clock turns red at 30 seconds or less. Playing a move or passing changes the active clock; reaching zero ends the match with a timeout result.

This is a practice-game clock policy: settings/menus, dialogs, history review and an unfocused window pause the clocks. Undo/redo keeps time already spent; reset starts both clocks from the selected limit. Saving preserves both remaining times, komi and the outcome. Loading resumes without charging time spent outside the application. Legacy saves without timing fields load untimed with 7.5 komi. After closing the result dialog, completed games can also be saved.

AI search time counts even if the existing engine bridge temporarily blocks window updates during the search.

## Interactive endgame scoring

Two consecutive passes now open a scoring view and pause the clocks. Click a stone to mark its entire connected group as dead; click it again to restore it. Red crosses mark dead stones, black/white squares show territory ownership, and gray dots show neutral points. The side panel displays remaining stones, territory, White's komi and the resulting totals.

Scoring uses Chinese area: remaining stones plus owned empty intersections, with komi added to White. Removed dead stones make empty intersections; prisoners are not added as separate points. During play and history review, the `Area:` values are raw area counts with komi, not an AI prediction.

Choose **Confirm Result** to finish the match, or **Resume Play** to clear the dead-group marks and continue from the unchanged played position. Passes remain in history; two new consecutive passes are needed to open scoring again. AI turns stop during scoring and resume when appropriate after Resume Play.

**Save game** is available while scoring. Saves preserve pending/confirmed scoring, whole-group markings and clocks. Confirmed territory remains visible at the latest position; older history positions show their own boards. Earlier completed saves remain completed when loaded.

## Game review

Use **First**, **Previous**, **Next** and **Latest** above the move list. First shows the empty starting board. Previous/Next step through individual moves, including passes; clicking a move selects it and highlights its row. The yellow header shows the selected move and the total number of moves. The board, last-move marker, assistance overlays and area counts follow the selected position.

**Left/Right** step backward/forward, **Home** shows the start, and **End** or **Escape** returns to the latest live position. Reaching the final move with Next stays in review; choose Latest to leave review. Clocks pause during review, and board placement, undo/redo, passing, resignation and reset cannot change the match while reviewing. Review controls wait until an AI turn finishes and do not process shortcuts inside dialogs.

Toggle **Numbers: ON/OFF** to label surviving stones with their original move numbers. Captures remove labels, passes consume a number without placing a label, and a later stone at the same point gets its own number. The selected move is colored when it is a stone; a pass is identified in the header and move list. Labels resize with the board, and the four navigation buttons share one fitted font size.

**Save game** saves the full match even while an earlier position is displayed. Completed games retain their result, komi, clock settings and scoring choices when reopened from Load Game. Close the result dialog to review them; reopening a completed AI game does not require starting KataGo.

Repository-specific contributor instructions are stored in `.idea/AGENTS.md`. Only that file is tracked from `.idea/`; private reports and scratch files stay ignored.

## Playable beginner puzzles

Choose **PUZZLES** from the main menu, then **Play puzzle**. Each lesson has its own 9x9 position and objective; blue rings mark the target stones. Play Black by clicking an intersection. Legal moves use the existing capture/suicide rules. A legal move outside an accepted teaching line stays visible with incorrect feedback; **Retry** restores the starting position. Illegal occupied/suicide moves leave the position unchanged and allow another attempt.

The atari lesson includes an automatic scripted White reply and two accepted continuations. These are finite authored teaching lines, not an engine that evaluates arbitrary variations. Completing an accepted line also checks its capture, liberty, connection or two-eye objective. **Reveal Solution** resets the position and shows one move at a time through **Next step**, with an explanation at the end. Revealing alone never awards a solved mark. Retry permits a fresh attempt; an existing solved mark is retained.

**Previous / Next puzzle**, **All puzzles**, **Back to menu** and Escape provide navigation. The collection displays solved counts and separate **Not solved / Solution viewed / Solved** states. Records are keyed by stable puzzle IDs in `saved/puzzles/progress.json`, separate from match saves. Writes use a temporary file and backup; unreadable records and write failures produce a visible message. Puzzle play does not change a normal match, history, clocks or KataGo. Existing responsive layout and shared minimum fitted font sizes are retained.

### Positions and study references

The six positions in [assets/puzzles/beginner.json](assets/puzzles/beginner.json) are **original project exercises**, inspired by standard concepts explained in the [British Go Association's How to Play guide](https://www.britgo.org/intro/intro2.html). No BGA diagrams, artwork or published problem positions are reproduced. Each JSON entry records its study URL and relevant section; this table connects that research directly to the playable content. Coordinates use A-H,J and rows 1-9. Black moves first; W denotes the scripted White reply.

| Puzzle ID | Teaching line | Objective and BGA study reference |
| --- | --- | --- |
| capture-one | E4 | Capture E5; capturing stones, diagrams 2-4 |
| capture-group | E5 | Capture D6/E6; capturing strings, diagrams 5-7 |
| escape-atari | E4, W D4, E3 **or** F4 | Restore at least three liberties after White replies; atari, diagrams 2-4 |
| capture-to-escape | E4 | Capture D5/D4 to give the marked group two liberties; capturing and suicide, diagrams 8-9 |
| connect-groups | E5 | Connect D5/F5; strings, diagram 5 |
| two-eyes | D7 | Divide C7-D7-E7 into two eyes; life and death, diagrams 10-11 |

The catalog loader rejects overlapping stones, out-of-range points, initial groups without liberties, illegal solution moves and final lines that fail their objective. If the catalog cannot load, the collection shows an error and still allows returning to the menu. The eye check is scoped to this lesson's enclosed empty regions; it is not a general life-and-death solver.

## Full repository on Github

The Github link to the full project with instruction is: https://github.com/TranPhucKhanhh/Go-Game-Project.git

