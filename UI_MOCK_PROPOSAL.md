# OBS Bracket Plugin UI Mock Proposal

## 1) Caster Primary Panel

### 1.1 Setup Mode (no active tournament)
```text
+----------------------------------------------------------------------------------+
|  OBS Bracket Control                                                    [SETUP]  |
+----------------------------------------------------------------------------------+
|  [Create Tournament]   [Import Challonge]                                         |
|                                                                                   |
|  New Tournament                                                                   |
|  Tournament Name: [______________________________]                                |
|  Elimination Type: [ Single v ]                                                   |
|                                                                                   |
|  Players                                                                          |
|  +----------------------+----------------------+----------------+----------------+ |
|  | Name                 | Avatar (optional)    | Seed           | Actions        | |
|  +----------------------+----------------------+----------------+----------------+ |
|  | [Player 1__________] | [Choose file_____]   | [1__]          | [Remove]       | |
|  | [Player 2__________] | [Choose file_____]   | [2__]          | [Remove]       | |
|  +----------------------+----------------------+----------------+----------------+ |
|  [Add Player] [Auto-fill test names]                                              |
|                                                                                   |
|  Match Rules                                                                      |
|  Default Rounds per Match: [ BO3 v ]                                              |
|  Finals Override: [ BO5 v ] [Enable]                                              |
|                                                                                   |
|  Bracket Generation                                                                |
|  [Random Match Generation]    [Preview Bracket]                                   |
|                                                                                   |
|  [Cancel]                                                      [Start Tournament] |
+----------------------------------------------------------------------------------+
```

### 1.2 Live Mode (active tournament)
```text
+----------------------------------------------------------------------------------+
|  OBS Bracket Control      Tournament: EVO Weekly #27               [LIVE] [LOCK] |
+----------------------------------------------------------------------------------+
|  Bracket Key: BRK-9921     Winners Key: W-9921     Losers Key: L-9921            |
|  On-Air: [Bracket Source: LIVE] [Top-8 Source: PREVIEW]                           |
+-----------------------------------+----------------------------------------------+
| Bracket Overview                  | Match Timeline (single scroll)                |
|                                   |                                              |
| Winners [expanded]                | [Search match/player______________________]   |
|  R1 -> R2 -> R3 -> Finals         |----------------------------------------------|
|  Winner path highlighted (color)  | #21  Round 3   Player A vs Player B          |
|                                   | Score: [2] - [1]  [Apply]  [Undo Last]       |
| Losers [collapse/expand]          | [DQ Player A] [Replace Name]                 |
|  (collapsible on narrow widths)   |----------------------------------------------|
|                                   | #22  Round 3   Player C vs Player D          |
|                                   | Score: [0] - [2]  [Apply]                    |
+-----------------------------------+----------------------------------------------+
| Quick Actions                                                                     |
| [Open Top-8 Panel] [Pause Audio] [Resume] [Stop] [Mute Video]                    |
| [Finalize Tournament] (requires confirmation)                                      |
+----------------------------------------------------------------------------------+
| Hotkeys: Next Match | Winner Left | Winner Right | Score + | Score -             |
+----------------------------------------------------------------------------------+
```

### 1.3 Completed Mode
```text
+----------------------------------------------------------------------------------+
|  OBS Bracket Control                                            [COMPLETED]       |
+----------------------------------------------------------------------------------+
| Tournament finalized. Editing is disabled except archive/export actions.          |
| [Export Challonge-Compatible] [Duplicate as New Setup] [Create New Tournament]    |
+----------------------------------------------------------------------------------+
```

## 2) Top-8 Floating Panel (auto-opens when Top-8 source becomes available)
```text
+---------------------------------------------------------------+
| Top-8 Overview                                    [Pin] [X]   |
+---------------------------------------------------------------+
| 1. Player A         5. Player E                               |
| 2. Player B         6. Player F                               |
| 3. Player C         7. Player G                               |
| 4. Player D         8. Player H                               |
|                                                               |
| Auto-derived from live bracket results                        |
| [Refresh now] (optional debug/manual sync)                    |
+---------------------------------------------------------------+
```

## 3) Source Properties: streaming tournament bracket

```text
+---------------------------------------------------------------+
| Source: streaming tournament bracket                          |
+---------------------------------------------------------------+
| Layout                                                        |
| Base Design: [1920x1080]     Responsive Scaling: [Enabled]   |
| FPS Cap: [30]                                                    |
|                                                               |
| Data Binding                                                  |
| Update Mode: [Event-driven]                                  |
| Missing Data Behavior: [Show Placeholder]                    |
|                                                               |
| Background Media                                              |
| Mode: ( ) Image   ( ) Video                                  |
| Image File: [________________________] [Browse]              |
| Video File: [________________________] [Browse]              |
| Transition: [Cut] (Fade optional if enabled)                 |
|                                                               |
| Audio                                                         |
| MP3 File: [__________________________] [Browse]              |
| Loop: [x]  Pause [ ]  Resume [ ]  Stop [ ]                   |
| Mute Video: [x]                                               |
| Routing: Standard source audio in OBS mixer                  |
|                                                               |
| Composition                                                   |
| Caster Logo Slot: [____________________] [Browse]            |
| Sponsor Slot:     [____________________] [Browse]            |
| Name Overflow: [Wrap]                                         |
+---------------------------------------------------------------+
```

## 3.1 Broadcast Output Mock: streaming tournament bracket (viewer-facing)

```text
+----------------------------------------------------------------------------------+
| [Sponsor Banner / Slot]                                              [Caster Logo]|
+----------------------------------------------------------------------------------+
| Tournament: EVO Weekly #27                         Bracket Key: BRK-9921         |
| Winners: W-9921                                    Losers: L-9921                |
+----------------------------------------------------------------------------------+
| WINNERS BRACKET TREE (upper half)                                                |
|                                                                                  |
| R1              R2                 R3                     WINNERS FINAL          |
| A (2) ----\                                                                    |
|           +-- A (2) ----\                                                     |
| B (1) ----/               +-- A (3) ----\                                     |
|                             C (1) ----/    +-- A (W)                           |
| C (2) ----\                               /                                     |
|           +-- C (1) ---------------------/                                      |
| D (0) ----/                                                                    |
|                                                                                  |
| Winner path highlighted in accent color                                          |
+----------------------------------------------------------------------------------+
| LOSERS BRACKET TREE (lower half)                                                 |
|                                                                                  |
| LR1               LR2                    LR3                  LOSERS FINAL       |
| B (2) ----\                                                                     |
|           +-- B (1) ----\                                                      |
| D (0) ----/               +-- C (2) ----\                                      |
|                             B (1) ----/    +-- C (L-W)                          |
| C (2) ----\                               /                                     |
|           +-- C (2) ---------------------/                                      |
| X (1) ----/                                                                     |
|                                                                                  |
| Winner path highlighted in accent color                                          |
+----------------------------------------------------------------------------------+
|                           (Background image OR video)                            |
+----------------------------------------------------------------------------------+
```

Viewer-facing only:
- Bracket visuals
- Branding slots
- Background media
- Winners tree rendered in upper section
- Losers tree rendered in lower section

Never viewer-facing:
- Audio controls
- Score editing controls
- Any caster management UI

## 4) Source Properties: streaming tournament top-8

Same controls as bracket source, with content target set to Top-8 presentation.

```text
+---------------------------------------------------------------+
| Source: streaming tournament top-8                            |
+---------------------------------------------------------------+
| Same sections: Layout / Data Binding / Background / Audio /  |
| Composition, tuned for Top-8 rendering.                      |
+---------------------------------------------------------------+
```

## 5) UX Interaction Rules (Implementation-Oriented)

- Score changes require explicit `Apply` per match.
- `Undo` only reverts the most recent applied action.
- In Live mode, allowed edits are:
  - score changes
  - player disqualification (with confirmation dialog)
  - player name replacement
- `Finalize Tournament` always requires confirmation dialog.
- When source becomes hidden in current scene:
  - MP3 stops
  - when visible again, MP3 restarts from beginning
- Controls are caster-only by presentation:
  - visible in source properties and caster panel
  - never rendered in broadcast output

## 6) Visual Direction (Esports Bold)

- High-contrast dark surfaces with vivid accent colors for winner-path highlights.
- Strong typography hierarchy:
  - Tournament title: bold condensed
  - Match rows: medium weight, compact spacing
  - Status badges: uppercase, high-contrast chips
- Motion:
  - subtle match-win highlight animation
  - immediate cut for background media switch by default

## 7) Suggested First Implementation Slice

- Primary panel shell (Header + Match timeline + Quick actions)
- Setup/Life-cycle states (`Empty`, `Setup`, `Live`, `Completed`)
- Score editing + Apply + Undo Last
- Top-8 floating panel with live sync
- Bracket source properties with image/video + MP3 + mute video
