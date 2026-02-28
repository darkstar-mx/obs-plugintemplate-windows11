# OBS Bracket Plugin Task Checklist

## Role
You are a senior OBS plugin engineer with deep experience in C++, Qt, CMake, and Ninja.  
You build production-grade, cross-platform plugins for Windows 11, Linux, and macOS.

## Task
Design and implement a new OBS plugin based on the requirements in this file.  
Deliver incrementally, one verifiable task at a time.

## Technical Rules
- Use C++ (not C) for plugin implementation.
- Prefer Qt APIs and patterns wherever feasible.
- Use native C++ only when Qt has no suitable equivalent or when standard C++ is clearly the best built-in option.
- Implement both frontend and backend.
- Keep code portable across Windows 11, Linux, and macOS.
- For each increment:
  - Implement the next unchecked item.
  - Validate behavior/build as applicable.
  - Mark completed items as checked only after validation.

Purpose: Track implementation progress for the OBS tournament plugin.  
Rule: Always start from the first unchecked item unless user explicitly reprioritizes.

## UI/UX Reference
- Primary visual and interaction reference: `UI_MOCK_PROPOSAL.md`
- The mock file is implementation-guiding (layout, behavior intent, state transitions).
- In case of conflict:
  - `TASKS.md` acceptance criteria defines final pass/fail behavior.
  - `UI_MOCK_PROPOSAL.md` defines target presentation and UX flow.
- Before marking any UI-related task as complete:
  - [ ] Verify implemented UI against relevant mock section(s).
  - [ ] Record any intentional deviations in implementation notes.

## 0) Setup and Tracking Hygiene
- [ ] Confirm this checklist is the active execution source for task order.
- [ ] Keep this file updated in every implementation change set.

## 1) Core Architecture and Data Model
- [ ] Define internal tournament domain model (tournament, players, matches, rounds, bracket paths, top-8 view model).
  - Acceptance checks:
  - [ ] Model supports winners and losers bracket keys.
  - [ ] Model supports score updates per match.
  - [ ] Model supports elimination type metadata (single, double, extensible).
  - [ ] Model supports player image/avatar references.
- [ ] Define plugin state management boundaries (shared state between caster UI and source renderers).
  - Acceptance checks:
  - [ ] State updates propagate to all dependent views without OBS restart.
  - [ ] State access is safe and deterministic for frontend/backend interactions.

## 2) Caster Frontend - Primary Panel
UX decisions locked:
- Single caster operator model (no multi-operator coordination UX required).
- Esports-bold visual style.
- Single scrollable timeline for matches (no round-tab navigation).
- Winner path highlighting is color-only.
- Losers bracket is collapsible when space is tight.
- Player images are optional.
- Top-8 ordering is automatic from bracket results.
- Top-8 floating panel auto-opens when Top-8 source becomes available.
- Support separate Setup Mode and Live Mode.
- Add lock mode for accidental-change prevention.
- Enable autosave recovery for crash/restart scenarios.

- [ ] Define state machine for panel modes and tournament lifecycle.
  - States:
  - `Empty`
  - `Setup`
  - `Ready`
  - `Live`
  - `Completed`
  - Acceptance checks:
  - [ ] In `Empty`, only Create/Start-setup actions are primary.
  - [ ] In `Setup`, tournament size can grow dynamically before start.
  - [ ] `Start Tournament` transitions `Setup/Ready` -> `Live`.
  - [ ] During `Live`, adding players is blocked.
  - [ ] `Finalize Tournament` transitions `Live` -> `Completed`.
  - [ ] After `Completed`, new setup can be created.
  - [ ] `Finalize Tournament` always requires a confirmation dialog before transition.

- [ ] Create primary panel layout shell for loaded tournament state.
  - Regions:
  - Header
  - Bracket overview
  - Match timeline/editor
  - Quick actions
  - Acceptance checks:
  - [ ] Header displays tournament name, current bracket key, winners key, losers key.
  - [ ] On-air indicator shows whether bracket/top-8 state is currently being broadcast.
  - [ ] Layout remains usable on reduced panel widths.

- [ ] Implement empty-state and setup entry flow.
  - Acceptance checks:
  - [ ] Empty-state CTA appears only with no active tournament.
  - [ ] Entering setup opens New Tournament panel.
  - [ ] New Tournament supports manual player entry only (no CSV import).
  - [ ] Optional avatar field per player is supported.
  - [ ] Per-round format overrides are supported (example: finals BO5, earlier BO3).

- [ ] Implement dynamic bracket generation controls in setup.
  - Acceptance checks:
  - [ ] A random match-generation action exists in setup.
  - [ ] Generated matches are editable before tournament start.
  - [ ] Start button is disabled until minimum valid setup is met.

- [ ] Implement winner-path highlighting in winners and losers views.
  - Acceptance checks:
  - [ ] Highlight is visually distinct using color-only treatment.
  - [ ] Highlight updates correctly when results change.
  - [ ] Collapsible losers bracket preserves highlight correctness when expanded.

- [ ] Implement single-scroll match timeline with score editing.
  - Acceptance checks:
  - [ ] Timeline includes all matches in deterministic order.
  - [ ] Score edits require explicit `Apply` per match.
  - [ ] Validation runs before apply and blocks invalid updates.
  - [ ] Applied score persists and updates bracket/top-8 immediately.
  - [ ] `Undo` reverts only the last applied action.

- [ ] Implement Live Mode edit restrictions and lock mode.
  - Allowed while `Live`:
  - score editing
  - player disqualification
  - player name replacement
  - Acceptance checks:
  - [ ] Non-allowed edits are disabled in Live Mode.
  - [ ] Lock mode prevents accidental edits until unlocked.
  - [ ] Lock mode does not block read-only navigation.
  - [ ] Player disqualification always requires a confirmation dialog before commit.

- [ ] Implement Top-8 floating panel behavior.
  - Acceptance checks:
  - [ ] Manual open/close is available from primary panel.
  - [ ] Panel auto-opens when Top-8 source becomes available.
  - [ ] Top-8 list is derived automatically from bracket results.
  - [ ] Panel remains synchronized with live score changes.

- [ ] Implement caster hotkeys for speed operations.
  - Required hotkeys:
  - next match
  - winner left
  - winner right
  - score increment/decrement
  - Acceptance checks:
  - [ ] Hotkeys can be bound/unbound from caster controls.
  - [ ] Hotkeys act on current focused/selected match deterministically.
  - [ ] Hotkey actions respect Live Mode restrictions and lock mode.

- [ ] Implement autosave and recovery workflow.
  - Acceptance checks:
  - [ ] Panel state and tournament edits autosave periodically and on key actions.
  - [ ] On restart/crash, caster can restore last autosaved state.
  - [ ] Recovery flow warns before overwriting a newer active state.

## 3) Transmission Source - streaming tournament bracket
UX and behavior decisions locked:
- Prefer common OBS-native rendering path first (`obs_source_video_render` style integration), using Qt-assisted components only where appropriate.
- Responsive layout to source bounding box; default authoring target is 1920x1080.
- Rendering/update cap target: 30 FPS.
- Windows-first validation priority.

- [ ] Register new OBS source type named exactly `streaming tournament bracket`.
  - Acceptance checks:
  - [ ] Source is discoverable and creatable in OBS source list.

- [ ] Implement rendering architecture and frame policy.
  - Acceptance checks:
  - [ ] Bracket visuals render in preview/program via OBS-native source render flow.
  - [ ] Renderer adapts to source bounding box scaling.
  - [ ] 1920x1080 layout baseline is preserved under scaling.
  - [ ] Render/update workload is capped to 30 FPS.
  - [ ] Match-win highlight animation is supported.

- [ ] Implement event-driven bracket data binding.
  - Acceptance checks:
  - [ ] Visual updates are driven by state-change events (not per-frame polling).
  - [ ] Broadcast output reflects shared state changes deterministically.
  - [ ] On missing bracket data, source shows placeholder content.

- [ ] Implement background media system (mutually exclusive image OR video).
  - Required video formats:
  - mp4
  - mkv
  - webm
  - mov
  - Required image formats:
  - png
  - jpg/jpeg
  - webp
  - gif (including animated GIF)
  - svg
  - Acceptance checks:
  - [ ] Only one media mode (image/video) can be active at a time.
  - [ ] Runtime switching is stable and immediate (cut).
  - [ ] Optional fade transition may be used only if implementation is simple and low-risk.
  - [ ] If media fails to load, source falls back to placeholder/solid-safe presentation and keeps bracket text/structure visible.

- [ ] Implement custom MP3 playback with video audio interaction.
  - Acceptance checks:
  - [ ] MP3 playback works across source lifecycle events.
  - [ ] Video audio is overridden only while MP3 is actively playing.
  - [ ] A dedicated `Mute Video` control is available.
  - [ ] Loop default is ON per source instance.
  - [ ] When source becomes hidden in current scene, MP3 audio stops.
  - [ ] When source becomes visible again, MP3 restarts from beginning.

- [ ] Implement caster-only audio controls and exposure model.
  - Required controls:
  - loop toggle (default ON)
  - pause
  - resume
  - stop
  - mute video
  - Acceptance checks:
  - [ ] Controls are hidden from broadcast render output.
  - [ ] Controls are available in both source properties and caster panel.
  - [ ] UI hiding is sufficient for caster-only requirement.

- [ ] Define audio routing for simplest operations.
  - Acceptance checks:
  - [ ] MP3 is routed as standard source audio in OBS mixer.
  - [ ] Mixer mute/volume controls behave normally for source audio.

- [ ] Implement bracket composition slots and typography behavior.
  - Acceptance checks:
  - [ ] Visual template includes dedicated slots for caster logo and sponsor branding.
  - [ ] Long names use wrapping behavior (not truncation by default).
  - [ ] Visual style aligns with esports-bold direction.

- [ ] Validate performance and platform priorities.
  - Acceptance checks:
  - [ ] Mid-tier hardware performance is acceptable for 30 FPS target.
  - [ ] Windows validation is completed first before cross-platform expansion.

## 4) Transmission Source - streaming tournament top-8
UX and behavior decisions locked:
- Keep purpose focused on Top-8 broadcast presentation.
- Prefer common OBS-native rendering path first (`obs_source_video_render` style integration), using Qt-assisted components only where appropriate.
- Responsive layout to source bounding box; default authoring target is 1920x1080.
- Rendering/update cap target: 30 FPS.
- Windows-first validation priority.

- [ ] Register new OBS source type named exactly `streaming tournament top-8`.
  - Acceptance checks:
  - [ ] Source is discoverable and creatable in OBS source list.

- [ ] Implement Top-8 rendering architecture and frame policy.
  - Acceptance checks:
  - [ ] Top-8 visuals render in preview/program via OBS-native source render flow.
  - [ ] Renderer adapts to source bounding box scaling.
  - [ ] 1920x1080 layout baseline is preserved under scaling.
  - [ ] Render/update workload is capped to 30 FPS.
  - [ ] Match-win highlight animation is supported where applicable to Top-8 transitions.

- [ ] Implement event-driven Top-8 data binding.
  - Acceptance checks:
  - [ ] Visual updates are driven by state-change events (not per-frame polling).
  - [ ] Broadcast output reflects shared state changes deterministically.
  - [ ] On missing Top-8 data, source shows placeholder content.

- [ ] Implement background media system (mutually exclusive image OR video).
  - Required video formats:
  - mp4
  - mkv
  - webm
  - mov
  - Required image formats:
  - png
  - jpg/jpeg
  - webp
  - gif (including animated GIF)
  - svg
  - Acceptance checks:
  - [ ] Only one media mode (image/video) can be active at a time.
  - [ ] Runtime switching is stable and immediate (cut).
  - [ ] Optional fade transition may be used only if implementation is simple and low-risk.
  - [ ] If media fails to load, source falls back to placeholder/solid-safe presentation and keeps Top-8 content visible.

- [ ] Implement custom MP3 playback with video audio interaction.
  - Acceptance checks:
  - [ ] MP3 playback works across source lifecycle events.
  - [ ] Video audio is overridden only while MP3 is actively playing.
  - [ ] A dedicated `Mute Video` control is available.
  - [ ] Loop default is ON per source instance.
  - [ ] When source becomes hidden in current scene, MP3 audio stops.
  - [ ] When source becomes visible again, MP3 restarts from beginning.

- [ ] Implement caster-only audio controls and exposure model.
  - Required controls:
  - loop toggle (default ON)
  - pause
  - resume
  - stop
  - mute video
  - Acceptance checks:
  - [ ] Controls are hidden from broadcast render output.
  - [ ] Controls are available in both source properties and caster panel.
  - [ ] UI hiding is sufficient for caster-only requirement.

- [ ] Define audio routing for simplest operations.
  - Acceptance checks:
  - [ ] MP3 is routed as standard source audio in OBS mixer.
  - [ ] Mixer mute/volume controls behave normally for source audio.

- [ ] Implement Top-8 composition slots and typography behavior.
  - Acceptance checks:
  - [ ] Visual template includes dedicated slots for caster logo and sponsor branding.
  - [ ] Long names use wrapping behavior (not truncation by default).
  - [ ] Visual style aligns with esports-bold direction.

- [ ] Validate performance and platform priorities.
  - Acceptance checks:
  - [ ] Mid-tier hardware performance is acceptable for 30 FPS target.
  - [ ] Windows validation is completed first before cross-platform expansion.

## 5) Source Switching and Interoperability
- [ ] Validate switching behavior among:
  - `streaming tournament bracket`
  - `streaming tournament top-8`
  - Native OBS sources
  - Acceptance checks:
  - [ ] Scene/source transitions occur without crashes or plugin errors.
  - [ ] No leaked audio after switching away.
  - [ ] Returning to plugin sources restores expected visual/audio behavior.

## 6) Backend - Challonge-Compatible Import/Export
- [ ] Implement import pipeline for Challonge-compatible structures.
  - Acceptance checks:
  - [ ] Supported Challonge-compatible payloads map into internal model.
  - [ ] Validation failures return actionable error messages.
- [ ] Implement export pipeline for Challonge-compatible structures.
  - Acceptance checks:
  - [ ] Internal model exports to Challonge-compatible payload format.
- [ ] Implement round-trip integrity checks (import -> edit -> export).
  - Acceptance checks:
  - [ ] Preserves core entities: players, matches, bracket structure, scores (within documented limits).

## 7) Cross-Platform Build and Runtime Validation
- [ ] Ensure build configuration remains valid for Windows 11, Linux, and macOS targets.
  - Acceptance checks:
  - [ ] CMake/Ninja configuration supports all target platforms.
  - [ ] Platform-specific code paths are isolated and documented.
- [ ] Execute targeted validation for affected features after each implementation increment.
  - Acceptance checks:
  - [ ] Build/test notes recorded in implementation updates.
- [ ] Use milestone validation order for platform rollout.
  - Acceptance checks:
  - [ ] Milestone 1 prioritizes Windows runtime validation.
  - [ ] Linux/macOS runtime validation is deferred to later milestones.
  - [ ] Deferred validation items are explicitly tracked before release gates.

## 8) Documentation and Handoff
- [ ] Document implemented behaviors and known limitations.
- [ ] Document configuration and usage steps for caster panel and both source types.
- [ ] Document Challonge import/export compatibility scope and constraints.

## Completion Gate
- [ ] All checklist items above are checked.
- [ ] All per-item acceptance checks are checked.
- [ ] Final pass confirms no blocker defects for core flows.
