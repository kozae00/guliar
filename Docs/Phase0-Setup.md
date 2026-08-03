# Phase 0 Setup

This repository follows the "MechaLiar game development execution spec - v1" Phase 0 baseline.

## Scope

- Unreal Engine 5.6.1 on Windows Win64
- C++ project foundation only
- Text-safe repository scaffolding only
- No generated `.uasset` or `.umap` files are created by Codex

## Repository Rules

- Track binary Unreal assets with Git LFS according to `.gitattributes`
- Do not commit `.vs`, `Binaries`, `DerivedDataCache`, `Intermediate`, or `Saved`
- Keep gameplay rules in C++ and use Blueprint for editor-authored composition

## Required Editor Tasks

1. Create the following maps in the Unreal Editor:
   - `Content/MechaLiar/Maps/L_MainMenu`
   - `Content/MechaLiar/Maps/L_Lobby`
   - `Content/MechaLiar/Maps/L_Game`
2. In Project Settings -> Maps & Modes:
   - Set `Editor Startup Map` to `L_MainMenu`
   - Set `Game Default Map` to `L_MainMenu`
3. Confirm the enabled plugins:
   - Enhanced Input
   - Functional Testing Editor
   - Modeling Tools Editor Mode
   - Online Subsystem Utils
4. Restart the editor after plugin changes if prompted.

## Current Project Notes

- The existing Unreal module and `.uproject` are still named `guliar`.
- The design spec refers to the game as `MechaLiar`; that naming can be applied in content, docs, and future refactors without renaming the current module in Phase 0.
