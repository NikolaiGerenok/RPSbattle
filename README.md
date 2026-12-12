# RPSbattle

Turn-based rock-paper-scissors combat prototype for Unreal Engine 5.8, built on a
data-driven 3x3 interaction matrix instead of dice. Combat logic is written in C++
(game module `RPSbattle`); the HUD is a UMG widget.

<!-- Screenshot goes here: ![Screenshot](docs/screenshot-01.png) -->

## Status

Prototype. The combat loop is wired end to end - phase machine, resolver, damage
application - but the pairwise interaction matrix is defined in data and not yet
consulted by the resolver. The AI enemy currently always plays the same guard.

## Combat design

- **Three categories, not dice:** Attack, Feint and Clash. Two actions clash
  pairwise through a lookup table, so every matchup has a defined outcome.
- **Resolution is instant, during the attacker's turn.** The target does not wait
  for its own turn to answer - it reacts to the incoming action.
- **The AI is deterministic.** The same world state always produces the same
  answer, which makes the system reproducible and testable.
- **The lever is narrowing the enemy's options, not fooling its evaluation.**
  The AI reacts to observable facts only, so bluffing a specific action does not
  work - restricting what the enemy is able to choose does.
- **Data-driven actions.** Every action is a `UActionDataAsset` with separate win,
  draw and lose outcomes. Each outcome is a list of effects (damage, heal, status)
  and a target (self or opponent).

## Architecture

| Class | Path | Role |
|---|---|---|
| `ACombatEncounter` | `Source/RPSbattle/Combat/CombatEncounter.h` | Phase machine, turn order, damage application |
| `UCombatComponent` | `Source/RPSbattle/Combat/CombatComponent.h` | Hit points, damage application, death check |
| `UActionDataAsset` | `Source/RPSbattle/Combat/Data/ActionDataAsset.h` | A single action and its win / draw / lose outcomes |
| `UInteractionMatrixDataAsset` | `Source/RPSbattle/Combat/Data/InteractionMatrixDataAsset.h` | Pairwise matrix: which action beats which |
| `URPSResolver` | `Source/RPSbattle/Combat/RPSResolver.h` | Legacy hardcoded resolver, kept as a test oracle |

```mermaid
graph TD
    HUD[WBP_CombatHUD<br/>UMG widget] -->|ChooseGesture| ENC[ACombatEncounter<br/>phase machine]
    ENC --> RES[URPSResolver<br/>legacy, hardcoded]
    ENC --> COMP[UCombatComponent<br/>HP and damage]
    RES -.->|not consulted yet| MTX[UInteractionMatrixDataAsset<br/>3x3 matrix]
    ACT[UActionDataAsset<br/>action outcomes] -.-> MTX
```

The dashed edges are the migration path: the matrix already holds the answer
table in data, the resolver still computes it in code.

## Building

Requires Unreal Engine 5.8.4 and Visual Studio 2022.

```
Build.bat RPSbattleEditor Win64 Development -Project=<path-to>/RPSbattle.uproject
```

Or just open `RPSbattle.uproject` in the editor and let it build the module.

Build times measured on a 4-core / 8-thread machine:

| Change | Time |
|---|---|
| Nothing changed | ~3.5 s |
| One `.cpp` changed | ~58 s |
| One `.h` changed (whole module + UHT) | ~133 s |
| Full module rebuild | ~107 s |

## Roadmap

- [ ] Consult the interaction matrix in the resolver instead of the hardcoded table
- [ ] Replace the always-guard AI with a deterministic response policy
- [ ] Fill in the win / draw / lose outcomes for every action asset
- [ ] Decouple the HUD from the encounter actor - the widget should send an
      intent, not call a gameplay function
- [ ] Add automation tests for the resolver, using the legacy resolver as oracle

## Credits

Built on the Epic Games Third Person C++ template. The combat system, its data
assets and the interaction matrix are original work.
